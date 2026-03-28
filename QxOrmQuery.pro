# =====================================================
# QxOrmQuery 项目配置文件
# 基于 QxOrm 1.4.8 的 Qt 数据库查询项目
# =====================================================

QT += core sql
QT -= gui

# 项目配置
CONFIG += c++17 console
CONFIG -= app_bundle

# 目标名称
TARGET = QxOrmQuery
TEMPLATE = app

# QxOrm 路径配置
QXORM_PATH = D:/QxOrm-1.4.8/QxOrm-1.4.8

# 包含路径
INCLUDEPATH += $$QXORM_PATH/include \
               $$PWD/src

# 库路径
LIBS += -L$$QXORM_PATH/lib

# 链接 QxOrm 库 (Debug版本)
CONFIG(debug, debug|release) {
    LIBS += -lQxOrmd
} else {
    LIBS += -lQxOrm
}

# 预处理器定义
DEFINES += _QX_NO_PRECOMPILED_HEADER

# 源文件
SOURCES += \
    src/main.cpp \
    src/database/DatabaseManager.cpp \
    src/models/User.cpp \
    src/models/Product.cpp \
    src/models/Order.cpp \
    src/dao/UserDao.cpp \
    src/dao/ProductDao.cpp \
    src/dao/OrderDao.cpp

# 头文件
HEADERS += \
    src/database/DatabaseManager.h \
    src/models/User.h \
    src/models/Product.h \
    src/models/Order.h \
    src/dao/UserDao.h \
    src/dao/ProductDao.h \
    src/dao/OrderDao.h

# 输出目录
DESTDIR = $$PWD/output
OBJECTS_DIR = $$PWD/output/obj
MOC_DIR = $$PWD/output/moc
RCC_DIR = $$PWD/output/rcc
