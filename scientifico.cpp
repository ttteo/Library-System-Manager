#include "scientifico.h"
#include <QJsonObject>
#include <QString>

Scientifico::Scientifico(const QString &title, int annoPubblicazione,
                         const QString &nomeRivista, const QString &autore, const QString &description, const QString &photoPath)
    : Articolo(title, annoPubblicazione, nomeRivista, autore, description, photoPath) {
}

Scientifico::~Scientifico() {
}

QJsonObject Scientifico::toJson() const {
    QJsonObject obj;
    obj["type"] = "ArticoloScientifico";
    obj["title"] = m_title;
    obj["annoPubblicazione"] = m_annoPubblicazione;
    obj["nomeRivista"] = m_nomeRivista;
    obj["autore"] = m_autore;
    obj["description"] = m_description;
    obj["photoPath"] = m_photoPath;
    // qui potrei mettere eventuali campi per gli articoli scientifici,
    return obj;
}

QString Scientifico::displayInfo() const {
    return QString("Articolo Scientifico: %1 | Rivista: %2 | Autore: %3")
    .arg(m_title).arg(m_nomeRivista).arg(m_autore);
}
