#include "MainWindow.h"
#include <QMessageBox>
#include <QGridLayout>
#include <QHeaderView>
#include <QScrollArea>
#include <QSpacerItem>
#include <QDoubleValidator>
#include <QIntValidator>
#include <QFileDialog>
#include <QCamera>
#include <QMediaCaptureSession>
#include <QImageCapture>
#include <QVideoWidget>
#include <QApplication>
#include <QDir>
#include <QDateTime>

QWidget* MainWindow::createCreateAccountPage() {
    QWidget* page = new QWidget();
    QVBoxLayout* lay = new QVBoxLayout(page);
    QLabel* t = new QLabel("Create Customer Account"); t->setObjectName("pageTitle"); lay->addWidget(t);
    QFrame* form = new QFrame(); form->setStyleSheet("background:#1e293b; border-radius:12px; padding:20px;");
    QGridLayout* fl = new QGridLayout(form);
    
    int row = 0;
    fl->addWidget(new QLabel("First Name:"), row, 0);
    m_createFirstNameInput = new QLineEdit(); m_createFirstNameInput->setPlaceholderText("First name"); fl->addWidget(m_createFirstNameInput, row++, 1);

    fl->addWidget(new QLabel("Last Name:"), row, 0);
    m_createLastNameInput = new QLineEdit(); m_createLastNameInput->setPlaceholderText("Last name"); fl->addWidget(m_createLastNameInput, row++, 1);

    fl->addWidget(new QLabel("Age:"), row, 0);
    m_createAgeInput = new QLineEdit(); m_createAgeInput->setPlaceholderText("Age");
    m_createAgeInput->setValidator(new QIntValidator(1, 150, this)); fl->addWidget(m_createAgeInput, row++, 1);

    fl->addWidget(new QLabel("Sex:"), row, 0);
    m_createSexCombo = new QComboBox(); m_createSexCombo->addItems({"Male", "Female"}); fl->addWidget(m_createSexCombo, row++, 1);

    fl->addWidget(new QLabel("National ID (Username):"), row, 0);
    m_createNationalIdInput = new QLineEdit(); m_createNationalIdInput->setPlaceholderText("National ID"); fl->addWidget(m_createNationalIdInput, row++, 1);

    fl->addWidget(new QLabel("Customer Password:"), row, 0);
    m_createPasswordInput = new QLineEdit(); m_createPasswordInput->setPlaceholderText("Password for login"); m_createPasswordInput->setEchoMode(QLineEdit::Password); fl->addWidget(m_createPasswordInput, row++, 1);

    fl->addWidget(new QLabel("Initial Balance:"), row, 0);
    m_createBalanceInput = new QLineEdit(); m_createBalanceInput->setPlaceholderText("0.00");
    m_createBalanceInput->setValidator(new QDoubleValidator(0, 999999999, 2, this)); fl->addWidget(m_createBalanceInput, row++, 1);

    fl->addWidget(new QLabel("Transfer PIN (4 digits):"), row, 0);
    m_createPinInput = new QLineEdit(); m_createPinInput->setPlaceholderText("0000"); m_createPinInput->setEchoMode(QLineEdit::Password); fl->addWidget(m_createPinInput, row++, 1);

    fl->addWidget(new QLabel("Profile Picture:"), row, 0);
    QHBoxLayout* picRow = new QHBoxLayout();
    m_createProfilePicPath = new QLineEdit(); m_createProfilePicPath->setPlaceholderText("No file selected");
    m_createProfilePicPath->setReadOnly(true);
    picRow->addWidget(m_createProfilePicPath);
    QPushButton* browseBtn = new QPushButton("Browse");
    browseBtn->setObjectName("actionBtn");
    connect(browseBtn, &QPushButton::clicked, this, [this]() {
        QString path = QFileDialog::getOpenFileName(this, "Select Profile Picture", "", "Images (*.png *.jpg *.jpeg *.bmp)");
        if (!path.isEmpty()) m_createProfilePicPath->setText(path);
    });
    picRow->addWidget(browseBtn);
    
    QPushButton* cameraBtn = new QPushButton("Camera");
    cameraBtn->setObjectName("actionBtn");
    cameraBtn->setStyleSheet("background:#10b981; color:white; font-weight:bold; padding:10px; border-radius:8px;");
    connect(cameraBtn, &QPushButton::clicked, this, [this]() {
        QDialog* camDialog = new QDialog(this);
        camDialog->setWindowTitle("Capture Photo"); camDialog->setFixedSize(500, 450); camDialog->setStyleSheet("background:#0f172a;");
        QVBoxLayout* camLay = new QVBoxLayout(camDialog);
        QVideoWidget* viewfinder = new QVideoWidget(); viewfinder->setMinimumSize(460, 340); camLay->addWidget(viewfinder);
        QCamera* camera = new QCamera(camDialog); QMediaCaptureSession* session = new QMediaCaptureSession(camDialog); QImageCapture* capture = new QImageCapture(camDialog);
        session->setCamera(camera); session->setImageCapture(capture); session->setVideoOutput(viewfinder);
        camera->start();
        QPushButton* snapBtn = new QPushButton("Capture"); snapBtn->setStyleSheet("background:#0284c7; color:white; padding:12px; border-radius:8px; font-weight:bold; font-size:14px;"); camLay->addWidget(snapBtn);
        connect(snapBtn, &QPushButton::clicked, this, [capture]() { capture->captureToFile(); });
        connect(capture, &QImageCapture::imageSaved, this, [this, camDialog, camera](int id, const QString& path) {
            Q_UNUSED(id);
            QString destDir = QApplication::applicationDirPath() + "/profiles"; QDir().mkpath(destDir);
            QString destFile = destDir + "/" + QFileInfo(path).fileName(); QFile::copy(path, destFile);
            m_createProfilePicPath->setText(destFile); camera->stop(); camDialog->accept();
        });
        camDialog->exec();
    });
    picRow->addWidget(cameraBtn);
    QWidget* picWidget = new QWidget(); picWidget->setLayout(picRow);
    fl->addWidget(picWidget, row++, 1);

    QHBoxLayout* btnLay = new QHBoxLayout();
    QPushButton* cancelBtn = new QPushButton("Cancel"); cancelBtn->setObjectName("dangerBtn");
    connect(cancelBtn, &QPushButton::clicked, this, [this](){ m_stackedWidget->setCurrentIndex(0); });
    QPushButton* btn = new QPushButton("Create Account & Customer"); btn->setObjectName("actionBtn");
    connect(btn, &QPushButton::clicked, this, &MainWindow::onCreateAccount);
    btnLay->addWidget(cancelBtn); btnLay->addWidget(btn);
    fl->addLayout(btnLay, row, 0, 1, 2);
    
    lay->addWidget(form); lay->addStretch();
    return page;
}

