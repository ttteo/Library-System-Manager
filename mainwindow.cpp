#include "mainwindow.h"
#include "mediadialog.h"
#include "mediadetaildialog.h"
#include "film.h"
#include "musica.h"
#include "podcast.h"
#include "articolo.h"
#include "medialistmodel.h"
#include "mediafilterproxymodel.h"

#include <QMenuBar>
#include <QToolBar>
#include <QListWidget>
#include <QListView>
#include <QLineEdit>
#include <QDockWidget>
#include <QInputDialog>
#include <QDate>
#include <QVBoxLayout>
#include <QDebug>
#include <QFileDialog>
#include <QMessageBox>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent),
    m_fileMenu(nullptr),
    /*m_manageAction(nullptr),*/
    m_addAction(nullptr),
    m_exitAction(nullptr),
    m_editAction(nullptr),
    m_removeAction(nullptr),
    m_categoryList(nullptr),
    m_mediaListView(nullptr),
    m_mediaListModel(nullptr),
    m_proxyModel(nullptr),
    m_searchEdit(nullptr)
{
    createMenus();
    createToolbar();
    createCategoryPanel();
    createCentralView();
    applyStyleSheet();

    setWindowTitle("Library System Manager");
    resize(1000, 600);
}

MainWindow::~MainWindow() {}

void MainWindow::createMenus()
{
    m_fileMenu = menuBar()->addMenu(tr("&File"));

    // 1) OPEN FILE + SHORTCUT ctl+o
    m_openAction = new QAction(tr("Open…"), this);
    m_openAction->setShortcut(QKeySequence::Open);      // Ctrl+O
    connect(m_openAction, &QAction::triggered, this, &MainWindow::onOpen);
    m_fileMenu->addAction(m_openAction);

    // 2) SAVE FILE + shortcut ctrl + s
    m_saveAction = new QAction(tr("Save…"), this);
    m_saveAction->setShortcut(QKeySequence::Save);
    connect(m_saveAction, &QAction::triggered, this, &MainWindow::onSave);
    m_fileMenu->addAction(m_saveAction);


    m_removeAction = new QAction(tr("Remove Media"), this);
    m_addAction    = new QAction(tr("Add Media"),    this);
    m_editAction   = new QAction(tr("Edit Media"), this);
    m_exitAction   = new QAction(tr("Exit"),         this);

    connect(m_removeAction, &QAction::triggered, this, &MainWindow::onRemoveMedia);
    connect(m_editAction,   &QAction::triggered, this, &MainWindow::onEditMedia);
    connect(m_addAction,    &QAction::triggered, this, &MainWindow::onAddMedia);
    connect(m_exitAction,   &QAction::triggered, this, &MainWindow::close);


    m_fileMenu->addAction(m_removeAction);
    m_fileMenu->addAction(m_addAction);
    m_fileMenu->addAction(m_editAction);
    m_fileMenu->addSeparator();
    m_fileMenu->addAction(m_exitAction);
}

void MainWindow::createToolbar()
{
    QToolBar* tb = addToolBar("Main Toolbar");

    m_addAction->setIcon(QIcon(":/logo/img/add_logo"));
    m_editAction->setIcon(QIcon(":/logo/img/edit_logo"));
    m_removeAction = new QAction(QIcon(":/logo/img/remove_logo"),tr("Remove Media"), this);
    connect(m_removeAction, &QAction::triggered, this, &MainWindow::onRemoveMedia);

    tb->addAction(m_addAction);
    tb->addAction(m_editAction);
    tb->addAction(m_removeAction);

    m_searchEdit = new QLineEdit(this);
    m_searchEdit->setPlaceholderText("Search...");
    connect(m_searchEdit, &QLineEdit::textChanged, this, &MainWindow::onSearchTextChanged);
    tb->addWidget(m_searchEdit);
}

void MainWindow::createCategoryPanel()
{
    QWidget* left = new QWidget(this);
    QVBoxLayout* layout = new QVBoxLayout(left);

    m_categoryList = new QListWidget(left);
    m_categoryList->addItems({ "Film", "Musica", "Podcast" , "Articoli" });
    connect(m_categoryList, &QListWidget::currentRowChanged,
            this, &MainWindow::onCategoryChanged);

    layout->addWidget(m_categoryList);
    left->setLayout(layout);

    QDockWidget* dock = new QDockWidget(tr("Categorie"), this);
    dock->setWidget(left);
    dock->setFeatures(QDockWidget::NoDockWidgetFeatures);
    addDockWidget(Qt::LeftDockWidgetArea, dock);
}

