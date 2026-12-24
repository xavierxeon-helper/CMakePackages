#ifndef XXLoggerTargetStreamProxyH
#define XXLoggerTargetStreamProxyH

#include "XXLoggerTarget.h"
#include <QIODevice>

namespace XX
{
   class Logger::Target::StreamProxy : public QIODevice
   {
   public:
      StreamProxy(const QColor& color);

   private:
      qint64 readData(char* data, qint64 maxSize) override;
      qint64 writeData(const char* data, qint64 maxSize) override;

   private:
      const QColor color;
   };
} // namespace XX

#endif // NOT XXLoggerTargetStreamProxyH
