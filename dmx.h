#ifndef DMX_H
#define DMX_H


#include <QObject>
#include <QtNetwork/QUdpSocket>

class Dmx : QObject
{
    Q_OBJECT

public:
    Dmx();
    ~Dmx();
    bool init(QString dmxGatewayAddress);
    bool sendFrame();
    void setValue(int offset, unsigned char value);
    void setBase(int base);
private:
    QUdpSocket* udpSocket;
    QString mDmxGatewayAddress;
    QHostAddress mGateway;
    quint16 mGatewayPort;
    QByteArray mDmxFrame;
    QByteArray mArtNetEntete;
    uchar mSeqNumber;
    int mBase;
};

#endif // DMX_H
