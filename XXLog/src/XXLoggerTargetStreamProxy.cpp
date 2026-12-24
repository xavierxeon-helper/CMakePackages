#include "private/XXLoggerTargetStreamProxy.h"

XX::Logger::Target::StreamProxy::StreamProxy(const QColor& color)
   : QIODevice()
   , color(color)
{
   open(QIODevice::WriteOnly);
}

qint64 XX::Logger::Target::StreamProxy::readData(char* data, qint64 maxSize)
{
   Q_UNUSED(data)
   Q_UNUSED(maxSize)

   return 0;
}

qint64 XX::Logger::Target::StreamProxy::writeData(const char* data, qint64 maxSize)
{
   if (!master)
      return maxSize;

   const QString text = QString::fromUtf8(data);
   master->print(text, color);

   return maxSize;
}
