#ifndef MEDIAFILTERPROXYMODEL_H
#define MEDIAFILTERPROXYMODEL_H

#include <QSortFilterProxyModel>

class MediaFilterProxyModel : public QSortFilterProxyModel {
    Q_OBJECT
public:
    explicit MediaFilterProxyModel(QObject *parent = nullptr);

    void setCategoryFilter(const QString &category);
    void setSearchFilter(const QString &searchText);

protected:
    bool filterAcceptsRow(int source_row, const QModelIndex &source_parent) const override;
    bool lessThan(const QModelIndex &left, const QModelIndex &right) const override;

private:
    QString m_categoryFilter;
    QString m_searchText;
};

#endif // MEDIAFILTERPROXYMODEL_H
