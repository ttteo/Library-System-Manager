#include "film.h"
#include <QJsonObject>
#include <QString>

Film::Film(const QString &title, int annoPubblicazione, const QString &genere,
           const QString &regista, int durata,
           const QString &description, const QString &photoPath)
    : Media(title, annoPubblicazione, description, photoPath),
    m_genere(genere), m_regista(regista), m_durata(durata) {
}

Film::~Film() {}

QString Film::getGenere() const {
    return m_genere;
}

QString Film::getRegista() const {
    return m_regista;
}

int Film::getDurata() const {
    return m_durata;
}

void Film::setGenere(const QString &g) {
    m_genere = g;
}
void Film::setRegista(const QString &r) {
    m_regista = r;
}
void Film::setDurata(int d) {
    m_durata = d;
}

QJsonObject Film::toJson() const {
    QJsonObject obj;
    obj["type"] = "Film";
    obj["title"] = m_title;
    obj["annoPubblicazione"] = m_annoPubblicazione;
    obj["genere"] = m_genere;
    obj["regista"] = m_regista;
    obj["durata"] = m_durata;
    obj["description"] = m_description;
    obj["photoPath"] = m_photoPath;
    return obj;
}

QString Film::displayInfo() const {
    return QString("Film: %1\nGenere: %2\nRegista: %3\nDurata: %4 min\nDescrizione: %5")
    .arg(m_title).arg(m_genere).arg(m_regista).arg(m_durata).arg(m_description);
}
