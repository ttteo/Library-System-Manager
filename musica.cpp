#include "musica.h"
#include <QJsonObject>
#include <QString>

Musica::Musica(const QString &title, int annoPubblicazione, const QString &genere,
               const QString &cantante, int durata, const QString &description, const QString &photoPath)
    : Media(title, annoPubblicazione, description, photoPath), m_genere(genere), m_cantante(cantante), m_durata(durata) {
}

Musica::~Musica() {
}

QString Musica::getGenere() const {
    return m_genere;
}

QString Musica::getCantante() const {
    return m_cantante;
}

int Musica::getDurata() const {
    return m_durata;
}

// --- setter per Edit ---
void Musica::setGenere(const QString &g) {
    m_genere = g;
}

void Musica::setCantante(const QString &c) {
    m_cantante = c;
}

void Musica::setDurata(int d) {
    m_durata = d;
}



QJsonObject Musica::toJson() const {
    QJsonObject obj;
    obj["type"] = "Musica";
    obj["title"] = m_title;
    obj["annoPubblicazione"] = m_annoPubblicazione;
    obj["genere"] = m_genere;
    obj["cantante"] = m_cantante;
    obj["durata"] = m_durata;
    obj["description"] = m_description;
    obj["photoPath"] = m_photoPath;
    return obj;
}

QString Musica::displayInfo() const {
    return QStringLiteral("Musica: %1 | Genere: %2 | Cantante: %3 | Durata: %4")
    .arg(m_title, m_genere, m_cantante, QString::number(m_durata));
}
