#include "devicecontroller.h"
#include "dmx.h"
#include <QtGlobal>

DeviceController::DeviceController(Dmx &dmx, QObject *parent)
    : QObject(parent), m_dmx(dmx)
{
    connect(&m_timer, &QTimer::timeout, this, &DeviceController::tick);
    m_timer.start(25);
    m_panChannel  = 4;
    m_tiltChannel = 5;    // 40 mises à jour par seconde
}

void DeviceController::setChannels(int panChannel, int tiltChannel)
{
    m_panChannel  = panChannel;
    m_tiltChannel = tiltChannel;
}

void DeviceController::onAxis(int /*id*/, const QString &axis, float value)
{
    // On ne fait que mémoriser l'inclinaison du stick, c'est tick() qui agit.
    if (axis == "leftx" || axis == "axis0")
        m_axisX = value,
        m_dmx.setValue(4,value);
    else if (axis == "lefty" || axis == "axis1")
        m_axisY = -value,   // inversion : stick vers le haut = valeur qui augmente
        m_dmx.setValue(5,value);
}

void DeviceController::tick()
{
    // Stick au repos : rien à faire, le gobo garde sa position
    if (m_axisX == 0.0f && m_axisY == 0.0f)
        return;

    // Avance la position proportionnellement à l'inclinaison du stick
    m_pan  = qBound(0.0f, m_pan  + m_axisX * m_speed, 255.0f);
    m_tilt = qBound(0.0f, m_tilt + m_axisY * m_speed, 255.0f);

    const int pan  = qRound(m_pan);
    const int tilt = qRound(m_tilt);

    // N'envoie que si l'entier a changé (évite de spammer le DMX)
    if (pan != m_lastPan) {
        m_lastPan = pan;
        m_dmx.setValue(4, pan);
    }
    if (tilt != m_lastTilt) {
        m_lastTilt = tilt;
        m_dmx.setValue(5, tilt);
    }
}

void DeviceController::onButton(int /*id*/, const QString &button, bool pressed)
{
    // Exemple : bouton "a" = recentrer le gobo
    if (button == "a" && pressed) {
        m_pan = m_tilt = 127.0f;
        m_dmx.setValue(4, 127);
        m_dmx.setValue(5, 127);
        m_lastPan = m_lastTilt = 127;
        emit log("Gobo recentré");
    }
}

void DeviceController::emergencyStop()
{
    // En mode vitesse, "stop" = on fige le gobo là où il est
    m_axisX = m_axisY = 0.0f;
    emit log("STOP : mouvement arrêté");
}


//ajuster les m_dmx en cas de problème
