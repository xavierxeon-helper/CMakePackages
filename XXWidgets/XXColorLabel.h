#ifndef XXColorLabelH
#define XXColorLabelH

#include "XXWidgetsExportDef.h"
#include <QLabel>

namespace XX
{
   class XXWIDGETS_DECLSPEC ColorLabel : public QLabel
   {
      Q_OBJECT

   public:
      ColorLabel(QWidget* parent);

   signals:
      void colorChanged(const QColor& color);

   public:
      void setColor(const QColor& newColor);
      const QColor& getColor() const;

   private:
      void resizeEvent(QResizeEvent* event) override;
      void mouseDoubleClickEvent(QMouseEvent* event) override;
      void updatePreview();

   private:
      QColor color;
   };
} // namespace XX

#endif // NOT XXColorLabelH
