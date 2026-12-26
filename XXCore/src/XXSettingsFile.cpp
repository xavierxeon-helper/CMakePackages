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
   readData();
}

void XX::Settings::File::save(const QString& fileName)
{
   writeData();
   XX::FileTools::writeJson(data, fileName);
}

void XX::Settings::File::readData()
{
   // do nothing
}

void XX::Settings::File::writeData()
{
   // do nothing
}
