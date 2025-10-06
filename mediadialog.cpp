#include "mediadialog.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QLabel>
#include <QLineEdit>
#include <QSpinBox>
#include <QTextEdit>
#include <QComboBox>
#include <QStackedWidget>
#include <QPushButton>
#include <QFileDialog>
#include <QStringList>

MediaDialog::MediaDialog(QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle("Add Media");
    resize(400, 300);

    auto *mainLay = new QVBoxLayout(this);

    // Combobox categorie
    m_categoryCombo = new QComboBox(this);
    m_categoryCombo->addItems({"Film", "Musica", "Podcast", "Articolo"});
    mainLay->addWidget(m_categoryCombo);

    // StackedWidget
    m_stack = new QStackedWidget(this);
    m_filmPage    = createFilmPage();
    m_musicPage   = createMusicPage();
    m_podcastPage = createPodcastPage();
    m_artPage     = createArtPage();

    m_stack->addWidget(m_filmPage);
    m_stack->addWidget(m_musicPage);
    m_stack->addWidget(m_podcastPage);
    m_stack->addWidget(m_artPage);
    mainLay->addWidget(m_stack);

    connect(m_categoryCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &MediaDialog::onCategoryChanged);

    // Bottoni OK/Cancel
    auto *btnLay = new QHBoxLayout;
    btnLay->addStretch();
    m_okButton     = new QPushButton("OK", this);
    m_cancelButton = new QPushButton("Cancel", this);
    btnLay->addWidget(m_okButton);
    btnLay->addWidget(m_cancelButton);
    mainLay->addLayout(btnLay);

    connect(m_browseButton, &QPushButton::clicked, this, &MediaDialog::onBrowse);
    connect(m_okButton,    &QPushButton::clicked, this, &MediaDialog::onAccept);
    connect(m_cancelButton,&QPushButton::clicked, this, &MediaDialog::reject);
}

QWidget* MediaDialog::createFilmPage()
{
    QWidget *w = new QWidget(this);
    auto *lay = new QFormLayout(w);
    m_titleEdit    = new QLineEdit(w);
    m_yearSpin     = new QSpinBox(w);     m_yearSpin->setRange(1900,2100);
    m_genreEdit    = new QLineEdit(w);
    m_directorEdit = new QLineEdit(w);
    m_durationSpin = new QSpinBox(w);     m_durationSpin->setRange(1,1000);
    m_descriptionEdit = new QLineEdit(w);
    m_photoPathEdit   = new QLineEdit(w);
    m_browseButton    = new QPushButton("Browse", w);

    lay->addRow("Title:",     m_titleEdit);
    lay->addRow("Year:",      m_yearSpin);
    lay->addRow("Genre:",     m_genreEdit);
    lay->addRow("Director:",  m_directorEdit);
    lay->addRow("Duration:",  m_durationSpin);
    lay->addRow("Description:",m_descriptionEdit);
    auto *h = new QHBoxLayout;
    h->addWidget(m_photoPathEdit);
    h->addWidget(m_browseButton);
    lay->addRow("Photo:", h);

    return w;
}

QWidget* MediaDialog::createMusicPage()
{
    QWidget *w = new QWidget(this);
    auto *lay = new QFormLayout(w);
    m_musicTitle       = new QLineEdit(w);
    m_musicYear        = new QSpinBox(w);     m_musicYear->setRange(1900,2100);
    m_musicGenre       = new QLineEdit(w);
    m_musicSinger      = new QLineEdit(w);
    m_musicDuration    = new QSpinBox(w);     m_musicDuration->setRange(1,10000);
    m_musicDescription = new QLineEdit(w);
    m_musicPhoto       = new QLineEdit(w);

    lay->addRow("Title:",        m_musicTitle);
    lay->addRow("Year:",         m_musicYear);
    lay->addRow("Genre:",        m_musicGenre);
    lay->addRow("Singer:",       m_musicSinger);
    lay->addRow("Duration:",     m_musicDuration);
    lay->addRow("Description:",  m_musicDescription);
    lay->addRow("Photo Path:",   m_musicPhoto);

    return w;
}

