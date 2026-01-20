#ifndef PLAYERTREEMODEL_HPP
#define PLAYERTREEMODEL_HPP

#include "library.hpp"
#include "treeitem.hpp"
#include "treemodel.hpp"
// Qt
#include <QAbstractItemModel>
#include <QList>
#include <QModelIndex>
#include <QVariant>

class PlayerTreeModel : public TreeModel {
		Q_OBJECT

	  public:
		Q_DISABLE_COPY_MOVE(PlayerTreeModel)

		explicit PlayerTreeModel(const QList<Library::TrackMetadata> &tracks, const QVariantList &columnsNames = {}, QObject *parent = nullptr);
		~PlayerTreeModel() override;

		QString itemToolTip(const QModelIndex &index) const override;

		bool isValidValue(const QModelIndex &index, const QVariant &value) const override;


		void updateModelData(const QList<Library::TrackMetadata> &trackMetadatas); // Aktualizuje dane w modelu

	  protected:
		void setupModelData(TreeItem *parent) override; // Wypełnia model danymi z listy metadanych piosenek

	  private:
		QList<Library::TrackMetadata> m_tracks; // Lista metadanych piosenek aka dane modelu
};

#endif // PLAYERTREEMODEL_HPP
