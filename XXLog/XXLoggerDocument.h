#ifndef XXLoggerDocumentH
#define XXLoggerDocumentH

#include "XXLogExportDef.h"
#include "XXLogger.h"
#include <QTextDocument>

#include <QTextCursor>

namespace XX
{
   //! @brief qt message as document
   //! @ingroup XXLog

   class XXLOG_DECLSPEC Logger::Document : public QTextDocument
   {
      Q_OBJECT

   public:
      Document(QObject* parent, int maxLines = -1, bool interceptQtMessages = true);
      ~Document();

   public:
      static void showMessage(const Type& type, const QString& message);

   private:
      using SymbolMap = QMap<Type, QString>;

   private:
      QColor symbolColor(const Type& type);
      QColor messageColor(const Type& type);

      void outputMessage(const Type& type, const QString& message);
      void outputMessage(QtMsgType type, const QMessageLogContext& context, const QString& msg);

   private:
      static Document* instance;
      SymbolMap symbols;

      const int maxLines;
      QTextCursor cursor;
   };
} // namespace XX

#endif // NOT XXLoggerDocumentH
