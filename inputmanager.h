#pragma once

#include <QObject>
#include <QTimer>
#include <QMap>
#include <SDL.h>

// Lit manettes et joysticks via SDL2 et émet des signaux Qt.
class InputManager : public QObject
{
    Q_OBJECT
public:
    explicit InputManager(QObject *parent = nullptr);
    ~InputManager() override;

    void setDeadzone(float dz) { m_deadzone = dz; }

signals:
    void deviceConnected(int id, const QString &name, bool isGamepad);
    void deviceDisconnected(int id);
    // value entre -1.0 et 1.0 (gâchettes Xbox : 0.0 à 1.0)
    void axisChanged(int id, const QString &axis, float value);
    void buttonChanged(int id, const QString &button, bool pressed);

private slots:
    void poll();

private:
    struct Device {
        SDL_GameController *controller = nullptr;
        SDL_Joystick *joystick = nullptr;
    };

    void openDevice(int deviceIndex);
    void closeDevice(SDL_JoystickID id);
    float normalize(Sint16 raw) const;

    QMap<SDL_JoystickID, Device> m_devices;
    QTimer m_timer;
    float m_deadzone = 0.08f;
};