#include "inputmanager.h"
#include <QDebug>
#include <cmath>

InputManager::InputManager(QObject *parent) : QObject(parent)
{
    SDL_SetHint(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS, "1");

    if (SDL_Init(SDL_INIT_JOYSTICK | SDL_INIT_GAMECONTROLLER | SDL_INIT_EVENTS) != 0) {
        qWarning() << "SDL_Init a échoué :" << SDL_GetError();
        return;
    }

    connect(&m_timer, &QTimer::timeout, this, &InputManager::poll);
    m_timer.start(10); // 100 Hz
}

InputManager::~InputManager()
{
    m_timer.stop();
    const auto ids = m_devices.keys();
    for (auto id : ids)
        closeDevice(id);
    SDL_Quit();
}

float InputManager::normalize(Sint16 raw) const
{
    float v = raw < 0 ? raw / 32768.0f : raw / 32767.0f;
    if (std::fabs(v) < m_deadzone)
        return 0.0f;
    return v;
}

void InputManager::openDevice(int deviceIndex)
{
    Device d;
    SDL_JoystickID id = -1;
    QString name;
    bool gamepad = SDL_IsGameController(deviceIndex) == SDL_TRUE;

    if (gamepad) {
        d.controller = SDL_GameControllerOpen(deviceIndex);
        if (!d.controller) return;
        id = SDL_JoystickInstanceID(SDL_GameControllerGetJoystick(d.controller));
        name = SDL_GameControllerName(d.controller);
    } else {
        d.joystick = SDL_JoystickOpen(deviceIndex);
        if (!d.joystick) return;
        id = SDL_JoystickInstanceID(d.joystick);
        name = SDL_JoystickName(d.joystick);
    }

    m_devices.insert(id, d);
    emit deviceConnected(id, name, gamepad);
}

void InputManager::closeDevice(SDL_JoystickID id)
{
    if (!m_devices.contains(id)) return;
    Device d = m_devices.take(id);
    if (d.controller) SDL_GameControllerClose(d.controller);
    if (d.joystick)   SDL_JoystickClose(d.joystick);
    emit deviceDisconnected(id);
}

void InputManager::poll()
{
    SDL_Event e;
    while (SDL_PollEvent(&e)) {
        switch (e.type) {

        case SDL_JOYDEVICEADDED:
            openDevice(e.jdevice.which);
            break;

        case SDL_JOYDEVICEREMOVED:
            closeDevice(e.jdevice.which);
            break;

        // --- Manettes (mappage normalisé) ---
        case SDL_CONTROLLERAXISMOTION: {
            auto axis = static_cast<SDL_GameControllerAxis>(e.caxis.axis);
            emit axisChanged(e.caxis.which,
                             SDL_GameControllerGetStringForAxis(axis),
                             normalize(e.caxis.value));
            break;
        }
        case SDL_CONTROLLERBUTTONDOWN:
        case SDL_CONTROLLERBUTTONUP: {
            auto btn = static_cast<SDL_GameControllerButton>(e.cbutton.button);
            emit buttonChanged(e.cbutton.which,
                               SDL_GameControllerGetStringForButton(btn),
                               e.type == SDL_CONTROLLERBUTTONDOWN);
            break;
        }

        // --- Joysticks génériques (axes/boutons numérotés) ---
        case SDL_JOYAXISMOTION:
            if (m_devices.value(e.jaxis.which).controller) break; // déjà géré
            emit axisChanged(e.jaxis.which,
                             QString("axis%1").arg(e.jaxis.axis),
                             normalize(e.jaxis.value));
            break;

        case SDL_JOYBUTTONDOWN:
        case SDL_JOYBUTTONUP:
            if (m_devices.value(e.jbutton.which).controller) break;
            emit buttonChanged(e.jbutton.which,
                               QString("button%1").arg(e.jbutton.button),
                               e.type == SDL_JOYBUTTONDOWN);
            break;

        case SDL_JOYHATMOTION:
            if (m_devices.value(e.jhat.which).controller) break;
            emit buttonChanged(e.jhat.which,
                               QString("hat%1:%2").arg(e.jhat.hat).arg(e.jhat.value),
                               e.jhat.value != SDL_HAT_CENTERED);
            break;
        }
    }
}