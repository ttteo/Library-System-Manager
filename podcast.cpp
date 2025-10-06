#include "podcast.h"
#include <QJsonObject>
#include <QJsonArray>
#include <QString>

Podcast::Podcast(const QString &title, int annoPubblicazione, const QDate &giornoPubblicazione,
                 const QStringList &autori, int durata, int puntata, const QString &description, const QString &photoPath)
    : Media(title, annoPubblicazione, description, photoPath), m_giornoPubblicazione(giornoPubblicazione),
    m_autori(autori), m_durata(durata), m_puntata(puntata) {
}

Podcast::~Podcast() {
}

QDate Podcast::getGiornoPubblicazione() const {
    return m_giornoPubblicazione;
}

QStringList Podcast::getAutori() const {
    return m_autori;
}

int Podcast::getDurata() const {
    return m_durata;
}

int Podcast::getPuntata() const {
    return m_puntata;
}

// --- setter per Edit ---
void Podcast::setGiornoPubblicazione(const QDate &date) {
    m_giornoPubblicazione = date;
}

void Podcast::setAutori(const QStringList &authors) {
    m_autori = authors;
}

void Podcast::setDurata(int d) {
    m_durata = d;
}

void Podcast::setPuntata(int p) {
    m_puntata = p;
}

QJsonObject Podcast::toJson() const {
    QJsonObject obj;
    obj["type"] = "Podcast";
    obj["title"] = m_title;
    obj["annoPubblicazione"] = m_annoPubblicazione;
    obj["giornoPubblicazione"] = m_giornoPubblicazione.toString(Qt::ISODate);
    obj["photoPath"] = m_photoPath;

    QJsonArray autoriArray;
    for(const QString &autore : m_autori) {
        autoriArray.append(autore);
    }
    obj["autori"] = autoriArray;
    obj["durata"] = m_durata;
    obj["puntata"] = m_puntata;
    return obj;
}

QString Podcast::displayInfo() const {
    return QString("Podcast: %1 | Giorno: %2 | Durata: %3 | Puntata: %4")   //qui warning, potrei usare stringa di codice presente in musica.cpp ma non cambia niente
    .arg(m_title)
        .arg(m_giornoPubblicazione.toString(Qt::ISODate))
        .arg(m_durata)
        .arg(m_puntata);
}

