#ifndef XXLoggerH
#define XXLoggerH

#include "XXLogExportDef.h"
#include <QObject>

#include <QColor>
#include <QDateTime>
#include <QTextStream>

namespace XX
{
   //! @brief provide streams for logging
   //! @ingroup XXLog

   class XXLOG_DECLSPEC Logger
   {
      Q_GADGET

   public:
      enum class Type
      {
         Warning = 0,
         Attention,
         Debug,
         Info,
      };
      Q_ENUM(Type)

      class Target;
      class Document;

   public:
      static void warning(const QString& message);
      static void attention(const QString& message);
      static void debug(const QString& message);
      static void info(const QString& message);

      static QTextStream stream(const Qt::GlobalColor& color = Qt::black); // implemented in XXLoggerTarget.cpp

   }; // namespace Logger

} // namespace XX

#endif // NOT XXLoggerH
