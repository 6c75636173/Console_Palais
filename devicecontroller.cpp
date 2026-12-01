#include "devicecontroller.h"

DeviceController::DeviceController(QObject *parent) : QObject(parent) {}

void DeviceController::onAxis(int id, const QString &axis, float value)
{
    Q_UNUSED(id);
    m_axes[axis] = value;

    if (axis == "leftx" || axis == "lefty" || axis == "axis0" || axis == "axis1") {
        const float x = m_axes.value("leftx", m_axes.value("axis0"));
        const float y = m_axes.value("lefty", m_axes.value("axis1"));
        sendToDevice(QString("MOVE %1 %2\n").arg(x, 0, 'f', 2).arg(y, 0, 'f', 2).toUtf8());
    }
}

void DeviceController::onButton(int id, const QString &button, bool pressed)
{
    Q_UNUSED(id);
    if (button == "a" || button == "button0")
        sendToDevice(pressed ? "ACTION_ON\n" : "ACTION_OFF\n");
}

void DeviceController::emergencyStop()
{
    m_axes.clear();
    sendToDevice("STOP\n");
}

void DeviceController::sendToDevice(const QByteArray &data)
{
    // TODO : remplacer par QSerialPort / QTcpSocket / etc.
    emit log(QString("-> %1").arg(QString::fromUtf8(data).trimmed()));
}