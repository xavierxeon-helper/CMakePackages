#include "XXSettingsApplication.h"

#include <QCoreApplication>
#include <QDir>
#include <QFileInfo>
#include <QSettings>

#include <XXFileTools.h>

QString XX::Settings::Application::fileName;
int XX::Settings::Application::instanceCount = 0;
XX::Settings::Application* XX::Settings::Application::instance = nullptr;
bool XX::Settings::Application::modified = false;

XX::Settings::Application::Application()
   : Abstract()
{
   if (fileName.isEmpty())
      fileName = compileFileName();

   if (0 == instanceCount)
   {
      instance = this;
      data = FileTools::readJson(fileName);
   }
   else
   {
      data = instance->data;
   }
   instanceCount++;
}

XX::Settings::Application::~Application()
{
   if (modified)
   {
      instance->data = data;
   }

   instanceCount--;
   if (0 == instanceCount && modified)
   {
      if (modified)
      {
         QFileInfo info(fileName);
         if (!info.exists())
         {
            const QString path = info.dir().absolutePath();
            QDir().mkpath(path);
         }
         FileTools::writeJson(data, fileName);
         modified = false;
      }

      instance = nullptr;
   }
}

QString XX::Settings::Application::compileFileName()
{
   if (QCoreApplication::applicationName().isEmpty())
      qFatal() << "APPLICATION NAME NOT SET";

   if (QCoreApplication::organizationName().isEmpty())
      QCoreApplication::setOrganizationName("SchweineSystem");

   if (QCoreApplication::organizationDomain().isEmpty())
      QCoreApplication::setOrganizationDomain("schweinesystem.ddns.net");

   QString fileName;
#if defined(Q_OS_WASM)
   fileName = "/" + QCoreApplication::applicationName() + "/Settings.json";
   return fileName;
#elif defined(Q_OS_WINDOWS)
   QSettings::setDefaultFormat(QSettings::IniFormat);
#endif

   QSettings dummy;
   QFileInfo info(dummy.fileName());
   fileName = info.dir().absolutePath() + "/" + info.completeBaseName() + ".json";

   return fileName;
}

void XX::Settings::Application::printSettingsLocation()
{
   const QString fileName = QDir::toNativeSeparators(compileFileName());
   qInfo() << "SETTINGS @" << qPrintable(fileName);
}

void XX::Settings::Application::setPathValue(const PathKey& pathKey, const QJsonValue& value)
{
   Abstract::setPathValue(pathKey, value);
   modified = true;
}

void XX::Settings::Application::clearPath(const PathKey& pathKey)
{
   Abstract::clearPath(pathKey);
   modified = true;
}