QWidget* MainWindow::createDepositPage() {
    QWidget* page = new QWidget();
    QVBoxLayout* lay = new QVBoxLayout(page);
    QLabel* t = new QLabel("Deposit Money"); t->setObjectName("pageTitle"); lay->addWidget(t);
    QFrame* form = new QFrame(); form->setStyleSheet("background:#1e293b; border-radius:12px; padding:20px;");
    QVBoxLayout* fl = new QVBoxLayout(form);
    QLabel* l1 = new QLabel("Account ID:"); l1->setObjectName("formLabel"); fl->addWidget(l1);
    m_depositIdInput = new QLineEdit(); m_depositIdInput->setPlaceholderText("Enter account ID");
    m_depositIdInput->setValidator(new QIntValidator(1, 999999, this)); fl->addWidget(m_depositIdInput);
    fl->addSpacing(10);
    QLabel* l2 = new QLabel("Amount:"); l2->setObjectName("formLabel"); fl->addWidget(l2);
    m_depositAmountInput = new QLineEdit(); m_depositAmountInput->setPlaceholderText("0.00");
    m_depositAmountInput->setValidator(new QDoubleValidator(0.01, 999999999, 2, this)); fl->addWidget(m_depositAmountInput);
    fl->addSpacing(15);
    QHBoxLayout* btnLay = new QHBoxLayout();
    QPushButton* cancelBtn = new QPushButton("Cancel"); cancelBtn->setObjectName("dangerBtn");
    connect(cancelBtn, &QPushButton::clicked, this, [this](){ m_stackedWidget->setCurrentIndex(0); });
    QPushButton* btn = new QPushButton("Deposit"); btn->setObjectName("actionBtn");
    connect(btn, &QPushButton::clicked, this, &MainWindow::onDeposit);
    btnLay->addWidget(cancelBtn); btnLay->addWidget(btn);
    fl->addLayout(btnLay);
    fl->addStretch(); lay->addWidget(form); lay->addStretch();
    return page;
}

