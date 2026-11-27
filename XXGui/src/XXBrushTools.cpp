#include "XXBrushTools.h"

#include <QImage>
#include <QPainter>

QBrush XX::BrushTools::crossBrush(const int size, const QColor& color, qreal lineWidth, const QColor& background)
{
   QImage tile(size, size, QImage::Format_ARGB32_Premultiplied);
   tile.fill(background);

   QPainter tilePainter(&tile);
   tilePainter.setRenderHint(QPainter::Antialiasing);

   QPen linePen(color, lineWidth);
   tilePainter.setPen(linePen);

   for (int offset = -size; offset <= size; offset += size)
   {
      tilePainter.drawLine(QLineF(offset, 0, offset + size, size)); // "\"
      tilePainter.drawLine(QLineF(offset, size, offset + size, 0)); // "/"
   }
   tilePainter.end();

   return QBrush(tile);
}