#include "articolo.h"

Articolo::Articolo(const QString &title, int annoPubblicazione,
                   const QString &nomeRivista, const QString &autore, const QString &description, const QString &photoPath)
    : Media(title, annoPubblicazione, description, photoPath), m_nomeRivista(nomeRivista), m_autore(autore) {
}

Articolo::~Articolo() {
}

QString Articolo::getNomeRivista() const {
    return m_nomeRivista;
}

QString Articolo::getAutore() const {
    return m_autore;
}

// --- setter per Edit ---
void Articolo::setNomeRivista(const QString &rivista) {
    m_nomeRivista = rivista;
}

void Articolo::setAutore(const QString &autore) {
    m_autore = autore;
}
