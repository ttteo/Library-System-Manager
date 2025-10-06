#ifndef MUSICA_H
#define MUSICA_H

#include "media.h"

class Musica : public Media {
public:
    Musica(const QString &title, int annoPubblicazione, const QString &genere,
           const QString &cantante, int durata, const QString &description = "", const QString &photoPath = "");
    virtual ~Musica();

    // getters
    QString getGenere() const;
    QString getCantante() const;
    int getDurata() const;

    void setGenere(const QString &g);
    void setCantante(const QString &c);
    void setDurata(int d);
    // overrie

    QJsonObject toJson() const override;
    QString displayInfo() const override;

private:
    QString m_genere;
    QString m_cantante;
    int m_durata;
};

#endif // MUSICA_H

