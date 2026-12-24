#include "XXLoggerDocument.h"

#include "XXQtMessageInterceptor.h"

XX::Logger::Document* XX::Logger::Document::instance = nullptr;

XX::Logger::Document::Document(QObject* parent, int maxLines, bool interceptQtMessages)
   : QTextDocument(parent)
   , maxLines(maxLines)
   , cursor(this)
{
   instance = this;
   if (interceptQtMessages)
      QtMessage::Interceptor::enable(this, &Document::outputMessage);

   symbols[Type::Warning] = QString::fromUtf8("\u2622");
   symbols[Type::Attention] = QString::fromUtf8("\u26a0");
   symbols[Type::Debug] = QString::fromUtf8("\u26ed");
   symbols[Type::Info] = QString::fromUtf8("\u2611");
}

XX::Logger::Document::~Document()
{
   instance = nullptr;
   QtMessage::Interceptor::disable(this);
}

void XX::Logger::Document::showMessage(const Type& type, const QString& message)
{
   if (!instance)
      return;

   instance->outputMessage(type, message);
}

QColor XX::Logger::Document::symbolColor(const Type& type)
{
   switch (type)
   {
      case Type::Debug:
         return QColor(Qt::blue);
         break;
      case Type::Info:
         return QColor(Qt::black);
         break;
      case Type::Attention:
         return QColor(Qt::red);
         break;
      case Type::Warning:
         return QColor(Qt::red);
         break;
      default:
         break;
   }
   return QColor(Qt::black);
}

QColor XX::Logger::Document::messageColor(const Type& type)
{
   switch (type)
   {
      case Type::Debug:
         return QColor(Qt::gray);
         break;
      case Type::Info:
         return QColor(Qt::black);
         break;
      case Type::Attention:
         return QColor(Qt::black);
         break;
      case Type::Warning:
         return QColor(Qt::red);
         break;
      default:
         break;
   }
   return QColor(Qt::black);
}

void XX::Logger::Document::outputMessage(QtMsgType type, const QMessageLogContext& context, const QString& msg)
{
   auto typeFromQtMsgType = [](QtMsgType type) -> XX::Logger::Type
   {
      switch (type)
      {
         case QtDebugMsg:
            return XX::Logger::Type::Debug;
            break;
         case QtInfoMsg:
            return XX::Logger::Type::Info;
            break;
         case QtWarningMsg:
            return XX::Logger::Type::Warning;
            break;
         default:
            return XX::Logger::Type::Attention;
            break;
      }
      return XX::Logger::Type::Attention;
   };

   XX::Logger::Type logType = typeFromQtMsgType(type);
   outputMessage(logType, msg);
}

void XX::Logger::Document::outputMessage(const Type& type, const QString& message)
{
   QString text = "<span style=\"color:" + symbolColor(type).name() + ";\">";
   text += symbols.value(type, "?") + "</span> ";
   text += "<span style=\"color:" + messageColor(type).name() + ";\">" + message + "</span>";

   cursor.movePosition(QTextCursor::End);
   cursor.insertHtml(text);
   cursor.insertText("\n");

   if (maxLines < 0)
      return;

   while (maxLines < cursor.blockNumber())
   {
      cursor.movePosition(QTextCursor::Start);
      cursor.select(QTextCursor::LineUnderCursor);
      cursor.removeSelectedText();
      cursor.deleteChar();
   }
}
