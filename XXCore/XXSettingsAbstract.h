#ifndef XXSettingsAbstractH
#define XXSettingsAbstractH

#include "XXCoreExportDef.h"

#include <QJsonArray>
#include <QJsonObject>

namespace XX
{
   namespace Settings
   {
      //! @brief manage general settings
      //! @ingroup XXCore

      class XXCORE_DECLSPEC Abstract
      {
      public:
         Abstract();

      public:
         bool hasEntry(const QString& key) const;
         void setValue(const QString& key, const QVariant& value);
         QVariant value(const QString& key, const QVariant& defaultValue = QVariant()) const;
         QVariant valueOrCreate(const QString& key, const QVariant& defaultValue);
         void clearValue(const QString& key);

         void setJsonValue(const QString& key, const QJsonValue& value);
         QJsonValue jsonValue(const QString& key) const;

      protected:
         struct PathKey
         {
            QStringList path;
            QString key;
         };

      protected:
         virtual void setPathValue(const PathKey& pathKey, const QJsonValue& value);
         virtual void clearPath(const PathKey& pathKey);

      protected:
         QJsonObject data;

      private:
         PathKey compilePathKey(const QString& key) const;
         QJsonValue getPathValue(const PathKey& pathKey) const;

      private:
         static const QString ByteArrayMarker;
      };
   } // namespace Settings
} // namespace XX

#endif // NOT XXSettingsAbstractH
