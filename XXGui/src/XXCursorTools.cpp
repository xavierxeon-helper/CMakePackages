#include "XXCursorTools.h"

#include <QGuiApplication>
#include <QPainter>
#include <QSvgRenderer>
#include <QTimer>

QCursor XX::CursorTools::createSvgCursor(const QString& resourcePath, const QSize& size, const QPoint& hotspot, const QColor& tintColor)
{
   QSvgRenderer renderer(resourcePath);

   QGuiApplication* app = qobject_cast<QGuiApplication*>(QGuiApplication::instance());

   const qreal dpr = app->devicePixelRatio();
   QPixmap pixmap(size * dpr);
   pixmap.setDevicePixelRatio(dpr);
   pixmap.fill(Qt::transparent);

   QPainter painter(&pixmap);
   renderer.render(&painter, QRectF(QPointF(0, 0), size));
   painter.end();

   if (tintColor.isValid())
   {
      QPainter tintPainter(&pixmap);
      tintPainter.setCompositionMode(QPainter::CompositionMode_SourceAtop);
      tintPainter.fillRect(pixmap.rect(), tintColor);
      tintPainter.end();
   }

   return QCursor(pixmap, hotspot.x(), hotspot.y());
}

XX::CursorTools::Override::Override(const QCursor& cursor)
{
   QGuiApplication::setOverrideCursor(cursor);

#ifdef Q_OS_LINUX
   // wayland fix
   // only the outermost Override needs to wait, nested ones are already visible
   const bool outermost = (nullptr == QGuiApplication::overrideCursor());
   static const bool needsWait = QGuiApplication::platformName().startsWith("wayland");
   if (!outermost || !needsWait)
      return;

   // Let the event loop really wait for a short moment (no user input), so the
   // window system can process the cursor change before the caller blocks the
   // GUI thread. processEvents() alone returns immediately, which is too early
   QEventLoop loop;
   QTimer::singleShot(50, &loop, &QEventLoop::quit);
   loop.exec(QEventLoop::ExcludeUserInputEvents);
#else
   QGuiApplication::processEvents(QEventLoop::ExcludeUserInputEvents);
#endif
}

XX::CursorTools::Override::~Override()
{
   QGuiApplication::restoreOverrideCursor();
}

XX::CursorTools::BusyCursor::BusyCursor()
   : CursorTools::Override(QCursor(Qt::BusyCursor))
{
}
