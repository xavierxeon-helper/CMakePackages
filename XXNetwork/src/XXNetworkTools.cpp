#include "XXNetworkTools.h"

#include <QNetworkInterface>
#include <QRegularExpression>
#include <QUdpSocket>

bool XX::Network::Tools::isInSubnet(const QString& ipAddress, int netmask)
{
   const QHostAddress network(ipAddress);
   for (const QHostAddress& address : QNetworkInterface::allAddresses())
   {
      if (address.isInSubnet(network, netmask))
         return true;
   }

   return false;
}

bool XX::Network::Tools::wakeDevice(const QString& macAddress)
{
   static const QRegularExpression nonHex("[^0-9A-Fa-f]");

   QString cleanMac = macAddress;
   cleanMac.remove(nonHex);
   if (cleanMac.length() != 12)
      return false;

   const QByteArray magicPacket = QByteArray(6, static_cast<char>(0xFF)) + QByteArray::fromHex(cleanMac.toLatin1()).repeated(16);

   QUdpSocket udpSocket;
   bool sent = false;

   for (const QNetworkInterface& networkInterface : QNetworkInterface::allInterfaces())
   {
      const auto flags = networkInterface.flags();
      if (!flags.testFlag(QNetworkInterface::IsRunning) || flags.testFlag(QNetworkInterface::IsLoopBack))
         continue;

      for (const QNetworkAddressEntry& entry : networkInterface.addressEntries())
      {
         if (entry.broadcast().isNull()) // IPv6 has no broadcast
            continue;
         for (int i = 0; i < 3; ++i)
            sent |= udpSocket.writeDatagram(magicPacket, entry.broadcast(), 9) == magicPacket.size();
      }
   }
   return sent;
}
