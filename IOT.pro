#QT += quick serialport network sql
#QT += virtualkeyboard

QT += core quick serialport network widgets
CONFIG += c++11

LIBS += -lmodbus -lmysqlclient -lusb-1.0

#QT += virtualkeyboard

# The following define makes your compiler emit warnings if you use
# any Qt feature that has been marked deprecated (the exact warnings
# depend on your compiler). Refer to the documentation for the
# deprecated API to know how to port your code away from it.DEFINES += QT_DEPRECATED_WARNINGS

# You can also make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

# 제조 생산용 빌드시 사용
#DEFINES += FEATURE_FACTORY

#DEFINE VERSION
#SW_VER = "06.13" # 교대운전
SW_VER = "05.77" # 신규보드
#SW_VER = "05.42" # 구형보드
PROTOCOL_VER = "V3.00"

GIT_TAG = $$system(git rev-parse HEAD)

DEFINES += GIT_TAG=\\\"$$GIT_TAG\\\"    \
            RELEASE_DATE=\\\"$$system( date "+%Y%m%d%H%M%S" )\\\"  \
            SW_VER=\\\"$$SW_VER\\\" \
            MODEL_NAME=\\\"$$MODEL_NAME\\\" \
            PROTOCOL_VER=\\\"$$PROTOCOL_VER\\\" \

###################################################################
# [note] should set target_model to one of model code variables
###################################################################
TARGET = IOT_V$$SW_VER

SOURCES -= $$PWD/src/thread/RS485MasterThread.cpp   \
           $$PWD/src/thread/SerialThread.cpp

HEADERS -= $$PWD/src/thread/RS485MasterThread.h \
           $$PWD/src/thread/SerialThread.h


INCLUDEPATH += \
            $$PWD/src/ \
            $$PWD/src/model/   \
            $$PWD/src/model/settings/   \
            $$PWD/src/model/monitor/   \
            $$PWD/src/model/hidden/   \
            $$PWD/src/model/factory/   \
            $$PWD/src/packet/   \
            $$PWD/src/packet/io_board/   \
            $$PWD/src/packet/motor/   \
            $$PWD/src/thread/   \
            $$PWD/src/thread/base/   \
            $$PWD/src/util/     \
            $$PWD/src/util/filter/     \
            $$PWD/src/network/     \
            $$PWD/src/db


SOURCES += \
        $$PWD/src/*.cpp \
        $$PWD/src/model/*.cpp \
        $$PWD/src/model/settings/*.cpp   \
        $$PWD/src/model/monitor/*.cpp   \
        $$PWD/src/model/hidden/*.cpp   \
        $$PWD/src/model/factory/*.cpp   \
        $$PWD/src/packet/*.cpp \
        $$PWD/src/packet/io_board/*.cpp \
        $$PWD/src/packet/motor/*.cpp \
        $$PWD/src/thread/*.cpp \
        $$PWD/src/thread/base/*.cpp \
        $$PWD/src/util/*.cpp \
        $$PWD/src/util/filter/*.cpp     \
        $$PWD/src/network/*.cpp    \
        $$PWD/src/db/*.cpp

RESOURCES += qml.qrc

# Additional import path used to resolve QML modules in Qt Creator's code model
QML_IMPORT_PATH =
#QML_IMPORT_PATH = /home/ihchoi/Qt5.9.9/5.9.9/gcc_64/qml

# Additional import path used to resolve QML modules just for Qt Quick Designer
QML_DESIGNER_IMPORT_PATH =
#QML_DESIGNER_IMPORT_PATH = /home/ihchoi/Qt5.9.9/5.9.9/gcc_64/qml

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

HEADERS += \
    $$PWD/src/*.h \
    $$PWD/src/model/*.h \
    $$PWD/src/model/settings/*.h   \
    $$PWD/src/model/monitor/*.h   \
    $$PWD/src/model/hidden/*.h   \
    $$PWD/src/model/factory/*.h   \
    $$PWD/src/packet/motor/*.h \
    $$PWD/src/packet/*.h \
    $$PWD/src/packet/io_board/*.h \
    $$PWD/src/thread/*.h \
    $$PWD/src/thread/base/*.h \
    $$PWD/src/util/*.h \
    $$PWD/src/network/*.h    \
    $$PWD/src/util/filter/*.h     \
    $$PWD/src/db/*.h

DISTFILES +=

# MODEL CODE DEFINITION
win32 {
    message(build target: windows platform)
    DEFINES += FEATURE_DESKTOP
}
# 신규 보드
else {
    equals(QMAKE_CXX, "arm-linux-gnueabihf-g++") {
	DEFINES += FEATURE_BOARD_ONLY
        DEFINES += FEATURE_NEW_BOARD_INT_3
    }
    else{
        DEFINES += FEATURE_DESKTOP
    }
}

#for Slave board CT register burn out.
DEFINES += FEATURE_SLAVE_CT_PORT_ERR_MONITOR

# for Keco green link auth
#DEFINES += FEATURE_KECO_AUTHENTICATION_MODE

# 구형 보드
#else {
#    equals(QMAKE_CXX, "/opt/toolchain/am335x/dongwoo_iotgateway/bin/arm-buildroot-linux-gnueabihf-g++") {
##        message(build target: arm integrated board)
#        DEFINES += FEATURE_BOARD_ONLY
#    }
#    else {
##        message(build target: desktop linux)
#        DEFINES += FEATURE_DESKTOP
#    }
#}

QMAKE_CFLAGS -= -Os
QMAKE_CXXFLAGS -= -Os

#QMAKE_CFLAGS_RELEASE -= -O1
#QMAKE_CFLAGS_RELEASE -= -O2
#QMAKE_CFLAGS_RELEASE -= -O3

#QMAKE_CXXFLAGS_RELEASE -= -O1
#QMAKE_CXXFLAGS_RELEASE -= -O2
#QMAKE_CXXFLAGS_RELEASE -= -O3