QWidget* MainWindow::createWithdrawPage() {
    QWidget* page = new QWidget();
    QVBoxLayout* lay = new QVBoxLayout(page);
    QLabel* t = new QLabel("Withdraw Money"); t->setObjectName("pageTitle"); lay->addWidget(t);
    QFrame* form = new QFrame(); form->setStyleSheet("background:#1e293b; border-radius:12px; padding:20px;");
    QVBoxLayout* fl = new QVBoxLayout(form);
    QLabel* l1 = new QLabel("Account ID:"); l1->setObjectName("formLabel"); fl->addWidget(l1);
    m_withdrawIdInput = new QLineEdit(); m_withdrawIdInput->setPlaceholderText("Enter account ID");
    m_withdrawIdInput->setValidator(new QIntValidator(1, 999999, this)); fl->addWidget(m_withdrawIdInput);
    fl->addSpacing(10);
    QLabel* l2 = new QLabel("Amount:"); l2->setObjectName("formLabel"); fl->addWidget(l2);
    m_withdrawAmountInput = new QLineEdit(); m_withdrawAmountInput->setPlaceholderText("0.00");
    m_withdrawAmountInput->setValidator(new QDoubleValidator(0.01, 999999999, 2, this)); fl->addWidget(m_withdrawAmountInput);
    fl->addSpacing(10);
    QLabel* l3 = new QLabel("PIN (4 digits):"); l3->setObjectName("formLabel"); fl->addWidget(l3);
    m_withdrawPinInput = new QLineEdit(); m_withdrawPinInput->setPlaceholderText("0000"); m_withdrawPinInput->setEchoMode(QLineEdit::Password);
    fl->addWidget(m_withdrawPinInput);
    fl->addSpacing(15);
    QHBoxLayout* btnLay = new QHBoxLayout();
    QPushButton* cancelBtn = new QPushButton("Cancel"); cancelBtn->setObjectName("dangerBtn");
    connect(cancelBtn, &QPushButton::clicked, this, [this](){ m_stackedWidget->setCurrentIndex(0); });
    QPushButton* btn = new QPushButton("Withdraw"); btn->setObjectName("actionBtn");
    connect(btn, &QPushButton::clicked, this, &MainWindow::onWithdraw);
    btnLay->addWidget(cancelBtn); btnLay->addWidget(btn);
    fl->addLayout(btnLay);
    fl->addStretch(); lay->addWidget(form); lay->addStretch();
    return page;
}

QWidget* MainWindow::createTransferPage() {
    QWidget* page = new QWidget();
    QVBoxLayout* lay = new QVBoxLayout(page);
    QLabel* t = new QLabel("Transfer Money"); t->setObjectName("pageTitle"); lay->addWidget(t);
    QFrame* form = new QFrame(); form->setStyleSheet("background:#1e293b; border-radius:12px; padding:20px;");
    QVBoxLayout* fl = new QVBoxLayout(form);
    QLabel* l1 = new QLabel("From Account ID:"); l1->setObjectName("formLabel"); fl->addWidget(l1);
    m_transferFromInput = new QLineEdit(); m_transferFromInput->setPlaceholderText("Source account");
    m_transferFromInput->setValidator(new QIntValidator(1, 999999, this)); fl->addWidget(m_transferFromInput);
    fl->addSpacing(10);
    QLabel* l2 = new QLabel("To Account ID:"); l2->setObjectName("formLabel"); fl->addWidget(l2);
    m_transferToInput = new QLineEdit(); m_transferToInput->setPlaceholderText("Target account");
    m_transferToInput->setValidator(new QIntValidator(1, 999999, this)); fl->addWidget(m_transferToInput);
    fl->addSpacing(10);
    QLabel* l3 = new QLabel("Amount:"); l3->setObjectName("formLabel"); fl->addWidget(l3);
    m_transferAmountInput = new QLineEdit(); m_transferAmountInput->setPlaceholderText("0.00");
    m_transferAmountInput->setValidator(new QDoubleValidator(0.01, 999999999, 2, this)); fl->addWidget(m_transferAmountInput);
    fl->addSpacing(10);
    QLabel* l4 = new QLabel("PIN (4 digits):"); l4->setObjectName("formLabel"); fl->addWidget(l4);
    m_transferPinInput = new QLineEdit(); m_transferPinInput->setPlaceholderText("0000"); m_transferPinInput->setEchoMode(QLineEdit::Password);
    fl->addWidget(m_transferPinInput);
    fl->addSpacing(15);
    QHBoxLayout* btnLay = new QHBoxLayout();
    QPushButton* cancelBtn = new QPushButton("Cancel"); cancelBtn->setObjectName("dangerBtn");
    connect(cancelBtn, &QPushButton::clicked, this, [this](){ m_stackedWidget->setCurrentIndex(0); });
    QPushButton* btn = new QPushButton("Transfer"); btn->setObjectName("actionBtn");
    connect(btn, &QPushButton::clicked, this, &MainWindow::onTransfer);
    btnLay->addWidget(cancelBtn); btnLay->addWidget(btn);
    fl->addLayout(btnLay);
    fl->addStretch(); lay->addWidget(form); lay->addStretch();
    return page;
}

