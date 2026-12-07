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

   /**
    * RAII class to temporarily override the cursor.
    * The cursor will be restored when this object is destroyed.
    */

   class XXGUI_DECLSPEC CursorTools::Override
   {
   public:
      Override(const QCursor& cursor);
      virtual ~Override();
   };

   /**
    * RAII class to temporarily set the cursor to a busy state.
    * The cursor will be restored when this object is destroyed.
    */

   class XXGUI_DECLSPEC CursorTools::BusyCursor : public CursorTools::Override
   {
   public:
      BusyCursor();
   };

} // namespace XX

#endif // NOT XXCursorToolsH
