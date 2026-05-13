#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QStackedWidget>
#include <QPushButton>
#include <QLineEdit>
#include <QLabel>
#include <QTableWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QWidget>
#include <QMessageBox>
#include <QTextEdit>
#include <QFrame>
#include <QFont>
#include <QTimer>
#include <QComboBox>
#include <QDialog>

#include "Bank.h"
#include "DatabaseManager.h"
#include "User.h"

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(Bank* bank, const User& user, QWidget* parent = nullptr);
    ~MainWindow();

private slots:
    void showDashboard();
    void showCreateAccount();
    void showDeposit();
    void showWithdraw();
    void showTransfer();
    void showMyAccounts();
    void showAllAccounts();
    void showSearch();
    void showEditAccount();
    void showHistory();
    void showManageUsers();
    void showApprovals();
    void showGetLoan();
    void showFinancials();
    void showExchangeRates();
    void showAdminSettings();
    void showMyProfile();
    void showReports();
    void showAirtime();
    void showWorkerPayment();
    void showAccountDetail(int accountId);

    void onCreateAccount();
    void onDeposit();
    void onWithdraw();
    void onTransfer();
    void onMyAccountsSearch();
    void onSearch();
    void onDeleteAccount();
    void onEditAccount();
    void onViewHistory();
    void onEditTransaction();
    void onDashboardTransactionEdit(int row, int col);
    void onSortChanged(int index);
    void onAccountDoubleClicked(int row, int column);
    void onAddUser();
    void onDeleteUser();
    void refreshAccountTable();
    void refreshDashboard();
    void refreshUsersTable();

    void onDetailDeposit();
    void onDetailWithdraw();
    void onDetailTransfer();
    void onDetailEdit();
    void onDetailViewHistory();
    void onDetailDeleteAccount();
    void onDetailRefresh();
    void checkForNewMessages();

    void onDetailRequestLoan();
    void onDetailPayLoan();
    void onDetailIssueAtm();
    void onDetailLinkMobile();

    void onApproveRequest();
    void onRejectRequest();

    void onCustomerGetLoan();
    void onLoanInputsChanged();

    void onRunReconciliation();
    void refreshFinancials();

    void onAdminFreezeAccount();
    void onAdminUnfreezeAccount();
    void onAdminUpdateRates();

    void onBuyAirtime();

    void onChangePassword();
    void onChangeProfilePic();
    void onUpdateMyProfile();

    void onAdminSelectUser(int row, int col);
    void onAdminUpdateUser();

    void onSendReport();
    void onResolveReport();
    void onRefreshReports();
    void onProcessWorkerPayment();
    void onCurrencyChanged(const QString& currency);
    QString formatCurrency(double amount);