QWidget* MainWindow::createMyAccountsPage() {
    QWidget* page = new QWidget();
    QVBoxLayout* lay = new QVBoxLayout(page);
    QLabel* t = new QLabel("My Accounts"); t->setObjectName("pageTitle"); lay->addWidget(t);
    
    QFrame* form = new QFrame(); form->setStyleSheet("background:#1e293b; border-radius:12px; padding:20px;");
    QHBoxLayout* fl = new QHBoxLayout(form);
    QLabel* l1 = new QLabel("National ID:"); l1->setObjectName("formLabel"); fl->addWidget(l1);
    m_myAccountsNationalIdInput = new QLineEdit(); m_myAccountsNationalIdInput->setPlaceholderText("Enter National ID"); fl->addWidget(m_myAccountsNationalIdInput);
    QPushButton* btn = new QPushButton("Search"); btn->setObjectName("actionBtn");
    connect(btn, &QPushButton::clicked, this, &MainWindow::onMyAccountsSearch); fl->addWidget(btn);
    lay->addWidget(form);
    
    m_myAccountsTable = new QTableWidget(0, 3);
    m_myAccountsTable->setHorizontalHeaderLabels({"Account ID", "Account Name", "Balance"});
    m_myAccountsTable->horizontalHeader()->setStretchLastSection(true);
    m_myAccountsTable->setEditTriggers(QTableWidget::NoEditTriggers);
    m_myAccountsTable->setSelectionBehavior(QTableWidget::SelectRows);
    lay->addWidget(m_myAccountsTable);
    
    return page;
}

QWidget* MainWindow::createGetLoanPage() {
    QWidget* page = new QWidget();
    QVBoxLayout* lay = new QVBoxLayout(page);
    QLabel* t = new QLabel("Get a Loan"); t->setObjectName("pageTitle"); lay->addWidget(t);
    
    QFrame* form = new QFrame(); form->setStyleSheet("background:#1e293b; border-radius:12px; padding:20px;");
    QGridLayout* fl = new QGridLayout(form);
    
    fl->addWidget(new QLabel("Select Account:"), 0, 0);
    m_loanAccountCombo = new QComboBox(); fl->addWidget(m_loanAccountCombo, 0, 1);
    
    fl->addWidget(new QLabel("Amount to Loan:"), 1, 0);
    m_loanAmountInput = new QLineEdit(); m_loanAmountInput->setPlaceholderText("Enter amount");
    m_loanAmountInput->setValidator(new QDoubleValidator(1, 10000000, 2, this));
    fl->addWidget(m_loanAmountInput, 1, 1);
    
    fl->addWidget(new QLabel("Months to Pay:"), 2, 0);
    m_loanMonthsInput = new QLineEdit(); m_loanMonthsInput->setPlaceholderText("e.g. 12");
    m_loanMonthsInput->setValidator(new QIntValidator(1, 360, this));
    fl->addWidget(m_loanMonthsInput, 2, 1);
    
    m_loanEmiLabel = new QLabel(formatCurrency(0)); m_loanEmiLabel->setStyleSheet("color:#34d399; font-weight:bold; font-size:18px;");
    m_loanTotalLabel = new QLabel(formatCurrency(0)); m_loanTotalLabel->setStyleSheet("color:#f87171; font-weight:bold; font-size:18px;");
    
    fl->addWidget(new QLabel("Estimated Monthly (EMI):"), 3, 0); fl->addWidget(m_loanEmiLabel, 3, 1);
    fl->addWidget(new QLabel("Total Payable:"), 4, 0); fl->addWidget(m_loanTotalLabel, 4, 1);
    
    fl->addWidget(new QLabel("Enter PIN to Confirm:"), 5, 0);
    m_loanPinInput = new QLineEdit(); m_loanPinInput->setEchoMode(QLineEdit::Password);
    fl->addWidget(m_loanPinInput, 5, 1);
    
    connect(m_loanAmountInput, &QLineEdit::textChanged, this, &MainWindow::onLoanInputsChanged);
    connect(m_loanMonthsInput, &QLineEdit::textChanged, this, &MainWindow::onLoanInputsChanged);
    
    lay->addWidget(form);
    
    QPushButton* btn = new QPushButton("Confirm Loan"); btn->setObjectName("actionBtn");
    connect(btn, &QPushButton::clicked, this, &MainWindow::onCustomerGetLoan);
    lay->addWidget(btn);
    lay->addStretch();
    return page;
}