void MainWindow::createCentralView()
{
    m_mediaListModel = new MediaListModel(this);
    m_proxyModel     = new MediaFilterProxyModel(this);
    m_proxyModel->setSourceModel(m_mediaListModel);

    // ordine alfabetico
    m_proxyModel->setSortRole(Qt::DisplayRole);
    m_proxyModel->sort(0, Qt::AscendingOrder);

    m_mediaListView = new QListView(this);
    m_mediaListView->setModel(m_proxyModel);
    m_mediaListView->setViewMode(QListView::IconMode);
    m_mediaListView->setIconSize(QSize(80,100));
    m_mediaListView->setSpacing(10);
    m_mediaListView->setResizeMode(QListView::Adjust);

    // dimensione fissa delle celle
    constexpr QSize iconSz(80,100);
    constexpr int   textH  = 40;
    m_mediaListView->setGridSize(
        QSize(iconSz.width() + 20,
              iconSz.height() + textH));

    m_mediaListView->setWordWrap(true);
    m_mediaListView->setTextElideMode(Qt::ElideRight);

    connect(m_mediaListView, &QListView::doubleClicked,
            this, &MainWindow::onMediaDoubleClicked);

    setCentralWidget(m_mediaListView);
}

void MainWindow::applyStyleSheet()
{
    setStyleSheet(
        "QWidget { background-color: #ffffff; color: #000000; }"
        "QMainWindow { background-color: #ffffff; }"
        "QListWidget { background-color: #ffffff; }"
        "QListView { background-color: #ffffff; }"
        "QMenuBar { background-color: #ffffff; }"
        "QToolBar { background-color: #c8c8c8; }"
        );
}

/*void MainWindow::onManageMedia()      // lo trovo inutile avendo già remove, add media ed edit media, ci penserò più in la
{
    qDebug() << "Manage Media clicked";
}*/

void MainWindow::onAddMedia()
{
    // scelta della categoria
    QStringList categories = { "Film", "Musica", "Podcast",
                              "Articolo Scientifico", "Articolo Politico" };
    bool ok = false;
    QString cat = QInputDialog::getItem(
        this, tr("Select Category"), tr("Category:"),
        categories, 0, false, &ok);
    if (!ok || cat.isEmpty())
        return;

    // visualizzazione dialog con campi comuni
    MediaDialog dlg(this);
    dlg.setWindowTitle(tr("Add %1").arg(cat));
    if (dlg.exec() != QDialog::Accepted)
        return;

    // creazione oggetto

    if (cat == "Film") {
        m_mediaListModel->addMedia(new Film(
            dlg.getTitle(),
            dlg.getYear(),
            dlg.getGenre(),
            dlg.getDirector(),
            dlg.getDuration(),
            dlg.getDescription(),
            dlg.getPhotoPath()
            ));
    }
    else if (cat == "Musica") {
        m_mediaListModel->addMedia(new Musica(
            dlg.getTitle(),
            dlg.getYear(),
            dlg.getGenre(),
            dlg.getDirector(),  // singer
            dlg.getDuration(),
            dlg.getDescription(),
            dlg.getPhotoPath()
            ));
    }
    else if (cat == "Podcast") {
        QStringList hosts = dlg.getDescription().split(',', Qt::SkipEmptyParts);
        m_mediaListModel->addMedia(new Podcast(
            dlg.getTitle(),
            dlg.getYear(),
            QDate::currentDate(),
            hosts,
            dlg.getDuration(),
            1,                // episodio
            dlg.getPhotoPath()
            ));
    }
    if (cat == "Articolo Scientifico") {
        m_mediaListModel->addMedia(new Scientifico(
            dlg.getTitle(),
            dlg.getYear(),
            dlg.getGenre(),     // uso di “Genre” per nome rivista
            dlg.getDirector(),   // uso di “Director” per autore
            dlg.getDescription(),
            dlg.getPhotoPath()
            ));
    }
    else if (cat == "Articolo Politico") {
         m_mediaListModel->addMedia(new Politico(
            dlg.getTitle(),
            dlg.getYear(),
            dlg.getGenre(),
            dlg.getDirector(),
            dlg.getDescription(),
            dlg.getPhotoPath()
            ));
    }

}

