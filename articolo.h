#ifndef ARTICOLO_H
#define ARTICOLO_H

#include "media.h"

class Articolo : public Media {
public:
    Articolo(const QString &title, int annoPubblicazione,
             const QString &nomeRivista, const QString &autore,  const QString &description = "", const QString &photoPath = "");
    virtual ~Articolo();

    QString getNomeRivista() const;
    QString getAutore() const;

    // setter per Edit
    void setNomeRivista(const QString &rivista);
    void setAutore(const QString &autore);

    virtual QJsonObject toJson() const override = 0;
    virtual QString displayInfo() const override = 0;

protected:
    QString m_nomeRivista;
    QString m_autore;
};

#endif // ARTICOLO_H