QWidget* MainWindow::createAirtimePage() {
    QWidget* page = new QWidget();
    QVBoxLayout* lay = new QVBoxLayout(page);
    lay->setAlignment(Qt::AlignTop);
    lay->setSpacing(15);
    
    QLabel* t = new QLabel("Buy Airtime");
    t->setObjectName("pageTitle");
    lay->addWidget(t);
    
    QLabel* desc = new QLabel("Purchase mobile airtime directly from your bank account.");
    desc->setStyleSheet("color:#94a3b8; font-size:13px; margin-bottom:5px;");
    lay->addWidget(desc);
    
    QFrame* card = new QFrame();
    card->setStyleSheet("background:#1e293b; border-radius:12px; padding:25px;");
    QGridLayout* fl = new QGridLayout(card);
    fl->setSpacing(12);
    
    auto makeLabel = [](const QString& text) -> QLabel* {
        QLabel* l = new QLabel(text);
        l->setStyleSheet("color:#cbd5e1; font-size:13px; font-weight:bold;");
        return l;
    };
    
    auto makeInput = [](const QString& placeholder) -> QLineEdit* {
        QLineEdit* e = new QLineEdit();
        e->setPlaceholderText(placeholder);
        e->setFixedHeight(44);
        e->setStyleSheet("background:#0f172a; color:#f8fafc; border:1px solid #334155; padding:0 12px; border-radius:8px; font-size:14px;");
        return e;
    };
    
    int row = 0;
    
    fl->addWidget(makeLabel("Network Provider:"), row, 0);
    m_airtimeProviderCombo = new QComboBox();
    m_airtimeProviderCombo->addItems({"Safaricom (Ethiopia)", "Ethio Telecom"});
    m_airtimeProviderCombo->setFixedHeight(44);
    m_airtimeProviderCombo->setStyleSheet("background:#0f172a; color:#f8fafc; border:1px solid #334155; padding:0 12px; border-radius:8px; font-size:14px;");
    fl->addWidget(m_airtimeProviderCombo, row++, 1);
    
    fl->addWidget(makeLabel("Phone Number:"), row, 0);
    m_airtimePhoneInput = makeInput("e.g. 0912345678");
    fl->addWidget(m_airtimePhoneInput, row++, 1);
    
    fl->addWidget(makeLabel("Amount (ETB):"), row, 0);
    m_airtimeAmountInput = makeInput("e.g. 50");
    m_airtimeAmountInput->setValidator(new QIntValidator(1, 10000, this));
    fl->addWidget(m_airtimeAmountInput, row++, 1);
    
    QHBoxLayout* quickRow = new QHBoxLayout();
    for (int val : {5, 10, 25, 50, 100, 200}) {
        QPushButton* qb = new QPushButton(QString("%1 ETB").arg(val));
        qb->setFixedHeight(36);
        qb->setCursor(Qt::PointingHandCursor);
        qb->setStyleSheet("background:#334155; color:#38bdf8; border-radius:6px; font-weight:bold; padding:0 10px;");
        connect(qb, &QPushButton::clicked, this, [this, val]() {
            m_airtimeAmountInput->setText(QString::number(val));
        });
        quickRow->addWidget(qb);
    }
    fl->addLayout(quickRow, row++, 0, 1, 2);
    
    fl->addWidget(makeLabel("From Account:"), row, 0);
    m_airtimeAccountCombo = new QComboBox();
    m_airtimeAccountCombo->setFixedHeight(44);
    m_airtimeAccountCombo->setStyleSheet("background:#0f172a; color:#f8fafc; border:1px solid #334155; padding:0 12px; border-radius:8px; font-size:14px;");
    fl->addWidget(m_airtimeAccountCombo, row++, 1);
    
    fl->addWidget(makeLabel("PIN:"), row, 0);
    m_airtimePinInput = makeInput("Enter account PIN");
    m_airtimePinInput->setEchoMode(QLineEdit::Password);
    fl->addWidget(m_airtimePinInput, row++, 1);
    
    QPushButton* buyBtn = new QPushButton("Buy Airtime");
    buyBtn->setFixedHeight(48);
    buyBtn->setCursor(Qt::PointingHandCursor);
    buyBtn->setStyleSheet(
        "QPushButton { background: qlineargradient(x1:0,y1:0,x2:1,y2:0, stop:0 #059669, stop:1 #10b981);"
        " color:white; border:none; border-radius:10px; font-size:15px; font-weight:bold; }"
        "QPushButton:hover { background: qlineargradient(x1:0,y1:0,x2:1,y2:0, stop:0 #047857, stop:1 #059669); }"
    );
    connect(buyBtn, &QPushButton::clicked, this, &MainWindow::onBuyAirtime);
    fl->addWidget(buyBtn, row, 0, 1, 2);
    
    lay->addWidget(card);
    lay->addStretch();
    return page;
}

