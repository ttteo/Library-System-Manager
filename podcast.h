#ifndef PODCAST_H
#define PODCAST_H

#include "media.h"
#include <QDate>
#include <QStringList>

class Podcast : public Media {
public:
    Podcast(const QString &title, int annoPubblicazione, const QDate &giornoPubblicazione,
            const QStringList &autori, int durata, int puntata, const QString &description = "", const QString &photoPath = "");
    virtual ~Podcast();

    QDate getGiornoPubblicazione() const;
    QStringList getAutori() const;
    int getDurata() const;
    int getPuntata() const;

    void setGiornoPubblicazione(const QDate &date);
    void setAutori(const QStringList &authors);
    void setDurata(int d);
    void setPuntata(int p);

    QJsonObject toJson() const override;
    QString displayInfo() const override;

private:
    QDate m_giornoPubblicazione;
    QStringList m_autori;
    int m_durata;
    int m_puntata;
};

#endif
