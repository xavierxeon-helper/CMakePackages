#include "XXColorLabel.h"

#include <QColorDialog>
#include <QMouseEvent>

XX::ColorLabel::ColorLabel(QWidget* parent)
   : QLabel(parent)
   , color(0, 0, 0)
{
   setFrameShape(QFrame::Box);
   updatePreview();
}

void XX::ColorLabel::setColor(const QColor& newColor)
{
   if (newColor == color)
      return;

   color = newColor;
   updatePreview();

   emit colorChanged(color);
}

const QColor& XX::ColorLabel::getColor() const
{
   return color;
}

void XX::ColorLabel::resizeEvent(QResizeEvent* event)
{
   QLabel::resizeEvent(event);
   updatePreview();
}

void XX::ColorLabel::mouseDoubleClickEvent(QMouseEvent* event)
{
   if (event->button() != Qt::LeftButton)
   {
      QLabel::mouseDoubleClickEvent(event);
      return;
   }

   const QColor newColor = QColorDialog::getColor(color, this, tr("Select color"));

   if (newColor.isValid())
      setColor(newColor);
}

void XX::ColorLabel::updatePreview()
{
   const qreal dpr = devicePixelRatioF();
   const QSize targetSize = (QSizeF(contentsRect().size()) * dpr).toSize();

   QPixmap pixmap(targetSize);
   pixmap.setDevicePixelRatio(dpr);
   pixmap.fill(color);

   setPixmap(pixmap);
}