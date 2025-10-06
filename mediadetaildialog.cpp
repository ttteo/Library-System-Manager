#include "mediadetaildialog.h"
#include "media.h"
#include "film.h"
#include "musica.h"
#include "podcast.h"
#include "articolo.h"
#include <QVBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QPixmap>

MediaDetailDialog::MediaDetailDialog(Media* media, QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle(media->getTitle());
    QVBoxLayout* layout = new QVBoxLayout(this);

    // se presente, visualizza la foto
    m_photoLabel = new QLabel(this);
    QPixmap pix(media->getPhotoPath());
    if(!pix.isNull()){
        m_photoLabel->setPixmap(pix.scaled(200, 300, Qt::KeepAspectRatio));
    }else{
        m_photoLabel->setText("No Image");
        qDebug() << "Immagine non trovata:" << media->getPhotoPath();
    }
    layout->addWidget(m_photoLabel);

    // blocco anno
    QLabel* yearLabel = new QLabel(
        QString("Anno: %1").arg(media->getAnnoPubblicazione()), this);
    layout->addWidget(yearLabel);

    // Visualizza la descrizione
    m_descriptionLabel = new QLabel(media->getDescription(), this);
    m_descriptionLabel->setWordWrap(true);
    layout->addWidget(m_descriptionLabel);

    if (Film *film = dynamic_cast<Film*>(media)) {
        QLabel* registaLabel = new QLabel(QString("Regista: %1").arg(film->getRegista()), this);
        layout->addWidget(registaLabel);

        QLabel* durataLabel = new QLabel(QString("Durata: %1 minuti").arg(film->getDurata()), this);
        layout->addWidget(durataLabel);

        QLabel* genereLabel = new QLabel(QString("Genere: %1").arg(film->getGenere()), this);
        layout->addWidget(genereLabel);
    }

    else if (Musica *musica = dynamic_cast<Musica*>(media)) {
        QLabel* durataLabel = new QLabel(QString("Durata: %1 secondi").arg(musica->getDurata()), this);
        layout->addWidget(durataLabel);

        QLabel* genereLabel = new QLabel(QString("Genere: %1").arg(musica->getGenere()), this);
        layout->addWidget(genereLabel);

        QLabel* cantanteLabel = new QLabel(QString("Cantante: %1").arg(musica->getCantante()), this);
        layout->addWidget(cantanteLabel);
    }

    else if (Podcast *podcast = dynamic_cast<Podcast*>(media)) {
        QLabel* durataLabel = new QLabel(QString("Durata: %1 secondi").arg(podcast->getDurata()), this);
        layout->addWidget(durataLabel);

        QLabel* autoriLabel = new QLabel(QString("Autori: %1").arg(podcast->getAutori().join(", ")), this);
        layout->addWidget(autoriLabel);

        QLabel* puntataLabel = new QLabel(QString("Puntata: %1").arg(podcast->getPuntata()), this);
        layout->addWidget(puntataLabel);
    }
    else if (Articolo *articolo =dynamic_cast<Articolo*>(media)){
        QLabel* NomeRivistaLabel = new QLabel(QString("Nome Rivista: %1 ").arg(articolo->getNomeRivista()), this);
            layout->addWidget(NomeRivistaLabel);

        QLabel* autoriLabel = new QLabel(QString("Autori: %1").arg(articolo->getAutore()), this);
            layout->addWidget(autoriLabel);

    }

    m_closeButton = new QPushButton("Close", this);
    layout->addWidget(m_closeButton);
    connect(m_closeButton, &QPushButton::clicked, this, &MediaDetailDialog::accept);

    setLayout(layout);


}

MediaDetailDialog::~MediaDetailDialog() {}