void MainWindow::onCreateAccount() {
    QString fName = m_createFirstNameInput->text().trimmed();
    QString lName = m_createLastNameInput->text().trimmed();
    int age = m_createAgeInput->text().toInt();
    QString sex = m_createSexCombo->currentText();
    QString password = m_createPasswordInput->text();
    QString picPath = m_createProfilePicPath->text().trimmed();
    QString balStr = m_createBalanceInput->text().trimmed();
    QString nidStr = m_createNationalIdInput->text().trimmed();
    QString pinStr = m_createPinInput->text().trimmed();
    
    if (fName.isEmpty() || lName.isEmpty() || nidStr.isEmpty() || password.isEmpty() || pinStr.isEmpty()) {
        showStatusMessage("Please fill all required fields.", true); return;
    }
    
    double balance = balStr.isEmpty() ? 0.0 : balStr.toDouble();
    QString fullName = fName + " " + lName;
    
    User newUser(0, nidStr, password, fName, lName, age, sex, nidStr, picPath, "None", "None", UserRole::CUSTOMER);
    if (!m_bank->addUser(newUser)) {
    }
    
    if (m_bank->createAccount(fullName, balance, nidStr, pinStr)) {
        QVector<Account> all = m_bank->getAllAccountsSorted("ID", false);
        QString idStr = all.isEmpty() ? "Unknown" : formatId(all.first().getAccountId());
        showStatusMessage(QString("Account created for '%1' with ID: %2").arg(fullName).arg(idStr));
        QMessageBox::information(this, "Success", QString("Account auto-generated with ID: %1\n\nPlease save this ID for future transactions.").arg(idStr));
        m_createFirstNameInput->clear(); m_createLastNameInput->clear(); m_createAgeInput->clear();
        m_createNationalIdInput->clear(); m_createPasswordInput->clear(); m_createProfilePicPath->clear();
        m_createBalanceInput->clear(); m_createPinInput->clear();
        m_stackedWidget->setCurrentIndex(0);
        refreshDashboard();
    } else {
        showStatusMessage(m_bank->getLastError(), true);
    }
}

