#ifndef XXSettingsApplicationH
#define XXSettingsApplicationH

#include "XXCoreExportDef.h"
#include "XXSettingsAbstract.h"

namespace XX
{
   namespace Settings
   {
      class XXCORE_DECLSPEC Application : public Abstract
      {
      public:
         Application();
         ~Application();

      public:
         static QString compileFileName();
         static void printSettingsLocation();

      private:
         void setPathValue(const PathKey& pathKey, const QJsonValue& value) override;
         void clearPath(const PathKey& pathKey) override;

      private:
         static QString fileName;
         static int instanceCount;
         static Application* instance;
         static bool modified;
      };
   } // namespace Settings

   using AppSettings = Settings::Application;
} // namespace XX

#endif // NOT XXSettingsApplicationH
