#include "politico.h"
#include <QJsonObject>
#include <QString>

Politico::Politico(const QString &title, int annoPubblicazione,
                   const QString &nomeRivista, const QString &autore,const QString &description, const QString &photoPath)
    : Articolo(title, annoPubblicazione, nomeRivista, autore, description, photoPath) {
}

Politico::~Politico() {
}

QJsonObject Politico::toJson() const {
    QJsonObject obj;
    obj["type"] = "ArticoloPolitico";
    obj["title"] = m_title;
    obj["annoPubblicazione"] = m_annoPubblicazione;
    obj["nomeRivista"] = m_nomeRivista;
    obj["autore"] = m_autore;
    obj["description"] = m_description;
    obj["photoPath"] = m_photoPath;
    // come per scientifico.cpp,
    return obj;
}

QString Politico::displayInfo() const {
    return QString("Articolo Politico: %1 | Rivista: %2 | Autore: %3")
    .arg(m_title).arg(m_nomeRivista).arg(m_autore);
}
