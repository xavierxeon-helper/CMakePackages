#ifndef XXBrushToolsH
#define XXBrushToolsH

#include "XXGuiExportDef.h"

#include <QBrush>
#include <QColor>

namespace XX
{
   struct XXGUI_DECLSPEC BrushTools
   {
      static QBrush crossBrush(const int size, const QColor& color, qreal lineWidth = 2.0, const QColor& background = Qt::transparent);
   };
} // namespace XX

#endif // NOT XXBrushToolsH
