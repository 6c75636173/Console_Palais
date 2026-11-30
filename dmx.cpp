#include "dmx.h"
#include <QCoreApplication>
#include <QHostInfo>

#define LONGUEUR_ENTETE_ARTNET (18)
#define LONGUEUR_TRAME_DMX (512)

QTextStream& qStdOut()
{
    static QTextStream ts( stdout );
    return ts;
}

Dmx::Dmx()
{
    mGateway.clear();
    mGatewayPort = 6454;
    udpSocket = nullptr;
    mArtNetEntete = QByteArray::fromHex("4172742d4e6574000050000e000001000200");
    mDmxFrame.fill(0,LONGUEUR_ENTETE_ARTNET+LONGUEUR_TRAME_DMX);
    mDmxFrame.replace(0,mArtNetEntete.length(),mArtNetEntete);
}

Dmx::~Dmx()
{
    if (udpSocket) delete udpSocket;
}

bool Dmx::init(QString dmxGatewayAddress)
// Ouvre la connexion
// Succès : renvoie true
// Echec : renvoie false
{    
    QHostInfo info = QHostInfo::fromName(dmxGatewayAddress);
    if (info.addresses().isEmpty()) {
        qDebug() << QString("Echec: l'adresse %1 ne peut être résolue.").arg(mDmxGatewayAddress);
        return false;
    }
    mSeqNumber = 0;
    mGateway = info.addresses().first();
    udpSocket = new QUdpSocket();
    return true;
}

bool Dmx::sendFrame()
{
    if (mGateway.isNull()) {
        qStdOut() << "Connexion non initialisée."<< Qt::endl;
        return false;
    }
    mDmxFrame[12]=mSeqNumber++;
    qint64 bytesSent = udpSocket->writeDatagram(mDmxFrame,mGateway,mGatewayPort);
    if (bytesSent != mDmxFrame.length()) {
        qStdOut() << "Echec d'envoi de la trame." << Qt::endl;
        return false;
    }
    return true;
}

void Dmx::setValue(int offset, unsigned char value) {
    if (offset+mBase<=LONGUEUR_TRAME_DMX) mDmxFrame[LONGUEUR_ENTETE_ARTNET+offset+mBase]=value;
}

void Dmx::setBase(int base)
{
    this->mBase = base;
}
