#ifndef SCIENTIFICO_H
#define SCIENTIFICO_H

#include "articolo.h"

class Scientifico : public Articolo {
public:
    Scientifico(const QString &title, int annoPubblicazione,
                const QString &nomeRivista, const QString &autore, const QString &description = "", const QString &photoPath = "");
    virtual ~Scientifico();

    QJsonObject toJson() const override;
    QString displayInfo() const override;
};

#endif // SCIENTIFICO_H
