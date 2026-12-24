#include "XXLogger.h"

#include "XXLoggerDocument.h"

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
