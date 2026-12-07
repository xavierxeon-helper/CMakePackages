#ifndef XXCursorToolsH
#define XXCursorToolsH

#include "XXGuiExportDef.h"

#include <QCursor>

namespace XX
{
   class XXGUI_DECLSPEC CursorTools
   {
   public:
      static QCursor createSvgCursor(const QString& resourcePath, const QSize& size, const QPoint& hotspot, const QColor& tintColor = QColor());

      class Override;
      class BusyCursor;
   };

   class XXGUI_DECLSPEC CursorTools::Override
   {
   public:
      Override(const QCursor& cursor);
      virtual ~Override();
   };

   class XXGUI_DECLSPEC CursorTools::BusyCursor : public CursorTools::Override
   {
   public:
      BusyCursor();
   };

} // namespace XX

#endif // NOT XXCursorToolsH
