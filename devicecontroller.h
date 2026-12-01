#ifndef DEVICECONTROLLER_H
#define DEVICECONTROLLER_H

#include <QObject>
#include <QMap>

class DeviceController : public QObject
{
    Q_OBJECT
public:
    explicit DeviceController(QObject *parent = nullptr);

public slots:
    void onAxis(int id, const QString &axis, float value);
    void onButton(int id, const QString &button, bool pressed);
    void emergencyStop();

signals:
    void log(const QString &message);

private:
    void sendToDevice(const QByteArray &data);
    QMap<QString, float> m_axes;
};


#endif // DEVICECONTROLLER_H
