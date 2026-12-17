#QT      += core gui

CONFIG -= qt
CONFIG += console
CONFIG += c++11 sse2

# The following define makes your compiler emit warnings if you use
# any Qt feature that has been marked deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
DEFINES += QT_DEPRECATED_WARNINGS

# You can also make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

DEFINES -= UNICODE _UNICODE
DEFINES += CGL_USE_GLFW
DEFINES += CGL_USE_GLEW
DEFINES += GLEW_STATIC
DEFINES += CGL_USE_IMGUI_DOCKING

# platform
contains(QT_ARCH, i386) {
    PLATFORM = x86
}
else {
    PLATFORM = x64
}

include(X:/lib/gl.pri)

# target
#TARGET = console
DESTDIR = bin
DLLDESTDIR = bin

# include and library directory
INCLUDEPATH += "include"
LIBS += -L./lib
LIBS += -L./lib/$${PLATFORM}

INCLUDEPATH += "x:/include"
LIBS += -Lx:/lib/windows/gcc/$${PLATFORM}

# intermediate directory
CONFIG(debug, debug|release) {
    MOC_DIR = obj/$${PLATFORM}/debug/moc
    OBJECTS_DIR = obj/$${PLATFORM}/debug
    RCC_DIR = obj/$${PLATFORM}/debug/rcc
    UI_DIR = obj/$${PLATFORM}/debug/ui
} else {
    MOC_DIR = obj/$${PLATFORM}/release/moc
    OBJECTS_DIR = obj/$${PLATFORM}/release
    RCC_DIR = obj/$${PLATFORM}/release/rcc
    UI_DIR = obj/$${PLATFORM}/release/ui
}

SOURCES += \
    glapi.cpp \
    glewpaser.cpp \
    main.cpp \
    pch.cpp \
    ui.cpp \
    utils.cpp

HEADERS += \
    glapi.h \
    glewpaser.h \
    pch.h \
    ui.h \
    utils.h

# Default rules for deployment.
unix {
    target.path = /usr/lib
}
!isEmpty(target.path): INSTALLS += target
