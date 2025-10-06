#include "media.h"

Media::Media(const QString &title, int annoPubblicazione,
             const QString &description, const QString &photoPath)
    : m_title(title), m_annoPubblicazione(annoPubblicazione),
    m_description(description), m_photoPath(photoPath) {
}

Media::~Media() {}

QString Media::getTitle() const {
    return m_title;
}

int Media::getAnnoPubblicazione() const {
    return m_annoPubblicazione;
}

QString Media::getDescription() const {
    return m_description;
}

QString Media::getPhotoPath() const {
    return m_photoPath;
}

void Media::setTitle(const QString &title) { m_title = title; }
void Media::setAnnoPubblicazione(int anno) { m_annoPubblicazione = anno; }

void Media::setDescription(const QString &description) {
    m_description = description;
}

void Media::setPhotoPath(const QString &photoPath) {
    m_photoPath = photoPath;
}
