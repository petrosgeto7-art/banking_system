#ifndef CUSTOMER_DASHBOARD_H
#define CUSTOMER_DASHBOARD_H

#include "BaseDashboard.h"
#include <QLineEdit>
#include <QComboBox>
#include <QPushButton>

class CustomerDashboard : public BaseDashboard {
    Q_OBJECT
public:
    CustomerDashboard(Bank* bank, const User& user, QWidget* parent = nullptr);

    QWidget* createPage(const QString& name);

private slots:
    void onCreateAccount();
    void onDeposit();
    void onWithdraw();
    void onTransfer();
    void onMyAccountsSearch();
    void onCustomerGetLoan();
    void onLoanInputsChanged();
    void onBuyAirtime();

private:
    QWidget* createCreateAccountPage();
    QWidget* createDepositPage();
    QWidget* createWithdrawPage();
    QWidget* createTransferPage();
    QWidget* createMyAccountsPage();
    QWidget* createGetLoanPage();
    QWidget* createAirtimePage();

    // UI Members moved from MainWindow
    QLineEdit* m_createFirstNameInput;
    QLineEdit* m_createLastNameInput;
    QLineEdit* m_createAgeInput;
    QComboBox* m_createSexCombo;
    QLineEdit* m_createBalanceInput;
    QLineEdit* m_createNationalIdInput;
    QLineEdit* m_createPasswordInput;
    QLineEdit* m_createProfilePicPath;
    QLineEdit* m_createPinInput;

    QLineEdit* m_depositIdInput;
    QLineEdit* m_depositAmountInput;

    QLineEdit* m_withdrawIdInput;
    QLineEdit* m_withdrawAmountInput;
    QLineEdit* m_withdrawPinInput;

    QLineEdit* m_transferFromInput;
    QLineEdit* m_transferToInput;
    QLineEdit* m_transferAmountInput;
    QLineEdit* m_transferPinInput;

    QLineEdit* m_myAccountsNationalIdInput;
    QTableWidget* m_myAccountsTable;

    QComboBox* m_airtimeProviderCombo;
    QLineEdit* m_airtimePhoneInput;
    QLineEdit* m_airtimeAmountInput;
    QComboBox* m_airtimeAccountCombo;
    QLineEdit* m_airtimePinInput;

    QComboBox* m_loanAccountCombo;
    QLineEdit* m_loanAmountInput;
    QLineEdit* m_loanMonthsInput;
    QLabel*    m_loanEmiLabel;
    QLabel*    m_loanTotalLabel;
    QLineEdit* m_loanPinInput;
};

#endif
