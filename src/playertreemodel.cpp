#include "playertreemodel.hpp"
#include "treeitem.hpp"
// Qt
#include <QStringList>
// Tracy
#include <tracy/Tracy.hpp>

PlayerTreeModel::PlayerTreeModel(const QList<Library::TrackMetadata> &tracks, const QVariantList &columnsNames, QObject *parent)
	: TreeModel(columnsNames, parent)
	, m_tracks(tracks) {

		initModel();
}

PlayerTreeModel::~PlayerTreeModel() = default;

QString PlayerTreeModel::itemToolTip(const QModelIndex &index) const {
		TreeItem *item = itemAtIndex(index);

		return QString("Title: %1\nAlbum: %2\nBitrate: %3").arg(item->data(1).toString()).arg(item->data(2).toString()).arg(item->data(6).toString());
}

bool PlayerTreeModel::isValidValue(const QModelIndex &index, const QVariant &value) const
{
	const qsizetype COLUMN = index.column();

	if (COLUMN == 0) {
		return value.toInt() >= 0;
	}

	if (COLUMN == 1 || COLUMN == 2 || COLUMN == 3 || COLUMN == 4 || COLUMN == 6)
	{
		const QString STR = value.toString();
		return !STR.isEmpty();
	}

	if (COLUMN == 5) {
		const int32_t YEAR = value.toInt();
		return (YEAR > 1900 && YEAR < 2100);
	}

	if (COLUMN == 7)
	{
		const int32_t FILE_SIZE = value.toInt();
		return (FILE_SIZE > 0);
	}

	return TreeModel::isValidValue(index, value);
}


void PlayerTreeModel::updateModelData(const QList<Library::TrackMetadata> &trackMetadatas) {
		ZoneScopedN("updatePlayerModelData");

		m_tracks = trackMetadatas;

		clear();
		initModel();
}

void PlayerTreeModel::setupModelData(TreeItem *parent) {
		ZoneScopedN("setupPlayerModelData");

		for (const auto &line : m_tracks) {
				QVariantList columnData;

				// Wypełnianie kolumn danymi
				columnData << line.number;
				columnData << line.title;
				columnData << line.album;
				columnData << line.artist;
				columnData << line.duration;
				columnData << line.year;
				columnData << line.bitrate;
				columnData << line.fileSize;
				columnData << line.path;

				// Dodawanie nowego elementu do modelu
				parent->appendChild(std::make_unique<TreeItem>(columnData, parent));
		}
}
