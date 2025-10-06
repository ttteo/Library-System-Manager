#ifndef POLITICO_H
#define POLITICO_H

#include "articolo.h"

class Politico : public Articolo {
public:
    Politico(const QString &title, int annoPubblicazione,
             const QString &nomeRivista, const QString &autore, const QString &description = "", const QString &photoPath= "");
    virtual ~Politico();

    QJsonObject toJson() const override;
    QString displayInfo() const override;
};

#endif // POLITICO_H
