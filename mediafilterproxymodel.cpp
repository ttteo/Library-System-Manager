#include "mediafilterproxymodel.h"
#include "medialistmodel.h"
#include <QModelIndex>
#include <QString>

MediaFilterProxyModel::MediaFilterProxyModel(QObject *parent)
    : QSortFilterProxyModel(parent)
{
}

void MediaFilterProxyModel::setCategoryFilter(const QString &category) {
    m_categoryFilter = category;
    invalidateFilter();
    sort(0, Qt::AscendingOrder);
}

void MediaFilterProxyModel::setSearchFilter(const QString &searchText) {
    m_searchText = searchText;
    invalidateFilter();
    sort(0, Qt::AscendingOrder);
}
// filtra scientifico e politico come -> articoli
bool MediaFilterProxyModel::filterAcceptsRow(int source_row, const QModelIndex &source_parent) const {
    QModelIndex index = sourceModel()->index(source_row, 0, source_parent);
    // Filtro per categoria
    if(!m_categoryFilter.isEmpty()) {
        QVariant typeData = sourceModel()->data(index, MediaListModel::MediaTypeRole);
        QString mediaType = typeData.toString();
        if(m_categoryFilter == "Articoli") {
            // Accetta sia articoli scientifici che politici
            if(mediaType != "ArticoloScientifico" && mediaType != "ArticoloPolitico")
                return false;
        } else if(mediaType != m_categoryFilter) {
            return false;
        }
    }
    // Filtro per ricerca
    if(!m_searchText.isEmpty()) {
        QString title = sourceModel()->data(index, Qt::DisplayRole).toString();
        QString description = sourceModel()->data(index, MediaListModel::DescriptionRole).toString();
        if(!title.contains(m_searchText, Qt::CaseInsensitive) &&
            !description.contains(m_searchText, Qt::CaseInsensitive))
            return false;
    }
    return true;
}


bool MediaFilterProxyModel::lessThan(const QModelIndex &left,
    const QModelIndex &right) const
    {
        QString l = sourceModel()->data(left, Qt::DisplayRole).toString();
        QString r = sourceModel()->data(right, Qt::DisplayRole).toString();
        return QString::localeAwareCompare(l, r) < 0;
    }