private:
    void setupUI();
    void setupSidebar();
    void setupPages();
    void applyStyles();

    QWidget* createDashboardPage();
    QWidget* createCreateAccountPage();
    QWidget* createDepositPage();
    QWidget* createWithdrawPage();
    QWidget* createTransferPage();
    QWidget* createMyAccountsPage();
    QWidget* createAllAccountsPage();
    QWidget* createSearchPage();
    QWidget* createEditAccountPage();
    QWidget* createHistoryPage();
    QWidget* createManageUsersPage();
    QWidget* createApprovalsPage();
    QWidget* createGetLoanPage();
    QWidget* createFinancialsPage();
    QWidget* createExchangeRatesPage();
    QWidget* createAdminSettingsPage();
    QWidget* createMyProfilePage();
    QWidget* createReportsPage();
    QWidget* createAirtimePage();
    QWidget* createWorkerPaymentPage();
    QWidget* createAccountDetailPage();

    QString formatId(int id) const { return QString("%1").arg(id, 7, 10, QChar('0')); }

    void showStatusMessage(const QString& message, bool isError = false);
    void showTransactionMessage(const QString& type, double amount, int accountId, double newBalance);
    void setActiveButton(QPushButton* button);
    void applyRolePermissions();
    void showEditTransactionDialog(int transId);
    QFrame* createStatCard(const QString& title, const QString& value, const QString& color);

    Bank* m_bank;
    User  m_currentUser;

    QStackedWidget* m_stackedWidget;
    QWidget*        m_sidebar;

    QPushButton* m_btnDashboard;
    QPushButton* m_btnCreate;
    QPushButton* m_btnDeposit;
    QPushButton* m_btnWithdraw;
    QPushButton* m_btnTransfer;
    QPushButton* m_btnMyAccounts;
    QPushButton* m_btnAllAccounts;
    QPushButton* m_btnSearch;
    QPushButton* m_btnEdit;
    QPushButton* m_btnHistory;
    QPushButton* m_btnManageUsers;
    QPushButton* m_btnApprovals;
    QPushButton* m_btnGetLoan;
    QPushButton* m_btnFinancials;
    QPushButton* m_btnExchangeRates;
    QPushButton* m_btnAdminSettings;
    QPushButton* m_btnMyProfile;
    QPushButton* m_btnReports;
    QPushButton* m_btnAirtime;
    QPushButton* m_btnWorkerPayment;
    QTableWidget* m_workerTable;
    QLineEdit*    m_workerSalaryInput;
    QPushButton* m_activeButton;

    QLabel* m_lblTotalAccounts;
    QLabel* m_lblTotalBalance;
    QLabel* m_lblPendingTrans;

    QComboBox* m_currencyCombo;
    QString m_currencySymbol;
    double m_exchangeRate;

    QTableWidget* m_recentTransTable;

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

    QTableWidget* m_accountsTable;
    QComboBox*    m_sortCombo;
    QLineEdit*    m_allAccountsSearchInput;

    QLineEdit*    m_searchInput;
    QTableWidget* m_searchResultsTable;

    QLineEdit* m_editIdInput;
    QLineEdit* m_editNameInput;

    QTableWidget* m_historyTable;
    QPushButton*  m_btnEditTransaction;
    QTableWidget* m_usersTable;
    QPushButton*  m_btnUpdateUser;

    QTableWidget* m_reportsTable;
    QLineEdit*    m_reportSubjectInput;
    QTextEdit*    m_reportMessageInput;

    QLineEdit* m_newFirstNameInput;
    QLineEdit* m_newLastNameInput;
    QLineEdit* m_newAgeInput;
    QComboBox* m_newSexCombo;
    QLineEdit* m_newNationalIdInput;
    QLineEdit* m_newUsernameInput;
    QLineEdit* m_newPasswordInput;
    QComboBox* m_newEducationCombo;
    QLineEdit* m_newDegreeInput;
    QComboBox* m_newUserRoleCombo;
    QLineEdit* m_newProfilePicPath;

    QComboBox* m_airtimeProviderCombo;
    QLineEdit* m_airtimePhoneInput;
    QLineEdit* m_airtimeAmountInput;
    QComboBox* m_airtimeAccountCombo;
    QLineEdit* m_airtimePinInput;

    QTableWidget* m_approvalsTable;

    QComboBox* m_loanAccountCombo;
    QLineEdit* m_loanAmountInput;
    QLineEdit* m_loanMonthsInput;
    QLabel*    m_loanEmiLabel;
    QLabel*    m_loanTotalLabel;
    QLineEdit* m_loanPinInput;

    QLabel* m_finTotalAssets;
    QLabel* m_finTotalLiabilities;
    QLabel* m_finNetEquity;
    QLabel* m_finTotalDeposits;
    QLabel* m_finTotalWithdrawals;
    QLabel* m_finTotalTransfers;
    QLabel* m_finTaxEstimate;
    QLabel* m_finReconciliationResult;
    QLabel* m_finTotalAccounts;

    QLineEdit* m_adminFreezeIdInput;
    QLineEdit* m_adminInterestRate;
    QComboBox* m_adminCurrencyCombo;
    QLineEdit* m_adminExchangeRateInput;

    QLabel* m_statusLabel;
    QTimer* m_messageTimer;
    int     m_lastKnownTransId;

    int           m_detailAccountId;
    QLabel*       m_detailTitleLabel;
    QLabel*       m_detailIdVal;
    QLabel*       m_detailNameVal;
    QLabel*       m_detailBalanceVal;
    QLabel*       m_detailNidVal;
    QTableWidget* m_detailHistoryTable;
    QPushButton*  m_detailBtnDeposit;
    QPushButton*  m_detailBtnWithdraw;
    QPushButton*  m_detailBtnTransfer;
    QPushButton*  m_detailBtnEdit;
    QPushButton*  m_detailBtnHistory;
    QPushButton*  m_detailBtnDelete;
    QLabel*       m_detailLoanBalanceVal;
    QLabel*       m_detailPhoneVal;
    QLabel*       m_detailAtmCardVal;
    QLineEdit*    m_detailLoanAmountInput;
    QLineEdit*    m_detailLoanMonthsInput;
    QLineEdit*    m_detailLoanPayInput;
    QLineEdit*    m_detailPhoneInput;

    QPushButton* m_profilePicBtn;
    QLineEdit*   m_profileFirstNameInput;
    QLineEdit*   m_profileLastNameInput;
    QLabel*      m_profileRoleLabel;
    QLabel*      m_profileUsernameLabel;
    QLineEdit*   m_profileAgeInput;
    QComboBox*   m_profileSexCombo;
    QLineEdit*   m_profileNationalIdInput;
    QComboBox*   m_profileEducationCombo;
    QLineEdit*   m_profileDegreeInput;
};

#endif
