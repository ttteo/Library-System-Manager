QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    articolo.cpp \
    film.cpp \
    main.cpp \
    mainwindow.cpp \
    media.cpp \
    mediadetaildialog.cpp \
    mediadialog.cpp \
    mediafilterproxymodel.cpp \
    medialistmodel.cpp \
    musica.cpp \
    podcast.cpp \
    politico.cpp \
    scientifico.cpp

HEADERS += \
    articolo.h \
    film.h \
    mainwindow.h \
    media.h \
    mediadetaildialog.h \
    mediadialog.h \
    mediafilterproxymodel.h \
    medialistmodel.h \
    musica.h \
    podcast.h \
    politico.h \
    scientifico.h

FORMS += \
    mainwindow.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    resources.qrc
