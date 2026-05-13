/****************************************************************************
** Meta object code from reading C++ file 'MainWindow.h'
**
** Created by: The Qt Meta Object Compiler version 69 (Qt 6.11.0)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../include/ui/MainWindow.h"
#include <QtGui/qtextcursor.h>
#include <QtCore/qmetatype.h>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'MainWindow.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 69
#error "This file was generated using the moc from 6.11.0. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

#ifndef Q_CONSTINIT
#define Q_CONSTINIT
#endif

QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
QT_WARNING_DISABLE_GCC("-Wuseless-cast")
namespace {
struct qt_meta_tag_ZN10MainWindowE_t {};
} // unnamed namespace

template <> constexpr inline auto MainWindow::qt_create_metaobjectdata<qt_meta_tag_ZN10MainWindowE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "MainWindow",
        "showDashboard",
        "",
        "showCreateAccount",
        "showDeposit",
        "showWithdraw",
        "showTransfer",
        "showMyAccounts",
        "showAllAccounts",
        "showSearch",
        "showEditAccount",
        "showHistory",
        "showManageUsers",
        "showApprovals",
        "showGetLoan",
        "showFinancials",
        "showExchangeRates",
        "showAdminSettings",
        "showMyProfile",
        "showReports",
        "showAirtime",
        "showAccountDetail",
        "accountId",
        "onCreateAccount",
        "onDeposit",
        "onWithdraw",
        "onTransfer",
        "onMyAccountsSearch",
        "onSearch",
        "onDeleteAccount",
        "onEditAccount",
        "onViewHistory",
        "onSortChanged",
        "index",
        "onAccountDoubleClicked",
        "row",
        "column",
        "onAddUser",
        "onDeleteUser",
        "refreshAccountTable",
        "refreshDashboard",
        "refreshUsersTable",
        "onDetailDeposit",
        "onDetailWithdraw",
        "onDetailTransfer",
        "onDetailEdit",
        "onDetailViewHistory",
        "onDetailDeleteAccount",
        "onDetailRefresh",
        "checkForNewMessages",
        "onDetailRequestLoan",
        "onDetailPayLoan",
        "onDetailIssueAtm",
        "onDetailLinkMobile",
        "onApproveRequest",
        "onRejectRequest",
        "onCustomerGetLoan",
        "onLoanInputsChanged",
        "onRunReconciliation",
        "refreshFinancials",
        "onAdminFreezeAccount",
        "onAdminUnfreezeAccount",
        "onAdminUpdateRates",
        "onBuyAirtime",
        "onChangePassword",
        "onChangeProfilePic",
        "onUpdateMyProfile",
        "onAdminSelectUser",
        "col",
        "onAdminUpdateUser",
        "onSendReport",
        "onResolveReport",
        "onRefreshReports",
        "onCurrencyChanged",
        "currency",
        "formatCurrency",
        "amount"
    };

    QtMocHelpers::UintData qt_methods {
        // Slot 'showDashboard'
        QtMocHelpers::SlotData<void()>(1, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'showCreateAccount'
        QtMocHelpers::SlotData<void()>(3, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'showDeposit'
        QtMocHelpers::SlotData<void()>(4, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'showWithdraw'
        QtMocHelpers::SlotData<void()>(5, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'showTransfer'
        QtMocHelpers::SlotData<void()>(6, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'showMyAccounts'
        QtMocHelpers::SlotData<void()>(7, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'showAllAccounts'
        QtMocHelpers::SlotData<void()>(8, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'showSearch'
        QtMocHelpers::SlotData<void()>(9, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'showEditAccount'
        QtMocHelpers::SlotData<void()>(10, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'showHistory'
        QtMocHelpers::SlotData<void()>(11, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'showManageUsers'
        QtMocHelpers::SlotData<void()>(12, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'showApprovals'
        QtMocHelpers::SlotData<void()>(13, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'showGetLoan'
        QtMocHelpers::SlotData<void()>(14, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'showFinancials'
        QtMocHelpers::SlotData<void()>(15, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'showExchangeRates'
        QtMocHelpers::SlotData<void()>(16, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'showAdminSettings'
        QtMocHelpers::SlotData<void()>(17, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'showMyProfile'
        QtMocHelpers::SlotData<void()>(18, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'showReports'
        QtMocHelpers::SlotData<void()>(19, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'showAirtime'
        QtMocHelpers::SlotData<void()>(20, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'showAccountDetail'
        QtMocHelpers::SlotData<void(int)>(21, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::Int, 22 },
        }}),
        // Slot 'onCreateAccount'
        QtMocHelpers::SlotData<void()>(23, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'onDeposit'
        QtMocHelpers::SlotData<void()>(24, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'onWithdraw'
        QtMocHelpers::SlotData<void()>(25, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'onTransfer'
        QtMocHelpers::SlotData<void()>(26, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'onMyAccountsSearch'
        QtMocHelpers::SlotData<void()>(27, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'onSearch'
        QtMocHelpers::SlotData<void()>(28, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'onDeleteAccount'
        QtMocHelpers::SlotData<void()>(29, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'onEditAccount'
        QtMocHelpers::SlotData<void()>(30, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'onViewHistory'
        QtMocHelpers::SlotData<void()>(31, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'onSortChanged'
        QtMocHelpers::SlotData<void(int)>(32, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::Int, 33 },
        }}),
        // Slot 'onAccountDoubleClicked'
        QtMocHelpers::SlotData<void(int, int)>(34, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::Int, 35 }, { QMetaType::Int, 36 },
        }}),
        // Slot 'onAddUser'
        QtMocHelpers::SlotData<void()>(37, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'onDeleteUser'
        QtMocHelpers::SlotData<void()>(38, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'refreshAccountTable'
        QtMocHelpers::SlotData<void()>(39, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'refreshDashboard'
        QtMocHelpers::SlotData<void()>(40, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'refreshUsersTable'
        QtMocHelpers::SlotData<void()>(41, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'onDetailDeposit'
        QtMocHelpers::SlotData<void()>(42, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'onDetailWithdraw'
        QtMocHelpers::SlotData<void()>(43, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'onDetailTransfer'
        QtMocHelpers::SlotData<void()>(44, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'onDetailEdit'
        QtMocHelpers::SlotData<void()>(45, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'onDetailViewHistory'
        QtMocHelpers::SlotData<void()>(46, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'onDetailDeleteAccount'
        QtMocHelpers::SlotData<void()>(47, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'onDetailRefresh'
        QtMocHelpers::SlotData<void()>(48, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'checkForNewMessages'
        QtMocHelpers::SlotData<void()>(49, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'onDetailRequestLoan'
        QtMocHelpers::SlotData<void()>(50, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'onDetailPayLoan'
        QtMocHelpers::SlotData<void()>(51, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'onDetailIssueAtm'
        QtMocHelpers::SlotData<void()>(52, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'onDetailLinkMobile'
        QtMocHelpers::SlotData<void()>(53, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'onApproveRequest'
        QtMocHelpers::SlotData<void()>(54, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'onRejectRequest'
        QtMocHelpers::SlotData<void()>(55, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'onCustomerGetLoan'
        QtMocHelpers::SlotData<void()>(56, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'onLoanInputsChanged'
        QtMocHelpers::SlotData<void()>(57, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'onRunReconciliation'
        QtMocHelpers::SlotData<void()>(58, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'refreshFinancials'
        QtMocHelpers::SlotData<void()>(59, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'onAdminFreezeAccount'
        QtMocHelpers::SlotData<void()>(60, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'onAdminUnfreezeAccount'
        QtMocHelpers::SlotData<void()>(61, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'onAdminUpdateRates'
        QtMocHelpers::SlotData<void()>(62, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'onBuyAirtime'
        QtMocHelpers::SlotData<void()>(63, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'onChangePassword'
        QtMocHelpers::SlotData<void()>(64, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'onChangeProfilePic'
        QtMocHelpers::SlotData<void()>(65, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'onUpdateMyProfile'
        QtMocHelpers::SlotData<void()>(66, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'onAdminSelectUser'
        QtMocHelpers::SlotData<void(int, int)>(67, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::Int, 35 }, { QMetaType::Int, 68 },
        }}),
        // Slot 'onAdminUpdateUser'
        QtMocHelpers::SlotData<void()>(69, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'onSendReport'
        QtMocHelpers::SlotData<void()>(70, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'onResolveReport'
        QtMocHelpers::SlotData<void()>(71, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'onRefreshReports'
        QtMocHelpers::SlotData<void()>(72, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'onCurrencyChanged'
        QtMocHelpers::SlotData<void(const QString &)>(73, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::QString, 74 },
        }}),
        // Slot 'formatCurrency'
        QtMocHelpers::SlotData<QString(double)>(75, 2, QMC::AccessPrivate, QMetaType::QString, {{
            { QMetaType::Double, 76 },
        }}),
    };
    QtMocHelpers::UintData qt_properties {
    };
    QtMocHelpers::UintData qt_enums {
    };
    return QtMocHelpers::metaObjectData<MainWindow, qt_meta_tag_ZN10MainWindowE_t>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums);
}
Q_CONSTINIT const QMetaObject MainWindow::staticMetaObject = { {
    QMetaObject::SuperData::link<QMainWindow::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN10MainWindowE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN10MainWindowE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN10MainWindowE_t>.metaTypes,
    nullptr
} };

void MainWindow::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<MainWindow *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: _t->showDashboard(); break;
        case 1: _t->showCreateAccount(); break;
        case 2: _t->showDeposit(); break;
        case 3: _t->showWithdraw(); break;
        case 4: _t->showTransfer(); break;
        case 5: _t->showMyAccounts(); break;
        case 6: _t->showAllAccounts(); break;
        case 7: _t->showSearch(); break;
        case 8: _t->showEditAccount(); break;
        case 9: _t->showHistory(); break;
        case 10: _t->showManageUsers(); break;
        case 11: _t->showApprovals(); break;
        case 12: _t->showGetLoan(); break;
        case 13: _t->showFinancials(); break;
        case 14: _t->showExchangeRates(); break;
        case 15: _t->showAdminSettings(); break;
        case 16: _t->showMyProfile(); break;
        case 17: _t->showReports(); break;
        case 18: _t->showAirtime(); break;
        case 19: _t->showAccountDetail((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 20: _t->onCreateAccount(); break;
        case 21: _t->onDeposit(); break;
        case 22: _t->onWithdraw(); break;
        case 23: _t->onTransfer(); break;
        case 24: _t->onMyAccountsSearch(); break;
        case 25: _t->onSearch(); break;
        case 26: _t->onDeleteAccount(); break;
        case 27: _t->onEditAccount(); break;
        case 28: _t->onViewHistory(); break;
        case 29: _t->onSortChanged((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 30: _t->onAccountDoubleClicked((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[2]))); break;
        case 31: _t->onAddUser(); break;
        case 32: _t->onDeleteUser(); break;
        case 33: _t->refreshAccountTable(); break;
        case 34: _t->refreshDashboard(); break;
        case 35: _t->refreshUsersTable(); break;
        case 36: _t->onDetailDeposit(); break;
        case 37: _t->onDetailWithdraw(); break;
        case 38: _t->onDetailTransfer(); break;
        case 39: _t->onDetailEdit(); break;
        case 40: _t->onDetailViewHistory(); break;
        case 41: _t->onDetailDeleteAccount(); break;
        case 42: _t->onDetailRefresh(); break;
        case 43: _t->checkForNewMessages(); break;
        case 44: _t->onDetailRequestLoan(); break;
        case 45: _t->onDetailPayLoan(); break;
        case 46: _t->onDetailIssueAtm(); break;
        case 47: _t->onDetailLinkMobile(); break;
        case 48: _t->onApproveRequest(); break;
        case 49: _t->onRejectRequest(); break;
        case 50: _t->onCustomerGetLoan(); break;
        case 51: _t->onLoanInputsChanged(); break;
        case 52: _t->onRunReconciliation(); break;
        case 53: _t->refreshFinancials(); break;
        case 54: _t->onAdminFreezeAccount(); break;
        case 55: _t->onAdminUnfreezeAccount(); break;
        case 56: _t->onAdminUpdateRates(); break;
        case 57: _t->onBuyAirtime(); break;
        case 58: _t->onChangePassword(); break;
        case 59: _t->onChangeProfilePic(); break;
        case 60: _t->onUpdateMyProfile(); break;
        case 61: _t->onAdminSelectUser((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[2]))); break;
        case 62: _t->onAdminUpdateUser(); break;
        case 63: _t->onSendReport(); break;
        case 64: _t->onResolveReport(); break;
        case 65: _t->onRefreshReports(); break;
        case 66: _t->onCurrencyChanged((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1]))); break;
        case 67: { QString _r = _t->formatCurrency((*reinterpret_cast<std::add_pointer_t<double>>(_a[1])));
            if (_a[0]) *reinterpret_cast<QString*>(_a[0]) = std::move(_r); }  break;
        default: ;
        }
    }
}

const QMetaObject *MainWindow::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *MainWindow::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN10MainWindowE_t>.strings))
        return static_cast<void*>(this);
    return QMainWindow::qt_metacast(_clname);
}

int MainWindow::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QMainWindow::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 68)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 68;
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 68)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 68;
    }
    return _id;
}
QT_WARNING_POP
