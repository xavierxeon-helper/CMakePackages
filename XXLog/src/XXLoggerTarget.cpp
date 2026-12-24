#include "private/XXLoggerTarget.h"

XX::Logger::Target* XX::Logger::Target::master = nullptr;

XX::Logger::Target::Target(int stackSize)
   : others()
   , stackSize(stackSize)
   , buffer()
{
   if (master)
      master->others.append(this);
   else
      master = this;
}

XX::Logger::Target::~Target()
{
   if (master == this)
   {
      if (master->others.isEmpty())
         master = nullptr;
      else
         master = master->others.takeFirst();
   }
   else
   {
      master->others.removeAll(this);
   }
}

void XX::Logger::Target::clear()
{
   master->buffer.clear();

   update(buffer);
   for (Target* target : others)
      target->update(buffer);
}

void XX::Logger::Target::print(const QString& text, const QColor& color)
{
   buffer.append({QDateTime::currentDateTime(), text, color});

   while (buffer.size() > stackSize)
      buffer.removeFirst();

   update(buffer);
   for (Target* target : others)
      target->update(buffer);
}