void MainWindow::onEditMedia()
{
    QModelIndex idx = m_mediaListView->currentIndex();
    if (!idx.isValid()) return;
    int row = m_proxyModel->mapToSource(idx).row();
    Media* media = m_mediaListModel->mediaAt(row);


    MediaDialog dlg(this);
    dlg.setWindowTitle(tr("Edit %1").arg(media->getTitle()));

    // setter in mediadialog
    dlg.setTitle(       media->getTitle());
    dlg.setYear(        media->getAnnoPubblicazione());
    dlg.setDescription( media->getDescription());
    dlg.setPhotoPath(   media->getPhotoPath());


    if (Film* f = dynamic_cast<Film*>(media)) {
        dlg.setGenre(   f->getGenere());
        dlg.setDirector(f->getRegista());
        dlg.setDuration(f->getDurata());
    }
    else if (Musica* m = dynamic_cast<Musica*>(media)) {
        dlg.setGenre(   m->getGenere());
        dlg.setSinger(  m->getCantante());
        dlg.setDuration(m->getDurata());
    }
    else if (Podcast* p = dynamic_cast<Podcast*>(media)) {
        dlg.setYear(      p->getGiornoPubblicazione().year());
        dlg.setHosts(     p->getAutori());
        dlg.setDuration(  p->getDurata());
        dlg.setEpisode(   p->getPuntata());
    }
    else if (Articolo* a = dynamic_cast<Articolo*>(media)) {
        dlg.setJournal(  a->getNomeRivista());
        dlg.setAuthors(  QStringList{ a->getAutore() });
    }

    if (dlg.exec() == QDialog::Accepted) {
        media->setTitle(      dlg.getTitle());
        media->setAnnoPubblicazione(dlg.getYear());
        media->setDescription(dlg.getDescription());
        media->setPhotoPath(  dlg.getPhotoPath());

        if (Film* f = dynamic_cast<Film*>(media)) {
            f->setGenere(   dlg.getGenre());
            f->setRegista(  dlg.getDirector());
            f->setDurata(   dlg.getDuration());
        }
        else if (Musica* m = dynamic_cast<Musica*>(media)) {
            m->setGenere(   dlg.getGenre());
            m->setCantante( dlg.getSinger());
            m->setDurata(   dlg.getDuration());
        }
        else if (Podcast* p = dynamic_cast<Podcast*>(media)) {
            p->setGiornoPubblicazione(QDate(dlg.getYear(),1,1));
            p->setAutori(dlg.getHosts());
            p->setDurata(  dlg.getDuration());
            p->setPuntata( dlg.getEpisode());
        }
        else if (Articolo* a = dynamic_cast<Articolo*>(media)) {
            a->setNomeRivista(dlg.getJournal());
            a->setAutore(    dlg.getAuthors().join(", "));
        }

        // notifico la vista
        QModelIndex topLeft     = m_proxyModel->mapFromSource(
            m_mediaListModel->index(row,0));
        QModelIndex bottomRight = topLeft;
        m_proxyModel->dataChanged(topLeft, bottomRight);
    }
}


void MainWindow::onRemoveMedia()
{
    QModelIndex idx = m_mediaListView->currentIndex();
    if (!idx.isValid()) return;
    int row = m_proxyModel->mapToSource(idx).row();
    m_mediaListModel->removeMediaAt(row);
}

void MainWindow::onCategoryChanged(int currentRow)
{
    switch (currentRow) {
    case 0: m_proxyModel->setCategoryFilter("Film");    break;
    case 1: m_proxyModel->setCategoryFilter("Musica");  break;
    case 2: m_proxyModel->setCategoryFilter("Podcast"); break;
    case 3: m_proxyModel->setCategoryFilter("Articoli"); break;

    }
}

void MainWindow::onSearchTextChanged(const QString &text)
{
    m_proxyModel->setSearchFilter(text);
}

void MainWindow::onMediaDoubleClicked(const QModelIndex &index)
{
    int row = m_proxyModel->mapToSource(index).row();
    Media* media = m_mediaListModel->mediaAt(row);
    MediaDetailDialog dlg(media, this);
    dlg.exec();
}

void MainWindow::onOpen()
{
    QString fileName = QFileDialog::getOpenFileName(
        this, tr("Open library"), QDir::homePath(),
        tr("JSON Files (*.json);;All Files (*)")
        );
    if (fileName.isEmpty()) return;

    QString err;
    if (!m_mediaListModel->loadFromFile(fileName, &err)) {
        QMessageBox::critical(this, tr("Errore caricamento"), err);
    }
}

void MainWindow::onSave()
{
    QString fileName = QFileDialog::getSaveFileName(
        this, tr("Save library"), QDir::homePath() + "/library.json",
        tr("JSON Files (*.json);;All Files (*)")
        );
    if (fileName.isEmpty()) return;

    QString err;
    if (!m_mediaListModel->saveToJson(fileName, &err)) {
        QMessageBox::critical(this, tr("Errore salvataggio"), err);
    }
}
