#include "MainWindow.h"
#include <QGridLayout>
#include <QHeaderView>
#include <QScrollArea>
#include <QSpacerItem>
#include <QDoubleValidator>
#include <QIntValidator>
#include <QGraphicsDropShadowEffect>
#include <QDialog>
#include <QComboBox>
#include <QProcess>
#include <QApplication>
#include <QFileDialog>
#include <QCamera>
#include <QMediaCaptureSession>
#include <QImageCapture>
#include <QVideoWidget>
#include <QtMath>

static const char* APP_STYLE = R"(
QMainWindow { background: #0f172a; }
#sidebar { background: qlineargradient(x1:0,y1:0,x2:0,y2:1, stop:0 #1e293b, stop:1 #0f172a); min-width:220px; max-width:220px; border-right: 1px solid #334155; }
#sidebar QPushButton { background:transparent; color:#94a3b8; border:none; text-align:left; padding:12px 20px; font-size:14px; border-radius:8px; margin:2px 10px; }
#sidebar QPushButton:hover { background:rgba(255,255,255,0.08); color:#f8fafc; }
#sidebar QPushButton[active="true"] { background:rgba(56,189,248,0.2); color:#38bdf8; font-weight:bold; border-left:3px solid #38bdf8; }
#bankTitle { color:#f8fafc; font-size:20px; font-weight:bold; padding:20px; }
#pageTitle { font-size:22px; font-weight:bold; color:#f8fafc; margin-bottom:10px; }
QLineEdit { padding:10px 14px; border:2px solid #334155; border-radius:8px; font-size:14px; background:#1e293b; color:#f8fafc; }
QLineEdit:focus { border-color:#38bdf8; }
QLineEdit::placeholder { color:#64748b; }
QPushButton#actionBtn { background:#0284c7; color:#f8fafc; padding:12px 28px; border:none; border-radius:8px; font-size:14px; font-weight:bold; }
QPushButton#actionBtn:hover { background:#0369a1; }
QPushButton#dangerBtn { background:#e11d48; color:#f8fafc; padding:10px 20px; border:none; border-radius:8px; font-size:13px; font-weight:bold; }
QPushButton#dangerBtn:hover { background:#be123c; }
QTableWidget { background:#1e293b; border:1px solid #334155; border-radius:8px; gridline-color:#334155; font-size:13px; color:#f8fafc; }
QTableWidget::item { padding:8px; color:#f8fafc; }
QTableWidget::item:selected { background:#0ea5e9; color:#f8fafc; }
QHeaderView::section { background:#0f172a; padding:10px; border:none; border-bottom:2px solid #334155; font-weight:bold; color:#cbd5e1; }
#statCard { border-radius:12px; padding:20px; min-height:80px; }
#statusOk { color:#34d399; font-size:13px; padding:8px; background:rgba(52,211,153,0.1); border-radius:6px; }
#statusErr { color:#f87171; font-size:13px; padding:8px; font-weight:bold; background:rgba(248,113,113,0.1); border-radius:6px; }
QLabel { font-size:14px; color:#f8fafc; }
QLabel#formLabel { color:#e2e8f0; font-weight:bold; font-size:14px; }
QComboBox { padding:8px 12px; border:2px solid #334155; border-radius:8px; font-size:13px; background:#1e293b; color:#f8fafc; }
QComboBox:focus { border-color:#38bdf8; }
)";

MainWindow::MainWindow(Bank* bank, const User& user, QWidget* parent)
    : QMainWindow(parent), m_bank(bank), m_currentUser(user), m_activeButton(nullptr), m_btnEditTransaction(nullptr), m_currencySymbol("ETB"), m_exchangeRate(1.0)
{
    setWindowTitle("Simple Banking System");
    resize(1100, 700);
    setMinimumSize(900, 600);
    m_lastKnownTransId = 0;
    m_messageTimer = new QTimer(this);
    connect(m_messageTimer, &QTimer::timeout, this, &MainWindow::checkForNewMessages);
    m_messageTimer->start(3000);

    setupUI();
    applyStyles();
    applyRolePermissions();
    showDashboard();
}
MainWindow::~MainWindow() {}
void MainWindow::applyStyles() { setStyleSheet(APP_STYLE); }

void MainWindow::setupUI() {
    QWidget* central = new QWidget(this);
    QHBoxLayout* mainLayout = new QHBoxLayout(central);
    mainLayout->setContentsMargins(0,0,0,0);
    mainLayout->setSpacing(0);
    setupSidebar();
    mainLayout->addWidget(m_sidebar);
    QVBoxLayout* rightLayout = new QVBoxLayout();
    rightLayout->setContentsMargins(24,20,24,10);
    m_stackedWidget = new QStackedWidget();
    m_statusLabel = new QLabel("");
    setupPages();
    rightLayout->addWidget(m_stackedWidget);
    rightLayout->addWidget(m_statusLabel);
    mainLayout->addLayout(rightLayout, 1);
    setCentralWidget(central);
}

void MainWindow::setupSidebar() {
    m_sidebar = new QWidget();
    m_sidebar->setObjectName("sidebar");
    QVBoxLayout* lay = new QVBoxLayout(m_sidebar);
    lay->setContentsMargins(0,0,0,0);
    lay->setSpacing(0);
    QLabel* title = new QLabel("  Banking System");
    title->setObjectName("bankTitle");
    lay->addWidget(title);
    lay->addSpacing(10);
    QScrollArea* scrollArea = new QScrollArea();
    scrollArea->setWidgetResizable(true);
    scrollArea->setFrameShape(QFrame::NoFrame);
    scrollArea->setStyleSheet(
        "QScrollArea { background: transparent; border: none; }"
        "QScrollBar:vertical { background:#1e293b; width:4px; border-radius:2px; }"
        "QScrollBar::handle:vertical { background:#475569; border-radius:2px; }"
        "QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical { height:0; }"
    );

    QWidget* btnWidget = new QWidget();
    btnWidget->setObjectName("sidebarBtnWidget");
    btnWidget->setStyleSheet("background: transparent;");
    QVBoxLayout* btnLay = new QVBoxLayout(btnWidget);
    btnLay->setContentsMargins(0,0,0,0);
    btnLay->setSpacing(0);

    auto makeBtn = [&](const QString& text) -> QPushButton* {
        QPushButton* btn = new QPushButton(text);
        btnLay->addWidget(btn);
        return btn;
    };

    m_btnDashboard   = makeBtn("Dashboard");
    m_btnCreate      = makeBtn("Create Account");
    m_btnDeposit     = makeBtn("Deposit");
    m_btnWithdraw    = makeBtn("Withdraw");
    m_btnTransfer    = makeBtn("Transfer");
    m_btnMyAccounts  = makeBtn("My Accounts");
    m_btnAllAccounts = makeBtn("All Accounts");
    m_btnSearch      = makeBtn("Search");
    m_btnEdit        = makeBtn("Edit Account");
    m_btnHistory     = makeBtn("History");
    m_btnManageUsers = makeBtn("Hire Employees");
    m_btnApprovals   = makeBtn("Approvals");
    m_btnGetLoan     = makeBtn("Get Loan");
    m_btnFinancials  = makeBtn("Financials");
    m_btnExchangeRates = makeBtn("Exchange Rates");
    m_btnAdminSettings = makeBtn("System Settings");
    m_btnMyProfile     = makeBtn("\xF0\x9F\x91\xA4  My Profile");
    m_btnReports       = makeBtn("\xF0\x9F\x93\xA4  Reports & Inbox");
    m_btnAirtime       = makeBtn("\xF0\x9F\x93\xB1  Buy Airtime");
    m_btnWorkerPayment = makeBtn("\xF0\x9F\x92\xB3  Worker Payment");

    connect(m_btnDashboard,   &QPushButton::clicked, this, &MainWindow::showDashboard);
    connect(m_btnCreate,      &QPushButton::clicked, this, &MainWindow::showCreateAccount);
    connect(m_btnDeposit,     &QPushButton::clicked, this, &MainWindow::showDeposit);
    connect(m_btnWithdraw,    &QPushButton::clicked, this, &MainWindow::showWithdraw);
    connect(m_btnTransfer,    &QPushButton::clicked, this, &MainWindow::showTransfer);
    connect(m_btnMyAccounts,  &QPushButton::clicked, this, &MainWindow::showMyAccounts);
    connect(m_btnAllAccounts, &QPushButton::clicked, this, &MainWindow::showAllAccounts);
    connect(m_btnSearch,      &QPushButton::clicked, this, &MainWindow::showSearch);
    connect(m_btnEdit,        &QPushButton::clicked, this, &MainWindow::showEditAccount);
    connect(m_btnHistory,     &QPushButton::clicked, this, &MainWindow::showHistory);
    connect(m_btnManageUsers, &QPushButton::clicked, this, &MainWindow::showManageUsers);
    connect(m_btnApprovals,   &QPushButton::clicked, this, &MainWindow::showApprovals);
    connect(m_btnGetLoan,     &QPushButton::clicked, this, &MainWindow::showGetLoan);
    connect(m_btnFinancials,  &QPushButton::clicked, this, &MainWindow::showFinancials);
    connect(m_btnExchangeRates, &QPushButton::clicked, this, &MainWindow::showExchangeRates);
    connect(m_btnAdminSettings, &QPushButton::clicked, this, &MainWindow::showAdminSettings);
    connect(m_btnMyProfile,     &QPushButton::clicked, this, &MainWindow::showMyProfile);
    connect(m_btnReports,       &QPushButton::clicked, this, &MainWindow::showReports);
    connect(m_btnAirtime,       &QPushButton::clicked, this, &MainWindow::showAirtime);
    connect(m_btnWorkerPayment, &QPushButton::clicked, this, &MainWindow::showWorkerPayment);

    btnLay->addStretch();
    scrollArea->setWidget(btnWidget);
    lay->addWidget(scrollArea);

    QPushButton* logoutBtn = new QPushButton("Logout");
    logoutBtn->setStyleSheet("background:rgba(239,68,68,0.15); color:#f87171; border:none;"
                             " text-align:left; padding:12px 20px; font-size:13px;"
                             " border-radius:8px; margin:10px;");
    connect(logoutBtn, &QPushButton::clicked, this, [this]() {
        qApp->exit(42);
    });
    lay->addWidget(logoutBtn);
}

QFrame* MainWindow::createStatCard(const QString& title, const QString& value, const QString& color) {
    QFrame* card = new QFrame();
    card->setObjectName("statCard");
    QString stop2 = (color == "#2563eb") ? "#1e40af" :
                    (color == "#10b981") ? "#059669" : "#7c3aed";
    card->setStyleSheet(QString("background: qlineargradient(x1:0,y1:0,x2:1,y2:1, stop:0 %1, stop:1 %2); border-radius:12px;")
        .arg(color, stop2));
    QVBoxLayout* l = new QVBoxLayout(card);
    QLabel* t = new QLabel(title); t->setStyleSheet("color:rgba(255,255,255,0.8); font-size:12px;");
    QLabel* v = new QLabel(value); v->setStyleSheet("color:white; font-size:24px; font-weight:bold;");
    l->addWidget(t); l->addWidget(v);
    return card;
}

QWidget* MainWindow::createDashboardPage() {
    QWidget* page = new QWidget();
    QVBoxLayout* lay = new QVBoxLayout(page);
    
    QHBoxLayout* headerLay = new QHBoxLayout();
    QLabel* t = new QLabel("Dashboard"); t->setObjectName("dashboardTitle");
    t->setStyleSheet("font-size:24px; font-weight:bold; color:#f8fafc; margin-bottom:15px;");
    headerLay->addWidget(t);
    headerLay->addStretch();
    m_currencyCombo = new QComboBox();
    m_currencyCombo->addItems({"ETB", "USD", "EUR", "GBP"});
    m_currencyCombo->setFixedWidth(100);
    connect(m_currencyCombo, &QComboBox::currentTextChanged, this, &MainWindow::onCurrencyChanged);
    QLabel* curLbl = new QLabel("Currency:"); curLbl->setStyleSheet("font-weight:bold; color:#cbd5e1;");
    headerLay->addWidget(curLbl);
    headerLay->addWidget(m_currencyCombo);
    lay->addLayout(headerLay);
    
    QHBoxLayout* cards = new QHBoxLayout();
    m_lblTotalAccounts = new QLabel("0");
    m_lblTotalBalance  = new QLabel(formatCurrency(0));
    m_lblPendingTrans  = new QLabel("0");
    QFrame* c1 = createStatCard("Total Accounts", "0", "#2563eb");
    QFrame* c2 = createStatCard("Total Balance",  formatCurrency(0), "#10b981");
    QFrame* c3 = createStatCard("Pending Queue",  "0", "#7c3aed");
    m_lblTotalAccounts = c1->findChildren<QLabel*>().last();
    m_lblTotalBalance  = c2->findChildren<QLabel*>().last();
    m_lblPendingTrans  = c3->findChildren<QLabel*>().last();
    cards->addWidget(c1); cards->addWidget(c2); cards->addWidget(c3);
    lay->addLayout(cards);
    lay->addSpacing(15);
    
    QLabel* rt = new QLabel("Recent Transactions"); rt->setStyleSheet("font-size:16px; font-weight:bold; color:#f8fafc;");
    lay->addWidget(rt);
    m_recentTransTable = new QTableWidget(0, 5);
    m_recentTransTable->setHorizontalHeaderLabels({"ID","Account","Type","Amount","Date/Time"});
    m_recentTransTable->horizontalHeader()->setStretchLastSection(true);
    m_recentTransTable->setEditTriggers(QTableWidget::NoEditTriggers);
    m_recentTransTable->setSelectionBehavior(QTableWidget::SelectRows);
    connect(m_recentTransTable, &QTableWidget::cellDoubleClicked, this, &MainWindow::onDashboardTransactionEdit);
    lay->addWidget(m_recentTransTable);
    return page;
}


















void MainWindow::setupPages() {
    auto scrollWrap = [](QWidget* page) -> QScrollArea* {
        QScrollArea* scroll = new QScrollArea();
        scroll->setWidget(page);
        scroll->setWidgetResizable(true);
        scroll->setFrameShape(QFrame::NoFrame);
        scroll->setStyleSheet(
            "QScrollArea { background: transparent; border: none; }"
            "QScrollBar:vertical { background:#1e293b; width:6px; border-radius:3px; }"
            "QScrollBar::handle:vertical { background:#334155; border-radius:3px; }"
            "QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical { height:0; }"
        );
        return scroll;
    };

    m_stackedWidget->addWidget(scrollWrap(createDashboardPage()));
    m_stackedWidget->addWidget(scrollWrap(createCreateAccountPage()));
    m_stackedWidget->addWidget(scrollWrap(createDepositPage()));
    m_stackedWidget->addWidget(scrollWrap(createWithdrawPage()));
    m_stackedWidget->addWidget(scrollWrap(createTransferPage()));
    m_stackedWidget->addWidget(scrollWrap(createMyAccountsPage()));
    m_stackedWidget->addWidget(scrollWrap(createAllAccountsPage()));
    m_stackedWidget->addWidget(scrollWrap(createSearchPage()));
    m_stackedWidget->addWidget(scrollWrap(createEditAccountPage()));
    m_stackedWidget->addWidget(scrollWrap(createHistoryPage()));
    m_stackedWidget->addWidget(scrollWrap(createManageUsersPage()));
    m_stackedWidget->addWidget(scrollWrap(createAccountDetailPage()));
    m_stackedWidget->addWidget(scrollWrap(createApprovalsPage()));
    m_stackedWidget->addWidget(scrollWrap(createGetLoanPage()));
    m_stackedWidget->addWidget(scrollWrap(createFinancialsPage()));
    m_stackedWidget->addWidget(scrollWrap(createExchangeRatesPage()));
    m_stackedWidget->addWidget(scrollWrap(createAdminSettingsPage()));
    m_stackedWidget->addWidget(scrollWrap(createMyProfilePage()));
    m_stackedWidget->addWidget(scrollWrap(createReportsPage()));
    m_stackedWidget->addWidget(scrollWrap(createAirtimePage()));
    m_stackedWidget->addWidget(scrollWrap(createWorkerPaymentPage()));
}



void MainWindow::setActiveButton(QPushButton* button) {

    if (m_activeButton) m_activeButton->setProperty("active", false);
    button->setProperty("active", true);
    m_activeButton = button;
    m_sidebar->style()->unpolish(m_sidebar);
    m_sidebar->style()->polish(m_sidebar);
    m_sidebar->update();
    for (auto* btn : m_sidebar->findChildren<QPushButton*>()) {
        btn->style()->unpolish(btn); btn->style()->polish(btn);
    }
}

void MainWindow::showDashboard()     { m_stackedWidget->setCurrentIndex(0); setActiveButton(m_btnDashboard); refreshDashboard(); }
void MainWindow::showCreateAccount() { m_stackedWidget->setCurrentIndex(1); setActiveButton(m_btnCreate); }
void MainWindow::showDeposit()       { m_stackedWidget->setCurrentIndex(2); setActiveButton(m_btnDeposit); }
void MainWindow::showWithdraw()      { m_stackedWidget->setCurrentIndex(3); setActiveButton(m_btnWithdraw); }
void MainWindow::showTransfer()      { m_stackedWidget->setCurrentIndex(4); setActiveButton(m_btnTransfer); }
void MainWindow::showMyAccounts()    { m_stackedWidget->setCurrentIndex(5); setActiveButton(m_btnMyAccounts); }
void MainWindow::showAllAccounts()   { m_stackedWidget->setCurrentIndex(6); setActiveButton(m_btnAllAccounts); refreshAccountTable(); }
void MainWindow::showSearch()        { m_stackedWidget->setCurrentIndex(7); setActiveButton(m_btnSearch); }
void MainWindow::showEditAccount()   { m_stackedWidget->setCurrentIndex(8); setActiveButton(m_btnEdit); }
void MainWindow::showHistory()       { m_stackedWidget->setCurrentIndex(9); setActiveButton(m_btnHistory); onViewHistory(); }
void MainWindow::showManageUsers() {
    m_stackedWidget->setCurrentIndex(10);
    setActiveButton(m_btnManageUsers);
    m_newUserRoleCombo->clear();
    if (m_currentUser.getRole() == UserRole::ADMIN) {
        m_newUserRoleCombo->addItems({"Manager"});
    } else {
        m_newUserRoleCombo->addItems({"Accountant"});
    }
    refreshUsersTable();
}
void MainWindow::showApprovals() { 
    m_stackedWidget->setCurrentIndex(12); setActiveButton(m_btnApprovals); 
    QVector<Bank::PendingRequest> reqs = m_bank->getPendingRequests();
    m_approvalsTable->setRowCount(reqs.size());
    for(int i=0; i<reqs.size(); ++i) {
        m_approvalsTable->setItem(i, 0, new QTableWidgetItem(QString::number(reqs[i].id)));
        m_approvalsTable->setItem(i, 1, new QTableWidgetItem(formatId(reqs[i].accountId)));
        m_approvalsTable->setItem(i, 2, new QTableWidgetItem(reqs[i].type));
        m_approvalsTable->setItem(i, 3, new QTableWidgetItem(formatCurrency(reqs[i].amount)));
        m_approvalsTable->setItem(i, 4, new QTableWidgetItem(reqs[i].timestamp.toString("yyyy-MM-dd hh:mm")));
    }
}
void MainWindow::showGetLoan() {
    m_stackedWidget->setCurrentIndex(13); setActiveButton(m_btnGetLoan);
    m_loanAccountCombo->clear();
    QVector<Account> accs;
    if(m_currentUser.getRole() == UserRole::CUSTOMER) {
        accs = m_bank->getAccountsByNationalId(m_currentUser.getUsername());
    } else {
        accs = m_bank->getAllAccounts();
    }
    for(int i=0; i<accs.size(); ++i) {
        m_loanAccountCombo->addItem(QString("%1 - %2").arg(formatId(accs[i].getAccountId())).arg(accs[i].getName()), accs[i].getAccountId());
    }
}























void MainWindow::refreshDashboard() {
    QVector<Account> accounts = m_bank->getAllAccountsSorted("ID", true);
    double totalBal = 0;
    for (const auto& a : accounts) totalBal += a.getBalance();
    m_lblTotalAccounts->setText(QString::number(accounts.size()));
    m_lblTotalBalance->setText(formatCurrency(totalBal));
    m_lblPendingTrans->setText(QString::number(m_bank->getPendingTransactions()));
    
    QLabel* dTitle = m_stackedWidget->widget(0)->findChild<QLabel*>("dashboardTitle");
    if (dTitle) {
        dTitle->setText(QString("Welcome, %1 (%2)").arg(m_currentUser.getFullName(), m_currentUser.roleString()));
    }
    
    QVector<Transaction> recent = m_bank->getRecentTransactions(5);
    int limit = qMin(5, recent.size());
    m_recentTransTable->setRowCount(limit);
    for (int i = 0; i < limit; i++) {
        m_recentTransTable->setItem(i, 0, new QTableWidgetItem(QString::number(recent[i].getTransactionId())));
        m_recentTransTable->setItem(i, 1, new QTableWidgetItem(formatId(recent[i].getAccountId())));
        m_recentTransTable->setItem(i, 2, new QTableWidgetItem(recent[i].typeToString()));
        m_recentTransTable->setItem(i, 3, new QTableWidgetItem(formatCurrency(recent[i].getAmount())));
        m_recentTransTable->setItem(i, 4, new QTableWidgetItem(recent[i].getDateTime().toString("MM-dd hh:mm")));
    }
}

void MainWindow::showStatusMessage(const QString& message, bool isError) {
    m_statusLabel->setText(message);
    m_statusLabel->setStyleSheet(isError ? "color:#ef4444; font-weight:bold;" : "color:#10b981; font-weight:bold;");
    QTimer::singleShot(5000, [this]() { m_statusLabel->clear(); });
}









void MainWindow::applyRolePermissions() {
    UserRole role = m_currentUser.getRole();
    
    bool canCreate = (role == UserRole::ACCOUNTANT || role == UserRole::ADMIN);
    bool canDeposit = (role == UserRole::ACCOUNTANT || role == UserRole::ADMIN);
    bool canWithdraw = (role == UserRole::ACCOUNTANT || role == UserRole::ADMIN);
    bool canTransfer = (role == UserRole::ACCOUNTANT || role == UserRole::CUSTOMER || role == UserRole::ADMIN);
    bool canViewAll = (role == UserRole::ADMIN || role == UserRole::MANAGER || role == UserRole::ACCOUNTANT);
    bool canSearch = (role != UserRole::CUSTOMER);
    bool canEdit = (role == UserRole::ADMIN || role == UserRole::MANAGER);
    bool canHistory = (role != UserRole::CUSTOMER);
    bool canManageUsers = (role == UserRole::ADMIN || role == UserRole::MANAGER);
    bool canDeleteAccount = (role == UserRole::ADMIN || role == UserRole::MANAGER);
    bool canMyAccounts = (role == UserRole::CUSTOMER || role == UserRole::ADMIN);
    bool canApprove = (role == UserRole::ADMIN || role == UserRole::MANAGER);
    bool canGetLoan = (role == UserRole::CUSTOMER || role == UserRole::ADMIN);
    bool canFinancials = (role == UserRole::ADMIN || role == UserRole::MANAGER || role == UserRole::ACCOUNTANT);
    
    if (role == UserRole::CUSTOMER) {
        canSearch = false;
        canEdit = false;
        canManageUsers = false;
        canDeleteAccount = false;
        canHistory = false;
        
        if (m_lblTotalAccounts && m_lblTotalAccounts->parentWidget()) m_lblTotalAccounts->parentWidget()->setVisible(false);
        if (m_lblTotalBalance && m_lblTotalBalance->parentWidget()) m_lblTotalBalance->parentWidget()->setVisible(false);
        if (m_lblPendingTrans && m_lblPendingTrans->parentWidget()) m_lblPendingTrans->parentWidget()->setVisible(false);
    }
    
    if (role == UserRole::ACCOUNTANT) {
        if (m_lblTotalBalance && m_lblTotalBalance->parentWidget()) m_lblTotalBalance->parentWidget()->setVisible(false);
    }
    
    m_btnCreate->setVisible(canCreate);
    m_btnDeposit->setVisible(canDeposit);
    m_btnWithdraw->setVisible(canWithdraw);
    m_btnTransfer->setVisible(canTransfer);
    if (m_btnMyAccounts) m_btnMyAccounts->setVisible(canMyAccounts);
    m_btnAllAccounts->setVisible(canViewAll);
    m_btnSearch->setVisible(canSearch);
    m_btnEdit->setVisible(canEdit);
    m_btnHistory->setVisible(canHistory);
    if (m_btnEditTransaction) m_btnEditTransaction->setVisible(role == UserRole::ADMIN);
    m_btnManageUsers->setVisible(canManageUsers);
    if (role == UserRole::ADMIN) m_btnManageUsers->setText("Hire Manager");
    else if (role == UserRole::MANAGER) m_btnManageUsers->setText("Hire Staff");
    m_btnApprovals->setVisible(canApprove);
    m_btnGetLoan->setVisible(canGetLoan);
    m_btnFinancials->setVisible(canFinancials);
    m_btnExchangeRates->setVisible(true);
    m_btnReports->setVisible(true);
    bool canAirtime = (role == UserRole::CUSTOMER);
    m_btnAirtime->setVisible(canAirtime);
    if (m_btnAdminSettings) m_btnAdminSettings->setVisible(role == UserRole::ADMIN);
    if (m_btnWorkerPayment) m_btnWorkerPayment->setVisible(role == UserRole::ADMIN);
    
    if (m_detailBtnDeposit) m_detailBtnDeposit->setVisible(canDeposit);
    if (m_detailBtnWithdraw) m_detailBtnWithdraw->setVisible(canWithdraw);
    if (m_detailBtnTransfer) m_detailBtnTransfer->setVisible(canTransfer);
    
    if (!canDeleteAccount) {
        if (m_detailBtnDelete) m_detailBtnDelete->setVisible(false);
        QList<QPushButton*> buttons = m_stackedWidget->widget(6)->findChildren<QPushButton*>();
        for (QPushButton* b : buttons) {
            if (b->text() == "Delete Selected") {
                b->setVisible(false);
                break;
            }
        }
    }
}



















void MainWindow::checkForNewMessages() {
    if (m_currentUser.getRole() != UserRole::CUSTOMER) return;

    QVector<Transaction> recent = m_bank->getRecentTransactions(1);
    if (recent.isEmpty()) return;

    int latestId = recent[0].getTransactionId();
    if (m_lastKnownTransId == 0) {
        m_lastKnownTransId = latestId;
        return;
    }

    if (latestId > m_lastKnownTransId) {
        m_lastKnownTransId = latestId;
        
        QVector<Account> myAccounts = m_bank->getAccountsByNationalId(m_currentUser.getUsername());
        bool involved = false;
        for (const auto& acc : myAccounts) {
            if (recent[0].getAccountId() == acc.getAccountId() || 
                recent[0].getTargetAccountId() == acc.getAccountId()) {
                involved = true;
                break;
            }
        }
        
        if (involved) {
            QString typeStr = (recent[0].getType() == TransactionType::DEPOSIT) ? "Deposit" :
                              (recent[0].getType() == TransactionType::WITHDRAW) ? "Withdrawal" : "Transfer";
            QString msg = QString("New Transaction Alert!\n\nType: %1\nAmount: $%2\nAccount: %3")
                              .arg(typeStr)
                              .arg(formatCurrency(recent[0].getAmount()))
                              .arg(formatId(recent[0].getAccountId()));
            QMessageBox::information(this, "Automatic Message", msg);
            refreshDashboard();
        }
    }
}























void MainWindow::showFinancials() {
    m_stackedWidget->setCurrentIndex(14); setActiveButton(m_btnFinancials);
    refreshFinancials();
}






void MainWindow::showExchangeRates() {
    m_stackedWidget->setCurrentIndex(15); setActiveButton(m_btnExchangeRates);
}


void MainWindow::showAdminSettings() {
    m_stackedWidget->setCurrentIndex(16);
    setActiveButton(m_btnAdminSettings);
    
    if (m_adminInterestRate) m_adminInterestRate->setText(QString::number(m_bank->getLoanInterestRate() * 100.0, 'f', 2));
    if (m_adminCurrencyCombo && m_adminExchangeRateInput) {
        QString currentCode = m_adminCurrencyCombo->currentText();
        m_adminExchangeRateInput->setText(QString::number(m_bank->getExchangeRate(currentCode), 'f', 2));
    }
}









void MainWindow::showMyProfile() {
    m_stackedWidget->setCurrentIndex(17);
    setActiveButton(m_btnMyProfile);
}

QWidget* MainWindow::createMyProfilePage() {
    QWidget* page = new QWidget();
    QVBoxLayout* lay = new QVBoxLayout(page);
    lay->setAlignment(Qt::AlignTop);
    lay->setSpacing(15);
    
    QLabel* t = new QLabel("My Profile"); 
    t->setObjectName("pageTitle"); 
    lay->addWidget(t);
    
    QFrame* card = new QFrame();
    card->setStyleSheet("background:#1e293b; border-radius:12px; padding:20px;");
    QHBoxLayout* cardLay = new QHBoxLayout(card);
    
    m_profilePicBtn = new QPushButton();
    m_profilePicBtn->setFixedSize(120, 120);
    m_profilePicBtn->setStyleSheet("QPushButton { background:#334155; border-radius:60px; border: 2px solid #475569; } QPushButton:hover { border: 2px solid #38bdf8; }");
    m_profilePicBtn->setCursor(Qt::PointingHandCursor);
    m_profilePicBtn->setToolTip("Click to change profile photo");
    
    if(!m_currentUser.getProfilePicPath().isEmpty()) {
        QPixmap pix(m_currentUser.getProfilePicPath());
        if(!pix.isNull()) {
            QIcon icon(pix);
            m_profilePicBtn->setIcon(icon);
            m_profilePicBtn->setIconSize(QSize(120, 120));
        }
    }
    connect(m_profilePicBtn, &QPushButton::clicked, this, &MainWindow::onChangeProfilePic);
    cardLay->addWidget(m_profilePicBtn);
    cardLay->addSpacing(20);
    
    QGridLayout* infoGrid = new QGridLayout();
    infoGrid->setSpacing(10);
    
    auto addRowInput = [&](int row, const QString& label, QWidget* w) {
        QLabel* lbl = new QLabel(label); 
        lbl->setStyleSheet("color:#94a3b8; font-size:14px; font-weight:bold;");
        if(QLineEdit* le = qobject_cast<QLineEdit*>(w)) {
            le->setStyleSheet("background:#0f172a; color:#f8fafc; border:1px solid #334155; padding:5px; border-radius:4px;");
        } else if(QComboBox* cb = qobject_cast<QComboBox*>(w)) {
            cb->setStyleSheet("background:#0f172a; color:#f8fafc; border:1px solid #334155; padding:5px; border-radius:4px;");
        }
        infoGrid->addWidget(lbl, row, 0);
        infoGrid->addWidget(w, row, 1);
    };
    
    m_profileFirstNameInput = new QLineEdit(m_currentUser.getFirstName());
    m_profileLastNameInput = new QLineEdit(m_currentUser.getLastName());
    
    m_profileUsernameLabel = new QLabel(m_currentUser.getUsername());
    m_profileUsernameLabel->setStyleSheet("color:#f8fafc; font-size:15px;");
    
    m_profileRoleLabel = new QLabel(m_currentUser.roleString());
    m_profileRoleLabel->setStyleSheet("color:#f8fafc; font-size:15px;");
    
    m_profileNationalIdInput = new QLineEdit(m_currentUser.getNationalId());
    
    m_profileAgeInput = new QLineEdit(QString::number(m_currentUser.getAge()));
    m_profileAgeInput->setValidator(new QIntValidator(1, 150, this));
    
    m_profileSexCombo = new QComboBox();
    m_profileSexCombo->addItems({"Male", "Female"});
    m_profileSexCombo->setCurrentText(m_currentUser.getSex());
    
    m_profileEducationCombo = new QComboBox();
    m_profileEducationCombo->addItems({"None", "Certificate", "Diploma", "Degree", "Masters", "PhD"});
    m_profileEducationCombo->setCurrentText(m_currentUser.getEducationLevel());
    
    m_profileDegreeInput = new QLineEdit(m_currentUser.getDegreeName());

    addRowInput(0, "First Name:", m_profileFirstNameInput);
    addRowInput(1, "Last Name:", m_profileLastNameInput);
    
    QLabel* unLbl = new QLabel("Username:"); unLbl->setStyleSheet("color:#94a3b8; font-size:14px; font-weight:bold;");
    infoGrid->addWidget(unLbl, 2, 0); infoGrid->addWidget(m_profileUsernameLabel, 2, 1);
    
    QLabel* rlLbl = new QLabel("Role:"); rlLbl->setStyleSheet("color:#94a3b8; font-size:14px; font-weight:bold;");
    infoGrid->addWidget(rlLbl, 3, 0); infoGrid->addWidget(m_profileRoleLabel, 3, 1);
    
    addRowInput(4, "National ID:", m_profileNationalIdInput);
    addRowInput(5, "Age:", m_profileAgeInput);
    addRowInput(6, "Sex:", m_profileSexCombo);
    
    if (m_currentUser.getRole() != UserRole::CUSTOMER) {
        addRowInput(7, "Education:", m_profileEducationCombo);
        addRowInput(8, "Degree:", m_profileDegreeInput);
    }
    
    bool isAdmin = (m_currentUser.getRole() == UserRole::ADMIN);
    QString readOnlyStyle = "background:#1e293b; color:#94a3b8; border:1px solid #1e293b; padding:5px; border-radius:4px;";
    
    if (!isAdmin) {
        m_profileFirstNameInput->setReadOnly(true);
        m_profileFirstNameInput->setStyleSheet(readOnlyStyle);
        m_profileLastNameInput->setReadOnly(true);
        m_profileLastNameInput->setStyleSheet(readOnlyStyle);
        m_profileNationalIdInput->setReadOnly(true);
        m_profileNationalIdInput->setStyleSheet(readOnlyStyle);
        m_profileAgeInput->setReadOnly(true);
        m_profileAgeInput->setStyleSheet(readOnlyStyle);
        m_profileSexCombo->setEnabled(false);
        m_profileSexCombo->setStyleSheet(readOnlyStyle);
        m_profileEducationCombo->setEnabled(false);
        m_profileEducationCombo->setStyleSheet(readOnlyStyle);
        m_profileDegreeInput->setReadOnly(true);
        m_profileDegreeInput->setStyleSheet(readOnlyStyle);
    }
    
    cardLay->addLayout(infoGrid);
    cardLay->addStretch();
    
    QVBoxLayout* actionsLay = new QVBoxLayout();
    QPushButton* btnPass = new QPushButton("Change Password");
    btnPass->setObjectName("actionBtn");
    connect(btnPass, &QPushButton::clicked, this, &MainWindow::onChangePassword);
    
    QPushButton* btnSave = new QPushButton("Update Profile Details");
    btnSave->setObjectName("actionBtn");
    btnSave->setStyleSheet("background:#0ea5e9; color:white; font-weight:bold; padding:8px; border-radius:6px;");
    connect(btnSave, &QPushButton::clicked, this, &MainWindow::onUpdateMyProfile);
    if (!isAdmin) btnSave->setVisible(false);
    
    actionsLay->addWidget(btnPass);
    actionsLay->addWidget(btnSave);
    actionsLay->addStretch();
    
    cardLay->addLayout(actionsLay);
    lay->addWidget(card);
    lay->addStretch();
    
    return page;
}

void MainWindow::onChangeProfilePic() {
    QString fileName = QFileDialog::getOpenFileName(this, "Select Profile Picture", "", "Images (*.png *.jpg *.jpeg)");
    if (!fileName.isEmpty()) {
        m_currentUser.setProfilePicPath(fileName);
        QPixmap pix(fileName);
        if (!pix.isNull()) {
            QIcon icon(pix);
            m_profilePicBtn->setIcon(icon);
            m_profilePicBtn->setIconSize(QSize(120, 120));
        }
        m_bank->updateUser(m_currentUser);
        showStatusMessage("Profile picture updated.");
    }
}

void MainWindow::onChangePassword() {
    QDialog dlg(this);
    dlg.setWindowTitle("Change Password");
    dlg.setStyleSheet("QDialog { background: #1e293b; color: #f8fafc; } QLabel { color: #cbd5e1; } QLineEdit { background: #0f172a; border: 1px solid #334155; color: #f8fafc; padding: 5px; }");
    QVBoxLayout* l = new QVBoxLayout(&dlg);
    
    QLineEdit* oldP = new QLineEdit(); oldP->setEchoMode(QLineEdit::Password);
    QLineEdit* newP = new QLineEdit(); newP->setEchoMode(QLineEdit::Password);
    QLineEdit* confP = new QLineEdit(); confP->setEchoMode(QLineEdit::Password);
    
    l->addWidget(new QLabel("Current Password:")); l->addWidget(oldP);
    l->addWidget(new QLabel("New Password:")); l->addWidget(newP);
    l->addWidget(new QLabel("Confirm New Password:")); l->addWidget(confP);
    
    QPushButton* btn = new QPushButton("Save");
    btn->setStyleSheet("background: #10b981; color: white; padding: 5px; border-radius: 4px;");
    l->addWidget(btn);
    
    connect(btn, &QPushButton::clicked, [&]() {
        if (oldP->text() != m_currentUser.getPassword()) {
            QMessageBox::warning(&dlg, "Error", "Incorrect current password.");
            return;
        }
        if (newP->text() != confP->text()) {
            QMessageBox::warning(&dlg, "Error", "New passwords do not match.");
            return;
        }
        if (newP->text().length() < 6) {
            QMessageBox::warning(&dlg, "Error", "Password must be at least 6 characters.");
            return;
        }
        if (m_bank->changePassword(m_currentUser.getUsername(), newP->text())) {
            m_currentUser.setPassword(newP->text());
            QMessageBox::information(&dlg, "Success", "Password changed successfully.");
            dlg.accept();
        } else {
            QMessageBox::warning(&dlg, "Error", m_bank->getLastError());
        }
    });
    
    dlg.exec();
}

void MainWindow::showReports() {
    m_stackedWidget->setCurrentIndex(18);
    setActiveButton(m_btnReports);
    onRefreshReports();
}













void MainWindow::onUpdateMyProfile() {
    QString fName = m_profileFirstNameInput->text().trimmed();
    QString lName = m_profileLastNameInput->text().trimmed();
    QString nid = m_profileNationalIdInput->text().trimmed();
    int age = m_profileAgeInput->text().toInt();
    QString sex = m_profileSexCombo->currentText();
    
    if (fName.isEmpty() || lName.isEmpty() || nid.isEmpty() || age <= 0) {
        showStatusMessage("Please fill all required profile fields.", true);
        return;
    }
    
    m_currentUser.setFirstName(fName);
    m_currentUser.setLastName(lName);
    m_currentUser.setFullName(fName + " " + lName);
    m_currentUser.setNationalId(nid);
    m_currentUser.setAge(age);
    m_currentUser.setSex(sex);
    
    if (m_currentUser.getRole() != UserRole::CUSTOMER) {
        m_currentUser.setEducationLevel(m_profileEducationCombo->currentText());
        m_currentUser.setDegreeName(m_profileDegreeInput->text().trimmed());
    }
    
    if (m_bank->updateUser(m_currentUser)) {
        showStatusMessage("Profile updated successfully.");
    } else {
        showStatusMessage("Failed to update profile in database.", true);
    }
}

void MainWindow::showTransactionMessage(const QString& type, double amount, int accountId, double newBalance) {
    QDialog* msgBox = new QDialog(this);
    msgBox->setWindowFlags(Qt::Dialog | Qt::FramelessWindowHint);
    msgBox->setAttribute(Qt::WA_TranslucentBackground);
    msgBox->setFixedSize(300, 150);
    
    if (QWidget* parent = parentWidget()) {
        msgBox->move(parent->mapToGlobal(QPoint(parent->width() - 320, 50)));
    }
    
    QFrame* frame = new QFrame(msgBox);
    frame->setGeometry(0, 0, 300, 150);
    frame->setStyleSheet("background:#1e293b; border-radius:12px; border:2px solid #38bdf8;");
    
    QVBoxLayout* lay = new QVBoxLayout(frame);
    lay->setContentsMargins(15, 15, 15, 15);
    
    QLabel* title = new QLabel(QString("🔔 %1 Successful").arg(type));
    title->setStyleSheet("color:#38bdf8; font-weight:bold; font-size:14px; border:none;");
    lay->addWidget(title);
    
    QLabel* text = new QLabel(QString("Account #%1\nAmount: %2\nNew Balance: %3")
                                .arg(formatId(accountId))
                                .arg(formatCurrency(amount))
                                .arg(formatCurrency(newBalance)));
    text->setStyleSheet("color:#f8fafc; font-size:13px; border:none;");
    lay->addWidget(text);
    
    QPushButton* closeBtn = new QPushButton("Close");
    closeBtn->setStyleSheet("background:#334155; color:white; border-radius:6px; padding:5px;");
    connect(closeBtn, &QPushButton::clicked, msgBox, &QDialog::accept);
    lay->addWidget(closeBtn);
    
    msgBox->exec();
}

void MainWindow::showAirtime() {
    m_stackedWidget->setCurrentIndex(19);
    setActiveButton(m_btnAirtime);
    
    m_airtimeAccountCombo->clear();
    QVector<Account> myAccounts = m_bank->getAccountsByNationalId(m_currentUser.getNationalId());
    for (const auto& acc : myAccounts) {
        m_airtimeAccountCombo->addItem(
            QString("#%1 - %2").arg(formatId(acc.getAccountId())).arg(formatCurrency(acc.getBalance())),
            acc.getAccountId()
        );
    }
}

void MainWindow::showWorkerPayment() {
    m_stackedWidget->setCurrentIndex(20);
    setActiveButton(m_btnWorkerPayment);
    
    // Populate worker table
    QVector<User> users = m_bank->getUsers();
    m_workerTable->setRowCount(0);
    int row = 0;
    for (const auto& u : users) {
        if (u.getRole() == UserRole::MANAGER || u.getRole() == UserRole::ACCOUNTANT) {
            m_workerTable->insertRow(row);
            m_workerTable->setItem(row, 0, new QTableWidgetItem(QString::number(u.getUserId())));
            m_workerTable->setItem(row, 1, new QTableWidgetItem(u.getFullName()));
            m_workerTable->setItem(row, 2, new QTableWidgetItem(u.roleString()));
            m_workerTable->setItem(row, 3, new QTableWidgetItem(u.getNationalId()));
            row++;
        }
    }
}

void MainWindow::onProcessWorkerPayment() {
    int row = m_workerTable->currentRow();
    if (row < 0) {
        showStatusMessage("Please select a worker to pay.", true);
        return;
    }

    QString nationalId = m_workerTable->item(row, 3)->text();
    double amount = m_workerSalaryInput->text().toDouble();
    
    if (amount <= 0) {
        showStatusMessage("Please enter a valid amount.", true);
        return;
    }

    QVector<Account> accounts = m_bank->getAccountsByNationalId(nationalId);
    if (accounts.isEmpty()) {
        showStatusMessage("Worker does not have a bank account linked to their National ID.", true);
        return;
    }

    // Pay into the first account found
    int accountId = accounts[0].getAccountId();
    if (m_bank->deposit(accountId, amount)) {
        showStatusMessage(QString("Payment of %1 processed for %2.")
            .arg(formatCurrency(amount))
            .arg(m_workerTable->item(row, 1)->text()));
        m_workerSalaryInput->clear();
        refreshDashboard();
    } else {
        showStatusMessage(m_bank->getLastError(), true);
    }
}
