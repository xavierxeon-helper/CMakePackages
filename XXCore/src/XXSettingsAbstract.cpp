#include "XXSettingsAbstract.h"

const QString XX::Settings::Abstract::ByteArrayMarker = "@ByteArray=";

XX::Settings::Abstract::Abstract()
   : data()
{
}

bool XX::Settings::Abstract::hasEntry(const QString& key) const
{
   const PathKey pathKey = compilePathKey(key);
   const QJsonValue value = getPathValue(pathKey);

   if (value.isUndefined())
      return false;

   return true;
}

void XX::Settings::Abstract::setValue(const QString& key, const QVariant& value)
{
   const PathKey pathKey = compilePathKey(key);

   switch (value.typeId())
   {
      case QMetaType::Type::QByteArray:
      {
         const QByteArray encodedValue = value.toByteArray().toBase64();
         setPathValue(pathKey, ByteArrayMarker + QString::fromUtf8(encodedValue));
         break;
      }
      default:
      {
         setPathValue(pathKey, QJsonValue::fromVariant(value));
         break;
      }
   }
}

QVariant XX::Settings::Abstract::value(const QString& key, const QVariant& defaultValue) const
{
   const PathKey pathKey = compilePathKey(key);
   const QJsonValue value = getPathValue(pathKey);
   if (value.isUndefined())
      return defaultValue;

   switch (value.type())
   {
      case QJsonValue::String:
      {
         QString text = value.toString();
         if (text.startsWith(ByteArrayMarker))
         {
            const QByteArray encodedValue = text.mid(ByteArrayMarker.size()).toUtf8();
            return QByteArray::fromBase64(encodedValue);
         }
         else
            return text;
      }
      default:
         return value.toVariant();
   }

   return QVariant();
}

QVariant XX::Settings::Abstract::valueOrCreate(const QString& key, const QVariant& defaultValue)
{
   if (!hasEntry(key) && !defaultValue.isNull())
      setValue(key, defaultValue);

   return value(key, defaultValue);
}

void XX::Settings::Abstract::clearValue(const QString& key)
{
   const PathKey pathKey = compilePathKey(key);
   clearPath(pathKey);
}

void XX::Settings::Abstract::setJsonValue(const QString& key, const QJsonValue& value)
{
   const PathKey pathKey = compilePathKey(key);
   setPathValue(pathKey, value);
}

QJsonValue XX::Settings::Abstract::jsonValue(const QString& key) const
{
   const PathKey pathKey = compilePathKey(key);
   const QJsonValue value = getPathValue(pathKey);

   return value;
}

XX::Settings::Abstract::PathKey XX::Settings::Abstract::compilePathKey(const QString& key) const
{
   QStringList path = key.split("/");
   if (1 == path.size())
      path.prepend("General");

   PathKey pathKey;
   pathKey.key = path.takeLast();
   pathKey.path = path;

   return pathKey;
}

QJsonValue XX::Settings::Abstract::getPathValue(const PathKey& pathKey) const
{
   using InternalFunction = std::function<QJsonValue(const QJsonObject&, QStringList)>;
   InternalFunction getInternal = [&](const QJsonObject& parent, QStringList path)
   {
      if (path.isEmpty())
      {
         return parent[pathKey.key];
      }
      else
      {
         const QString key = path.takeFirst();
         const QJsonObject content = parent[key].toObject();

         return getInternal(content, path);
      }
   };

   const QJsonValue value = getInternal(data, pathKey.path);
   return value;
}

void XX::Settings::Abstract::setPathValue(const PathKey& pathKey, const QJsonValue& value)
{
   using InternalFunction = std::function<void(QJsonObject&, QStringList)>;
   InternalFunction setInternal = [&](QJsonObject& parent, QStringList path)
   {
      if (path.isEmpty())
      {
         parent[pathKey.key] = value;
      }
      else
      {
         const QString key = path.takeFirst();
         QJsonObject content = parent[key].toObject();

         setInternal(content, path);
         parent[key] = content;
      }
   };

   setInternal(data, pathKey.path);
}

void XX::Settings::Abstract::clearPath(const PathKey& pathKey)
{
   using InternalFunction = std::function<void(QJsonObject&, QStringList)>;
   InternalFunction clearInternal = [&](QJsonObject& parent, QStringList path)
   {
      if (path.isEmpty())
      {
         parent.remove(pathKey.key);
      }
      else
      {
         const QString key = path.takeFirst();
         QJsonObject content = parent[key].toObject();

         clearInternal(content, path);
         parent[key] = content;
      }
   };

   clearInternal(data, pathKey.path);
}
