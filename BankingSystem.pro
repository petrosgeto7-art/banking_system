QT       += core gui widgets sql multimedia multimediawidgets

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

TARGET   = BankingSystem
TEMPLATE = app
CONFIG   += c++17

INCLUDEPATH += include include/core include/database include/ui

HEADERS += \
    include/core/Account.h \
    include/core/Transaction.h \
    include/core/LinkedList.h \
    include/core/TransactionQueue.h \
    include/core/Bank.h \
    include/database/DatabaseManager.h \
    include/ui/MainWindow.h \
    include/core/User.h \
    include/ui/LoginDialog.h

SOURCES += \
    src/main.cpp \
    src/core/Account.cpp \
    src/core/Transaction.cpp \
    src/core/LinkedList.cpp \
    src/core/TransactionQueue.cpp \
    src/core/Bank.cpp \
    src/database/DatabaseManager.cpp \
    src/ui/MainWindow.cpp \
    src/ui/LoginDialog.cpp \
    src/ui/customer/CustomerPages.cpp \
    src/ui/accountant/AccountantPages.cpp \
    src/ui/admin/AdminPages.cpp \
    src/ui/manager/ManagerPages.cpp

DESTDIR     = bin
OBJECTS_DIR = build/obj
MOC_DIR     = build/moc