QWidget* MediaDialog::createPodcastPage()
{
    QWidget *w = new QWidget(this);
    auto *lay = new QFormLayout(w);
    m_podcastTitle       = new QLineEdit(w);
    m_podcastYear        = new QSpinBox(w);  m_podcastYear->setRange(2000,2100);
    m_podcastHosts       = new QTextEdit(w); m_podcastHosts->setFixedHeight(60);
    m_podcastDuration    = new QSpinBox(w);  m_podcastDuration->setRange(1,100000);
    m_podcastEpisode     = new QSpinBox(w);  m_podcastEpisode->setRange(1,1000);
    m_podcastDescription = new QLineEdit(w);
    m_podcastPhoto       = new QLineEdit(w);

    lay->addRow("Title:",        m_podcastTitle);
    lay->addRow("Year:",         m_podcastYear);
    lay->addRow("Hosts (comma):",m_podcastHosts);
    lay->addRow("Duration:",     m_podcastDuration);
    lay->addRow("Episode #: ",   m_podcastEpisode);
    lay->addRow("Description:",  m_podcastDescription);
    lay->addRow("Photo Path:",   m_podcastPhoto);

    return w;
}

QWidget* MediaDialog::createArtPage()
{
    QWidget *w = new QWidget(this);
    auto *lay = new QFormLayout(w);
    m_artTitle       = new QLineEdit(w);
    m_artYear        = new QSpinBox(w);     m_artYear->setRange(1900,2100);
    m_artJournal     = new QLineEdit(w);
    m_artAuthors     = new QTextEdit(w);    m_artAuthors->setFixedHeight(60);
    m_artPages       = new QSpinBox(w);     m_artPages->setRange(1,1000);
    m_artDescription = new QLineEdit(w);
    m_artPhoto       = new QLineEdit(w);

    lay->addRow("Title:",        m_artTitle);
    lay->addRow("Year:",         m_artYear);
    lay->addRow("Journal:",      m_artJournal);
    lay->addRow("Author:", m_artAuthors);
    lay->addRow("Pages:",         m_artPages);
    lay->addRow("Description:",   m_artDescription);
    lay->addRow("Photo Path:",    m_artPhoto);

    return w;
}


void MediaDialog::onCategoryChanged(int idx)
{
    m_stack->setCurrentIndex(idx);
}

void MediaDialog::onBrowse()
{
    QString f = QFileDialog::getOpenFileName(this, "Select Photo", "", "Images (*.png *.jpg *.jpeg)");
    if(!f.isEmpty())
        m_photoPathEdit->setText(f);
}

void MediaDialog::onAccept()
{
    // validazioni di base
    if (m_categoryCombo->currentText() == "Film" &&
        m_titleEdit->text().isEmpty())
    {
        return;
    }
    accept();
}

// --- ------------ --- Getters

QString MediaDialog::getTitle()      const { return m_titleEdit->text(); }
int     MediaDialog::getYear()       const { return m_yearSpin->value(); }
QString MediaDialog::getGenre()      const { return m_genreEdit->text(); }
QString MediaDialog::getDirector()   const { return m_directorEdit->text(); }
int     MediaDialog::getDuration()   const { return m_durationSpin->value(); }
QString MediaDialog::getDescription()const { return m_descriptionEdit->text(); }
QString MediaDialog::getPhotoPath()  const { return m_photoPathEdit->text(); }

QString     MediaDialog::getSinger() const { return m_musicSinger->text(); }

QStringList MediaDialog::getHosts()  const {
    return m_podcastHosts->toPlainText().split(',', Qt::SkipEmptyParts);
}
int MediaDialog::getEpisode() const {
    return m_podcastEpisode->value();
}

QString     MediaDialog::getJournal() const { return m_artJournal->text(); }
QStringList MediaDialog::getAuthors() const {
    return m_artAuthors->toPlainText().split(',', Qt::SkipEmptyParts);
}


// -----setters (per edit)
void MediaDialog::setTitle(const QString &s)       { m_titleEdit->setText(s); }
void MediaDialog::setYear(int y)                   { m_yearSpin->setValue(y); }
void MediaDialog::setGenre(const QString &s)       { m_genreEdit->setText(s); }
void MediaDialog::setDirector(const QString &s)    { m_directorEdit->setText(s); }
void MediaDialog::setDuration(int d)               { m_durationSpin->setValue(d); }
void MediaDialog::setDescription(const QString &s) { m_descriptionEdit->setText(s); }
void MediaDialog::setPhotoPath(const QString &s)   { m_photoPathEdit->setText(s); }

void MediaDialog::setSinger(const QString &s)      { m_musicSinger->setText(s); }
void MediaDialog::setHosts(const QStringList &l)   { m_podcastHosts->setPlainText(l.join(',')); }
void MediaDialog::setJournal(const QString &s)     { m_artJournal->setText(s); }
void MediaDialog::setAuthors(const QStringList &l) { m_artAuthors->setPlainText(l.join(',')); }
void MediaDialog::setEpisode(int e)                { m_podcastEpisode->setValue(e); }

MediaDialog::~MediaDialog()
{

}