void MainWindow::onDeposit() {
    QString idStr = m_depositIdInput->text().trimmed();
    QString amtStr = m_depositAmountInput->text().trimmed();
    if (idStr.isEmpty() || amtStr.isEmpty()) { showStatusMessage("Please fill all fields.", true); return; }
    double amt = amtStr.toDouble();
    if (QMessageBox::question(this, "Confirm Deposit",
            QString("Deposit %1 to account #%2?").arg(formatCurrency(amt)).arg(idStr)) != QMessageBox::Yes) return;
    if (m_bank->deposit(idStr.toInt(), amt)) {
        showStatusMessage(QString("%1 deposited to account #%2").arg(formatCurrency(amt)).arg(idStr));
        m_depositIdInput->clear(); m_depositAmountInput->clear();
        double newBal = 0.0;
        if (Account* acc = m_bank->searchAccount(idStr.toInt())) newBal = acc->getBalance();
        showTransactionMessage("Deposit", amt, idStr.toInt(), newBal);
    } else {
        showStatusMessage(m_bank->getLastError(), true);
    }
}

void MainWindow::onWithdraw() {
    QString idStr = m_withdrawIdInput->text().trimmed();
    QString amtStr = m_withdrawAmountInput->text().trimmed();
    QString pinStr = m_withdrawPinInput->text().trimmed();
    if (idStr.isEmpty() || amtStr.isEmpty()) { showStatusMessage("Please fill all fields.", true); return; }
    if (m_currentUser.getRole() == UserRole::CUSTOMER) {
        if (!m_bank->validatePin(idStr.toInt(), pinStr)) { showStatusMessage("Invalid PIN.", true); return; }
    }
    double amt = amtStr.toDouble();
    if (QMessageBox::question(this, "Confirm Withdrawal",
            QString("Withdraw %1 from account #%2?").arg(formatCurrency(amt)).arg(idStr)) != QMessageBox::Yes) return;
    if (m_bank->withdraw(idStr.toInt(), amt)) {
        showStatusMessage(QString("%1 withdrawn from account #%2").arg(formatCurrency(amt)).arg(idStr));
        m_withdrawIdInput->clear(); m_withdrawAmountInput->clear(); m_withdrawPinInput->clear();
        double newBal = 0.0;
        if (Account* acc = m_bank->searchAccount(idStr.toInt())) newBal = acc->getBalance();
        showTransactionMessage("Withdrawal", amt, idStr.toInt(), newBal);
    } else {
        showStatusMessage(m_bank->getLastError(), true);
    }
}

void MainWindow::onTransfer() {
    QString from = m_transferFromInput->text().trimmed();
    QString to = m_transferToInput->text().trimmed();
    QString amtStr = m_transferAmountInput->text().trimmed();
    QString pinStr = m_transferPinInput->text().trimmed();
    if (from.isEmpty() || to.isEmpty() || amtStr.isEmpty()) { showStatusMessage("Please fill all fields.", true); return; }
    if (m_currentUser.getRole() == UserRole::CUSTOMER) {
        if (!m_bank->validatePin(from.toInt(), pinStr)) { showStatusMessage("Invalid PIN.", true); return; }
    }
    double amt = amtStr.toDouble();
    if (QMessageBox::question(this, "Confirm Transfer",
            QString("Transfer %1 from #%2 to #%3?").arg(formatCurrency(amt)).arg(from, to)) != QMessageBox::Yes) return;
    if (m_bank->transfer(from.toInt(), to.toInt(), amt)) {
        showStatusMessage(QString("%1 transferred from #%2 to #%3").arg(formatCurrency(amt)).arg(from, to));
        m_transferFromInput->clear(); m_transferToInput->clear(); m_transferAmountInput->clear(); m_transferPinInput->clear();
        double newBal = 0.0;
        if (Account* acc = m_bank->searchAccount(from.toInt())) newBal = acc->getBalance();
        showTransactionMessage("Transfer", amt, from.toInt(), newBal);
    } else {
        showStatusMessage(m_bank->getLastError(), true);
    }
}

