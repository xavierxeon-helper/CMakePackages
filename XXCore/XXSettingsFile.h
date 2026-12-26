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
         virtual void load(const QString& fileName);
         virtual void save(const QString& fileName);
      };
   } // namespace Settings

   using FileSettings = Settings::File;

} // namespace XX

#endif // NOT XXSettingsFileH
