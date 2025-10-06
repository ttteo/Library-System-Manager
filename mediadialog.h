#ifndef MEDIADIALOG_H
#define MEDIADIALOG_H

#include <QDialog>

class QComboBox;
class QStackedWidget;
class QWidget;
class QLineEdit;
class QSpinBox;
class QPushButton;
class QTextEdit;
class QDateEdit;

class MediaDialog : public QDialog {
    Q_OBJECT
public:
    explicit MediaDialog(QWidget *parent = nullptr);
    ~MediaDialog();


    QString getTitle() const;
    int     getYear() const;
    QString getGenre() const;
    QString getDirector() const;
    int     getDuration() const;
    QString getDescription() const;
    QString getPhotoPath() const;


    QString getSinger() const;
    QStringList getHosts() const;
    QString getJournal() const;
    QStringList getAuthors() const;
    int         getEpisode() const;

    void setTitle(const QString &s);
    void setYear(int y);
    void setGenre(const QString &s);
    void setDirector(const QString &s);
    void setDuration(int d);
    void setDescription(const QString &s);
    void setPhotoPath(const QString &s);
    void setSinger(const QString &s);
    void setHosts(const QStringList &l);
    void setJournal(const QString &s);
    void setAuthors(const QStringList &l);
    void setEpisode(int e);

private slots:
    void onBrowse();
    void onAccept();
    void onCategoryChanged(int);

private:
    QComboBox*      m_categoryCombo;
    QStackedWidget* m_stack;

    // pagina film
    QWidget*        m_filmPage;
    QLineEdit*      m_titleEdit;
    QSpinBox*       m_yearSpin;
    QLineEdit*      m_genreEdit;
    QLineEdit*      m_directorEdit;
    QSpinBox*       m_durationSpin;
    QLineEdit*      m_descriptionEdit;
    QLineEdit*      m_photoPathEdit;
    QPushButton*    m_browseButton;

    // pagina musica
    QWidget*        m_musicPage;
    QLineEdit*      m_musicTitle;
    QSpinBox*       m_musicYear;
    QLineEdit*      m_musicGenre;
    QLineEdit*      m_musicSinger;
    QSpinBox*       m_musicDuration;
    QLineEdit*      m_musicDescription;
    QLineEdit*      m_musicPhoto;

//pagina podcast
    QWidget*        m_podcastPage;
    QLineEdit*      m_podcastTitle;
    QSpinBox*       m_podcastYear;
    QTextEdit*      m_podcastHosts;
    QSpinBox*       m_podcastDuration;
    QSpinBox*       m_podcastEpisode;
    QLineEdit*      m_podcastDescription;
    QLineEdit*      m_podcastPhoto;

    //pagina articolo
    QWidget*        m_artPage;
    QLineEdit*      m_artTitle;
    QSpinBox*       m_artYear;
    QLineEdit*      m_artJournal;
    QTextEdit*      m_artAuthors;
    QSpinBox*       m_artPages;          // se sono presenti pagine
    QLineEdit*      m_artDescription;
    QLineEdit*      m_artPhoto;

    QPushButton*    m_okButton;
    QPushButton*    m_cancelButton;

    QWidget* createFilmPage();
    QWidget* createMusicPage();
    QWidget* createPodcastPage();
    QWidget* createArtPage();
};

#endif // MEDIADIALOG_H
