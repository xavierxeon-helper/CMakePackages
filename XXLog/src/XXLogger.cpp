#include "XXLogger.h"

#include "XXLoggerDocument.h"
#include "private/XXLoggerTargetStreamProxy.h"

void XX::Logger::warning(const QString& message)
{
   Document::showMessage(Type::Warning, message);
}

void XX::Logger::attention(const QString& message)
{
   Document::showMessage(Type::Attention, message);
}

void XX::Logger::debug(const QString& message)
{
   Document::showMessage(Type::Debug, message);
}

void XX::Logger::info(const QString& message)
{
   Document::showMessage(Type::Info, message);
}

QTextStream XX::Logger::stream(const Qt::GlobalColor& color)
{
   using ProxyMap = QMap<Qt::GlobalColor, Logger::Target::StreamProxy*>;
   static ProxyMap proxyMap;
   if (!proxyMap.contains(color))
   {
      Logger::Target::StreamProxy* proxy = new Logger::Target::StreamProxy(QColor(color));
      proxyMap.insert(color, proxy);
   }

   Logger::Target::StreamProxy* proxy = proxyMap.value(color);
   return QTextStream(proxy);
}