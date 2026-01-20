#include "treemodel.hpp"
#include "logs.hpp"
#include "treeitem.hpp"

// Qt
#include <QStringList>
// Tracy
#include <tracy/Tracy.hpp>

TreeModel::TreeModel(const QVariantList &columnsNames, QObject *parent)
	: QAbstractItemModel(parent)
	, p_rootItem(std::make_unique<TreeItem>(columnsNames)) {
}

TreeModel::~TreeModel() = default;

int32_t TreeModel::columnCount(const QModelIndex &parent) const {
		ZoneScoped;

		if (parent.isValid()) {
				return static_cast<TreeItem *>(parent.internalPointer())->columnCount();
		}
		return p_rootItem->columnCount();
}

QVariant TreeModel::data(const QModelIndex &index, int32_t role) const {
		ZoneScoped;

		if (!index.isValid()) {
				return {};
		}

		if (role == Qt::ToolTipRole) {
				return itemToolTip(index);
		}

		if (role == Qt::DisplayRole) {
				const TreeItem *item = static_cast<const TreeItem *>(index.internalPointer());
				const QVariant DATA{item->data(index.column())};

				if (isValidValue(index, DATA))
				{
					return DATA;
				}
				return {"Unknown"};
		}

		return {};
}

QVariant TreeModel::data(const QModelIndex &index, int32_t role, int32_t column) {
		ZoneScoped;

		if (!index.isValid() || role != Qt::DisplayRole) {
				return {};
		}

		const TreeItem *item = static_cast<const TreeItem *>(index.internalPointer());
		return item->data(column);
}

Qt::ItemFlags TreeModel::flags(const QModelIndex &index) const {
		ZoneScoped;

		if (!index.isValid()) {
				logCreate("Invalid model index");
				return {Qt::NoItemFlags};
		}

		return QAbstractItemModel::flags(index);
}

QVariant TreeModel::headerData(int32_t section, Qt::Orientation orientation, int32_t role) const {
		ZoneScoped;

		if (orientation == Qt::Horizontal && role == Qt::DisplayRole) {
				return p_rootItem->data(section);
		}

		return {};
}

QModelIndex TreeModel::index(int32_t row, int32_t column, const QModelIndex &parent) const {
		ZoneScoped;

		if (!hasIndex(row, column, parent)) {
				logCreate("Model has no index: " + std::to_string(row) + ", " + std::to_string(column));
				return {};
		}

		TreeItem *parentItem{};

		if (parent.isValid()) {
				parentItem = static_cast<TreeItem *>(parent.internalPointer());
		} else {
				parentItem = p_rootItem.get();
		}

		if (TreeItem *childItem = parentItem->child(row)) {
				return createIndex(row, column, childItem);
		}
		return {};
}

QModelIndex TreeModel::parent(const QModelIndex &index) const {
		ZoneScoped;

		if (!index.isValid()) {
				logCreate("Invalid model index");
				return {};
		}

		TreeItem *childItem = static_cast<TreeItem *>(index.internalPointer());
		TreeItem *parentItem = childItem->parentItem();

		if (parentItem != p_rootItem.get()) {
				return createIndex(parentItem->row(), 0, parentItem);
		}
		return {};
}

int32_t TreeModel::rowCount(const QModelIndex &parent) const {
		ZoneScoped;

		if (parent.column() > 0) {
				return 0;
		}

		const TreeItem *parentItem{};

		if (parent.isValid()) {
				parentItem = static_cast<const TreeItem *>(parent.internalPointer());
		} else {
				parentItem = p_rootItem.get();
		}

		return static_cast<int32_t>(parentItem->childCount());
}

void TreeModel::setColumnsNames(const QVariantList &columnsNames) {
		beginResetModel();
		p_rootItem = std::make_unique<TreeItem>(columnsNames);
		endResetModel();
}

TreeItem *TreeModel::itemAtIndex(const QModelIndex &index) const {
		if (index.isValid()) {
				return static_cast<TreeItem *>(index.internalPointer());
		}
		return p_rootItem.get();
}

void TreeModel::clear() {
		beginResetModel();

		// Usuwamy wszystkie dzieci elementu głównego
		if (p_rootItem != nullptr) {
				p_rootItem->clearChildren();
		}
		endResetModel();
}

bool TreeModel::isValidValue(const QModelIndex &index, const QVariant &value) const
{
	return index.isValid();
}

void TreeModel::initModel() {
		beginResetModel();
		setupModelData(p_rootItem.get());
		endResetModel();
}
