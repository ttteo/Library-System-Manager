// MediaListModel.h
#ifndef MEDIALISTMODEL_H
#define MEDIALISTMODEL_H

#include <QAbstractListModel>
#include <QVector>
#include <QIcon>
#include <QString>
#include <QJsonObject>
#include "media.h"
#include "film.h"
#include "musica.h"
#include "podcast.h"
#include "articolo.h"
#include "scientifico.h"
#include "politico.h"

class MediaListModel : public QAbstractListModel
{
    Q_OBJECT

public:
    enum Roles {
        MediaTypeRole   = Qt::UserRole + 1,
        DescriptionRole,
        PhotoRole
    };

    explicit MediaListModel(QObject *parent = nullptr);
    ~MediaListModel() override;

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;

    void addMedia(Media* media);
    Media* mediaAt(int row) const;
    void removeMediaAt(int row);

    ////JSON Persitence letsgoski ------------ esteso entrambe le funzioni per garantire robustezza ed efficienza per il caricamento/salvataggio dei file JSON
    bool saveToJson(const QString &filePath, QString *errorMsg = nullptr) const;      /// Salva tutti i media su file JSON. Restituisce true se ok, false in caso di errore.
    bool loadFromFile(const QString &filePath, QString *errorMsg = nullptr);    /// Carica tutti i media da file JSON. Restituisce true se ok, false in caso di errore.

private:
    QVector<Media*> m_media;
};

#endif // MEDIALISTMODEL_H
