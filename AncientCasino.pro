QT += core gui widgets

CONFIG += c++17
TARGET = AncientCasino
TEMPLATE = app

SOURCES += \
    main.cpp \
    database.cpp \
    mainwindow.cpp \
    loginwidget.cpp \
    playerlobby.cpp \
    profilewidget.cpp \
    farklegame.cpp \
    shutthebox.cpp \
    adminpanel.cpp

HEADERS += \
    models.h \
    database.h \
    mainwindow.h \
    loginwidget.h \
    playerlobby.h \
    profilewidget.h \
    farklegame.h \
    shutthebox.h \
    adminpanel.h

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
