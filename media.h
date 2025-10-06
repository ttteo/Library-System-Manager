#ifndef MEDIA_H
#define MEDIA_H

#include <QString>
#include <QJsonObject>

class Media {
public:
    Media(const QString &title, int annoPubblicazione,
          const QString &description = "", const QString &photoPath = "");
    virtual ~Media();

    QString getTitle() const;
    int getAnnoPubblicazione() const;
    QString getDescription() const;
    QString getPhotoPath() const;

    void setTitle(const QString &title);
    void setAnnoPubblicazione(int anno);
    void setDescription(const QString &description);
    void setPhotoPath(const QString &photoPath);

    virtual QJsonObject toJson() const = 0;
    virtual QString displayInfo() const = 0;

protected:
    QString m_title;
    int m_annoPubblicazione;
    QString m_description;
    QString m_photoPath;
};

#endif // MEDIA_H
