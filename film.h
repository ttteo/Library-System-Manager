#ifndef FILM_H
#define FILM_H

#include "media.h"

class Film : public Media {
public:
    Film(const QString &title, int annoPubblicazione, const QString &genere,
         const QString &regista, int durata,
         const QString &description = "", const QString &photoPath = "");
    virtual ~Film();

    QString getGenere() const;
    QString getRegista() const;
    int getDurata() const;

    void setGenere(const QString &g);
    void setRegista(const QString &r);
    void setDurata(int d);


    QJsonObject toJson() const override;
    QString displayInfo() const override;

private:
    QString m_genere;
    QString m_regista;
    int m_durata;
};

#endif // FILM_H
