#include "XXSettingsFile.h"

#include <XXFileTools.h>

XX::Settings::File::File()
   : Abstract()
{
}

XX::Settings::File::File(const QString& fileName)
   : File()
{
   load(fileName);
}

void XX::Settings::File::load(const QString& fileName)
{
   data = FileTools::readJson(fileName);
}

void XX::Settings::File::save(const QString& fileName)
{
   XX::FileTools::writeJson(data, fileName);
}
