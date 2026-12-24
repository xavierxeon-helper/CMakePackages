#ifndef XXLoggerTargetH
#define XXLoggerTargetH

#include "XXLogExportDef.h"
#include "XXLogger.h"

namespace XX
{
   class XXLOG_DECLSPEC Logger::Target
   {
   public:
      class StreamProxy;

   public:
      Target(int stackSize);
      ~Target();

   protected:
      struct Entry
      {
         QDateTime timeStamp;
         QString text;
         QColor color;

         using Buffer = QList<Entry>;
      };

   protected:
      virtual void update(const Entry::Buffer& buffer) = 0;
      void clear();

   private:
      void print(const QString& text, const QColor& color);

   private:
      static Target* master;
      QList<Target*> others;
      int stackSize;
      Entry::Buffer buffer;
   };

   XXLOG_DECLSPEC QTextStream stream(const Qt::GlobalColor& color = Qt::black);

} // namespace XX

#endif // NOT XXLoggerTargetH