void MainWindow::onMyAccountsSearch() {
    QString nidStr = m_myAccountsNationalIdInput->text().trimmed();
    if (nidStr.isEmpty()) { showStatusMessage("Enter a National ID.", true); return; }
    QVector<Account> accs = m_bank->getAccountsByNationalId(nidStr);
    m_myAccountsTable->setRowCount(accs.size());
    for (int i = 0; i < accs.size(); i++) {
        m_myAccountsTable->setItem(i, 0, new QTableWidgetItem(formatId(accs[i].getAccountId())));
        m_myAccountsTable->setItem(i, 1, new QTableWidgetItem(accs[i].getName()));
        m_myAccountsTable->setItem(i, 2, new QTableWidgetItem(formatCurrency(accs[i].getBalance())));
    }
    showStatusMessage(QString("Found %1 account(s) for National ID %2.").arg(accs.size()).arg(nidStr));
}

void MainWindow::onCustomerGetLoan() {
    if(m_loanAccountCombo->currentIndex() < 0) return;
    int accId = m_loanAccountCombo->currentData().toInt();
    double amount = m_loanAmountInput->text().toDouble();
    int months = m_loanMonthsInput->text().toInt();
    QString pin = m_loanPinInput->text().trimmed();
    
    if(amount <= 0 || months <= 0 || pin.isEmpty()) {
        showStatusMessage("Please fill all fields.", true); return;
    }
    
    if(!m_bank->validatePin(accId, pin)) {
        showStatusMessage("Invalid PIN code.", true); return;
    }
    
    if(m_bank->requestLoan(accId, amount, months)) {
        showStatusMessage("Loan Approved & Deposited Successfully!");
        m_loanAmountInput->clear(); m_loanMonthsInput->clear(); m_loanPinInput->clear();
        refreshDashboard();
    } else {
        showStatusMessage(m_bank->getLastError(), true);
    }
}

void MainWindow::onLoanInputsChanged() {
    double principal = m_loanAmountInput->text().toDouble();
    int months = m_loanMonthsInput->text().toInt();
    if(principal <= 0 || months <= 0) {
        m_loanEmiLabel->setText(formatCurrency(0));
        m_loanTotalLabel->setText(formatCurrency(0));
        return;
    }
    double r = m_bank->getLoanInterestRate() / 12.0;
    double emi = (principal * r * qPow(1 + r, months)) / (qPow(1 + r, months) - 1);
    double total = emi * months;
    m_loanEmiLabel->setText(formatCurrency(emi));
    m_loanTotalLabel->setText(formatCurrency(total));
}

void MainWindow::onBuyAirtime() {
    QString phone = m_airtimePhoneInput->text().trimmed();
    QString amtStr = m_airtimeAmountInput->text().trimmed();
    QString pin = m_airtimePinInput->text().trimmed();
    QString provider = m_airtimeProviderCombo->currentText();
    
    if (phone.isEmpty() || amtStr.isEmpty() || pin.isEmpty()) {
        showStatusMessage("Please fill in all fields.", true);
        return;
    }
    
    if (phone.length() < 10) {
        showStatusMessage("Please enter a valid phone number.", true);
        return;
    }
    
    double amount = amtStr.toDouble();
    if (amount <= 0) {
        showStatusMessage("Please enter a valid amount.", true);
        return;
    }
    
    if (m_airtimeAccountCombo->count() == 0) {
        showStatusMessage("No accounts found. Please create an account first.", true);
        return;
    }
    
    int accountId = m_airtimeAccountCombo->currentData().toInt();
    
    if (!m_bank->validatePin(accountId, pin)) {
        showStatusMessage("Invalid PIN.", true);
        return;
    }
    
    if (QMessageBox::question(this, "Confirm Airtime Purchase",
            QString("Buy %1 airtime for %2 via %3?\nFrom account #%4")
                .arg(formatCurrency(amount)).arg(phone).arg(provider).arg(formatId(accountId)))
        != QMessageBox::Yes) return;
    
    if (m_bank->withdraw(accountId, amount)) {
        double newBal = 0.0;
        if (Account* acc = m_bank->searchAccount(accountId)) newBal = acc->getBalance();
        
        showStatusMessage(QString("Airtime of %1 sent to %2 successfully!").arg(formatCurrency(amount)).arg(phone));
        
        showTransactionMessage("Airtime Purchase", amount, accountId, newBal);
        
        m_airtimePhoneInput->clear();
        m_airtimeAmountInput->clear();
        m_airtimePinInput->clear();
        
        showAirtime();
    } else {
        showStatusMessage(m_bank->getLastError(), true);
    }
}