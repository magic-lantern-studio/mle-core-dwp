QT -= gui

CONFIG += c++11 console
CONFIG -= app_bundle

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

DEFINES += MLE_NOT_UTIL_DLL MLE_NOT_MATH_DLL MLE_NOT_DWP_DLL
CONFIG(debug, debug|release) {
    DEFINES += MLE_DEBUG DEBUG
    LIB_SUFFIX = d
}

# MLE_ROOT, /opt/MagicLantern if not set, has the installed libraries and
# takes the install.
MLE_ROOT = $$(MLE_ROOT)
isEmpty(MLE_ROOT): MLE_ROOT = /opt/MagicLantern

INCLUDEPATH += $$PWD/../../common/include $$PWD/../../linux/include $$MLE_ROOT/include

SOURCES += \
        $$PWD/../../common/test/dwpCheckerTest.cpp

# Link with the static libraries, as the CMake build does. Install the
# workprint library (DWP.pro) before building this.
unix {
    MLE_LIBS = $$MLE_ROOT/lib/libdwp$${LIB_SUFFIX}.a \
        $$MLE_ROOT/lib/libmlmath$${LIB_SUFFIX}.a \
        $$MLE_ROOT/lib/libmlutil$${LIB_SUFFIX}.a
    LIBS += $$MLE_LIBS -ldl
    PRE_TARGETDEPS += $$MLE_LIBS
}

# Default rules for deployment, into MLE_ROOT.
unix {
    target.path = $$MLE_ROOT/bin
    INSTALLS += target
}
