#include "middletreemodel.hpp"
// Qt
#include <QStringList>
// Tracy
#include <tracy/Tracy.hpp>

MiddleTreeModel::MiddleTreeModel(const QList<Library::Artist> &artists, const QString &columnName, QObject *parent)
	: TreeModel(QVariantList{columnName}, parent)
	, m_artists(artists) {

		initModel();
}

MiddleTreeModel::~MiddleTreeModel() = default;

void MiddleTreeModel::updateModelData(const QList<Library::Artist> &artists) {
		ZoneScopedN("updateMiddleModelData");

		m_artists = artists;

		clear();
		initModel();
}

QString MiddleTreeModel::itemToolTip(const QModelIndex &index) const
{
	TreeItem *item = itemAtIndex(index);

	const qsizetype PARENT_COLUMN = index.parent().column();

	if (PARENT_COLUMN == -1)
	{
		return QString("Name: %1").arg(item->data(0).toString());
	}

	const QString ARTIST_NAME{QString("Name: %1").arg(item->parentItem()->data(0).toString())};
	const QString ALBUM_NAME{QString("Album Name: %1").arg(item->data(0).toString())};

	return QString(ARTIST_NAME + "\n" + ALBUM_NAME);
}

bool MiddleTreeModel::isValidValue(const QModelIndex& index, const QVariant& value) const
{
	if (index.column() == 0)
	{
		const QString VALUE_STRING{value.toString()};
		return !(VALUE_STRING.isEmpty() || VALUE_STRING.isNull());
	}

	return TreeModel::isValidValue(index, value);
}

void MiddleTreeModel::setupModelData(TreeItem *parent) {
		ZoneScopedN("setupMiddleModelData");

		for (const auto &artist : m_artists) {
				auto artistItem = std::make_unique<TreeItem>(QVariantList{artist.getName()}, parent);

				// Dodaje listę albumów dla danego artyst jako elementy podrzędne dla elementu artysty
				for (const auto &album : artist.getItems()) {
						artistItem->appendChild(std::make_unique<TreeItem>(QVariantList{album.getName()}, artistItem.get()));
				}

				// Dodaje element artysty do modelu
				parent->appendChild(std::move(artistItem));
		}
}
