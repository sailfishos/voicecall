TEMPLATE = app
TARGET = tst_callbearer
QT = core dbus testlib
CONFIG += link_pkgconfig
PKGCONFIG += qofono-qt5

OBJECTS_DIR = $$OUT_PWD/.obj/bearer
MOC_DIR = $$OUT_PWD/.moc/bearer

OFONO = ../plugins/providers/ofono/src
INCLUDEPATH += ../lib/src ../src/dbus $$OFONO
LIBS += -L$$OUT_PWD/../lib/src -lvoicecall

HEADERS += ../src/dbus/voicecallhandlerdbusadapter.h \
           $$OFONO/ofonovoicecallhandler.h \
           $$OFONO/ofonovoicecallprovider.h

SOURCES += tst_callbearer.cpp \
           ../src/dbus/voicecallhandlerdbusadapter.cpp \
           $$OFONO/ofonovoicecallhandler.cpp \
           $$OFONO/ofonovoicecallprovider.cpp

target.path = /opt/tests/voicecall
INSTALLS += target
