QT       += core gui network

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++11

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    devicecontroller.cpp \
    dmx.cpp \
    inputmanager.cpp \
    main.cpp \
    mainwindow.cpp \
    presets.cpp

HEADERS += \
    devicecontroller.h \
    dmx.h \
    inputmanager.h \
    mainwindow.h \
    presets.h

FORMS += \
    mainwindow.ui

# ---------- SDL2 ----------
unix:!macx {
    CONFIG += link_pkgconfig
    PKGCONFIG += sdl2
}

win32 {
    # À ADAPTER : dossier où vous avez extrait SDL2
    # MinGW : C:/SDL2/x86_64-w64-mingw32   |   MSVC : C:/SDL2 (avec include/ et lib/x64/)
    SDL2_DIR = C:/SDL2/x86_64-w64-mingw32

    INCLUDEPATH += $$SDL2_DIR/include/SDL2 $$SDL2_DIR/include
    LIBS += -L$$SDL2_DIR/lib -lSDL2
}


# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    res.qrc
