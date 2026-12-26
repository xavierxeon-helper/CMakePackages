#ifndef XXSettingsFileH
#define XXSettingsFileH

#include "XXCoreExportDef.h"
#include "XXSettingsAbstract.h"

namespace XX
{
   namespace Settings
   {
      class XXCORE_DECLSPEC File : public Abstract
      {
      public:
         File();
         File(const QString& fileName);

      public:
         void load(const QString& fileName);
         void save(const QString& fileName);

      protected:
         virtual void readData();
         virtual void writeData();
      };
   } // namespace Settings

   using FileSettings = Settings::File;

} // namespace XX

#endif // NOT XXSettingsFileH
