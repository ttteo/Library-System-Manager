#include "mainwindow.h"
#include <QDir>
#include <QDebug>
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    // TEST: quali file ci sono sotto ":/misc/img" ?
    QDir rdir(":/musica/img");
    QStringList keys = rdir.entryList(QDir::Files);
    qDebug() << "*** Risorse trovate in :/musica/img/";
    for (const QString &name : keys) {
        qDebug() << name;
    }
    qDebug() << "";
    MainWindow w;
    w.show();
    return a.exec();
}
