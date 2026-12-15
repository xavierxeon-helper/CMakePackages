#include "XXManagedTreeView.h"

#include <QMenu>
#include <QMouseEvent>
#include <QSortFilterProxyModel>
#include <QStandardItemModel>

#ifdef Q_OS_MACOS
#include <QStyleFactory>
#endif

XX::Managed::TreeView::TreeView(QWidget* parent)
   : QTreeView(parent)
   , selectConnetion()
   , selectedFunction()
   , doubleClickFunction()
   , contextMenuFunction()
{
   setContextMenuPolicy(Qt::CustomContextMenu);
   connect(this, &QTreeView::customContextMenuRequested, this, &TreeView::contextMenuRequested);

#ifdef Q_OS_MACOS
   setStyle(QStyleFactory::create("Fusion"));
#endif
}

void XX::Managed::TreeView::setModel(QAbstractItemModel* model)
{
   QTreeView::setModel(model);

   if (selectConnetion)
      disconnect(selectConnetion);

   selectConnetion = connect(selectionModel(), &QItemSelectionModel::currentChanged, this, &TreeView::selected);
}

QModelIndex XX::Managed::TreeView::currentSourceIndex() const
{
   if (model()->inherits("QSortFilterProxyModel"))
   {
      const QModelIndex filteredIndex = currentIndex();
      QSortFilterProxyModel* filterModel = qobject_cast<QSortFilterProxyModel*>(model());
      const QModelIndex sourceIndex = filterModel->mapToSource(filteredIndex);
      return sourceIndex;
   }

   return currentIndex();
}

QStandardItem* XX::Managed::TreeView::getCurrentItem() const
{
   QModelIndex index = currentSourceIndex();
   return getItemFromIndex(index);
}

void XX::Managed::TreeView::autoResizeColumns(bool enabled)
{
   if (enabled)
   {
      connect(model(), &QAbstractItemModel::layoutChanged, this, &TreeView::resizeAllColumns);
      connect(this, &QTreeView::expanded, this, &TreeView::resizeAllColumns);
      connect(this, &QTreeView::collapsed, this, &TreeView::resizeAllColumns);

      resizeAllColumns();
   }
   else
   {
      disconnect(model(), &QAbstractItemModel::layoutChanged, this, &TreeView::resizeAllColumns);
      disconnect(this, &QTreeView::expanded, this, &TreeView::resizeAllColumns);
      disconnect(this, &QTreeView::collapsed, this, &TreeView::resizeAllColumns);
   }
}

void XX::Managed::TreeView::setFlat()
{
   setFrameShape(QFrame::Shape::NoFrame);
   setFrameShadow(QFrame::Shadow::Plain);
}

void XX::Managed::TreeView::resizeAllColumns()
{
   for (int col = 0; col < model()->columnCount(); ++col)
      resizeColumnToContents(col);
}

void XX::Managed::TreeView::selected(const QModelIndex& index)
{
   if (!selectedFunction)
      return;

   if (!index.isValid())
      return;

   QStandardItem* item = getItemFromIndex(index);
   selectedFunction(item);
}

void XX::Managed::TreeView::mouseDoubleClickEvent(QMouseEvent* event)
{
   if (!doubleClickFunction)
      return QTreeView::mouseDoubleClickEvent(event);

   QStandardItem* item = getItemAtPoint(event->pos());
   if (!doubleClickFunction(item))
      QTreeView::mouseDoubleClickEvent(event);
}

void XX::Managed::TreeView::contextMenuRequested(const QPoint& point)
{
   if (!contextMenuFunction)
      return;

   QStandardItem* item = getItemAtPoint(point);
   QMenu* menu = contextMenuFunction(item);
   if (!menu)
      return;

   menu->exec(mapToGlobal(point));
}

QStandardItem* XX::Managed::TreeView::getItemFromIndex(const QModelIndex& index) const
{
   if (!index.isValid())
      return nullptr;

   auto findItem = [](QStandardItemModel* model, const QModelIndex& index) -> QStandardItem*
   {
      if (!model)
         return nullptr;

      QStandardItem* item = static_cast<QStandardItem*>(model->itemFromIndex(index));
      return item;
   };

   QStandardItem* item = findItem(qobject_cast<QStandardItemModel*>(model()), index);
   if (item)
      return item;

   QSortFilterProxyModel* filterModel = qobject_cast<QSortFilterProxyModel*>(model());
   if (!filterModel)
      return nullptr;

   const QModelIndex sourceIndex = filterModel->mapToSource(index);
   QStandardItemModel* sourceModel = qobject_cast<QStandardItemModel*>(filterModel->sourceModel());

   return findItem(sourceModel, sourceIndex);
}

QStandardItem* XX::Managed::TreeView::getItemAtPoint(const QPoint& point) const
{
   QModelIndex index = indexAt(point);
   return getItemFromIndex(index);
}
