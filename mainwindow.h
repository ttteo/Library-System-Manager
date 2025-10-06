#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

class QListWidget;
class QListView;
class QAction;
class QMenu;
class QAction;
class QLineEdit;
class MediaListModel;
class MediaFilterProxyModel;
class QModelIndex;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onOpen();
    void onSave();
    /*void onManageMedia();*/
    void onAddMedia();
    void onEditMedia();
    void onRemoveMedia();
    void onCategoryChanged(int currentRow);
    void onSearchTextChanged(const QString &text);
    void onMediaDoubleClicked(const QModelIndex &index);

private:
    void createMenus();
    void createToolbar();
    void createCategoryPanel();
    void createCentralView();
    void applyStyleSheet();

    // Menu e Azioni
    QMenu*   m_fileMenu;
    QAction* m_openAction;
    QAction* m_saveAction;
    /*QAction* m_manageAction;*/
    QAction* m_addAction;
    QAction* m_exitAction;
    QAction* m_editAction;
    QAction* m_removeAction;

    // pannello categorie
    QListWidget* m_categoryList;

    // CW
    QListView*             m_mediaListView;
    MediaListModel*        m_mediaListModel;
    MediaFilterProxyModel* m_proxyModel;

    // barra di ricerca
    QLineEdit* m_searchEdit;
};

#endif // MAINWINDOW_H
