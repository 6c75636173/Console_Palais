#ifndef DEVICECONTROLLER_H
#define DEVICECONTROLLER_H

#include <QObject>
#include <QTimer>

class Dmx;

class DeviceController : public QObject
{
    Q_OBJECT
public:
    explicit DeviceController(Dmx *dmx, QObject *parent = nullptr);

    void setChannels(int panChannel, int tiltChannel);
    void setSpeed(float speed) { m_speed = speed; }   // valeurs DMX par tick à fond de stick

public slots:
    void onAxis(int id, const QString &axis, float value);
    void onButton(int id, const QString &button, bool pressed);
    void emergencyStop();

signals:
    void log(const QString &message);

private slots:
    void tick();

private:
    Dmx *m_dmx;
    int m_panChannel  = 1;
    int m_tiltChannel = 2;

    // Position actuelle du gobo (0..255), en float pour accumuler les petits pas
    float m_pan  = 127.0f;
    float m_tilt = 127.0f;

    // Dernière valeur du stick (-1..1), mise à jour par onAxis
    float m_axisX = 0.0f;
    float m_axisY = 0.0f;

    // Dernières valeurs réellement envoyées (pour ne pas renvoyer inutilement)
    int m_lastPan  = -1;
    int m_lastTilt = -1;

    float m_speed = 2.0f;
    QTimer m_timer;
};

#endif // DEVICECONTROLLER_H
