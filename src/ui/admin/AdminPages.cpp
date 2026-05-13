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

QWidget* MainWindow::createManageUsersPage() {
    QWidget* page = new QWidget();
    QVBoxLayout* lay = new QVBoxLayout(page);
    lay->setAlignment(Qt::AlignTop);
    QLabel* t = new QLabel("Manage Users"); t->setObjectName("pageTitle"); lay->addWidget(t);

    QFrame* form = new QFrame(); form->setStyleSheet("background:#1e293b; border-radius:12px; padding:20px;");
    QGridLayout* fl = new QGridLayout(form);
    int row = 0;

    fl->addWidget(new QLabel("First Name:"), row, 0);
    m_newFirstNameInput = new QLineEdit(); m_newFirstNameInput->setPlaceholderText("First name");
    fl->addWidget(m_newFirstNameInput, row++, 1);

    fl->addWidget(new QLabel("Last Name:"), row, 0);
    m_newLastNameInput = new QLineEdit(); m_newLastNameInput->setPlaceholderText("Last name");
    fl->addWidget(m_newLastNameInput, row++, 1);

    fl->addWidget(new QLabel("Age:"), row, 0);
    m_newAgeInput = new QLineEdit(); m_newAgeInput->setPlaceholderText("Age");
    m_newAgeInput->setValidator(new QIntValidator(1, 150, this));
    fl->addWidget(m_newAgeInput, row++, 1);

    fl->addWidget(new QLabel("Sex:"), row, 0);
    m_newSexCombo = new QComboBox(); m_newSexCombo->addItems({"Male", "Female"});
    fl->addWidget(m_newSexCombo, row++, 1);

    fl->addWidget(new QLabel("National ID:"), row, 0);
    m_newNationalIdInput = new QLineEdit(); m_newNationalIdInput->setPlaceholderText("National ID");
    fl->addWidget(m_newNationalIdInput, row++, 1);

    fl->addWidget(new QLabel("Username:"), row, 0);
    m_newUsernameInput = new QLineEdit(); m_newUsernameInput->setPlaceholderText("Username");
    fl->addWidget(m_newUsernameInput, row++, 1);

    fl->addWidget(new QLabel("Password:"), row, 0);
    m_newPasswordInput = new QLineEdit(); m_newPasswordInput->setPlaceholderText("Password");
    m_newPasswordInput->setEchoMode(QLineEdit::Password);
    fl->addWidget(m_newPasswordInput, row++, 1);

    fl->addWidget(new QLabel("Education Level:"), row, 0);
    m_newEducationCombo = new QComboBox();
    m_newEducationCombo->addItems({"None", "Certificate", "Diploma", "Degree", "Masters", "PhD"});
    fl->addWidget(m_newEducationCombo, row++, 1);

    fl->addWidget(new QLabel("Degree Name:"), row, 0);
    m_newDegreeInput = new QLineEdit(); m_newDegreeInput->setPlaceholderText("e.g. Computer Science");
    fl->addWidget(m_newDegreeInput, row++, 1);

    fl->addWidget(new QLabel("Role:"), row, 0);
    m_newUserRoleCombo = new QComboBox();
    fl->addWidget(m_newUserRoleCombo, row++, 1);

    fl->addWidget(new QLabel("Profile Picture:"), row, 0);
    QHBoxLayout* picRow = new QHBoxLayout();
    m_newProfilePicPath = new QLineEdit(); m_newProfilePicPath->setPlaceholderText("No file selected");
    m_newProfilePicPath->setReadOnly(true);
    picRow->addWidget(m_newProfilePicPath);
    QPushButton* browseBtn = new QPushButton("Browse");
    browseBtn->setObjectName("actionBtn");
    connect(browseBtn, &QPushButton::clicked, this, [this]() {
        QString path = QFileDialog::getOpenFileName(this, "Select Profile Picture", "",
            "Images (*.png *.jpg *.jpeg *.bmp)");
        if (!path.isEmpty()) {
            m_newProfilePicPath->setText(path);
        }
    });
    picRow->addWidget(browseBtn);

    QPushButton* cameraBtn = new QPushButton("Camera");
    cameraBtn->setObjectName("actionBtn");
    cameraBtn->setStyleSheet("background:#10b981; color:white; font-weight:bold; padding:10px; border-radius:8px;");
    connect(cameraBtn, &QPushButton::clicked, this, [this]() {
        QDialog* camDialog = new QDialog(this);
        camDialog->setWindowTitle("Capture Photo");
        camDialog->setFixedSize(500, 450);
        camDialog->setStyleSheet("background:#0f172a;");
        QVBoxLayout* camLay = new QVBoxLayout(camDialog);

        QVideoWidget* viewfinder = new QVideoWidget();
        viewfinder->setMinimumSize(460, 340);
        camLay->addWidget(viewfinder);

        QCamera* camera = new QCamera(camDialog);
        QMediaCaptureSession* session = new QMediaCaptureSession(camDialog);
        QImageCapture* capture = new QImageCapture(camDialog);
        session->setCamera(camera);
        session->setImageCapture(capture);
        session->setVideoOutput(viewfinder);
        camera->start();

        QPushButton* snapBtn = new QPushButton("Capture");
        snapBtn->setStyleSheet("background:#0284c7; color:white; padding:12px; border-radius:8px; font-weight:bold; font-size:14px;");
        camLay->addWidget(snapBtn);

        connect(snapBtn, &QPushButton::clicked, this, [capture]() {
            capture->captureToFile();
        });
        connect(capture, &QImageCapture::imageSaved, this, [this, camDialog, camera](int id, const QString& path) {
            Q_UNUSED(id);
            QString destDir = QApplication::applicationDirPath() + "/profiles";
            QDir().mkpath(destDir);
            QString destFile = destDir + "/" + QFileInfo(path).fileName();
            QFile::copy(path, destFile);
            m_newProfilePicPath->setText(destFile);
            camera->stop();
            camDialog->accept();
        });

        camDialog->exec();
    });
    picRow->addWidget(cameraBtn);
    QWidget* picWidget = new QWidget();
    picWidget->setLayout(picRow);
    fl->addWidget(picWidget, row++, 1);

    m_btnUpdateUser = new QPushButton("Register Employee"); m_btnUpdateUser->setObjectName("actionBtn");
    connect(m_btnUpdateUser, &QPushButton::clicked, this, [this]() {
        if (m_btnUpdateUser->text() == "Update Employee") {
            onAdminUpdateUser();
        } else {
            onAddUser();
        }
    });
    fl->addWidget(m_btnUpdateUser, row, 0, 1, 2);
    lay->addWidget(form);
    lay->addSpacing(10);

    m_usersTable = new QTableWidget(0, 7);
    m_usersTable->setHorizontalHeaderLabels({"ID", "Username", "Name", "Role", "Sex", "National ID", "Education"});
    m_usersTable->horizontalHeader()->setStretchLastSection(true);
    m_usersTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_usersTable->setEditTriggers(QTableWidget::NoEditTriggers);
    m_usersTable->setSelectionBehavior(QTableWidget::SelectRows);
    m_usersTable->setMinimumHeight(300);
    connect(m_usersTable, &QTableWidget::cellClicked, this, &MainWindow::onAdminSelectUser);
    lay->addWidget(m_usersTable);

    QPushButton* delBtn = new QPushButton("Delete Selected User"); delBtn->setObjectName("dangerBtn");
    connect(delBtn, &QPushButton::clicked, this, &MainWindow::onDeleteUser);
    lay->addWidget(delBtn);
    return page;
}

QWidget* MainWindow::createAdminSettingsPage() {
    QWidget* page = new QWidget();
    QVBoxLayout* lay = new QVBoxLayout(page);
    lay->setAlignment(Qt::AlignTop);
    lay->setSpacing(8);
    lay->setContentsMargins(10, 10, 10, 10);
    QLabel* t = new QLabel("System Settings (Admin Portal)"); t->setObjectName("pageTitle"); lay->addWidget(t);
    
    QFrame* freezeCard = new QFrame();
    freezeCard->setStyleSheet("background: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #1e293b, stop:1 #271c19); border-radius:12px; padding:20px; border: 1px solid #4c1d95;");
    QVBoxLayout* freezeLay = new QVBoxLayout(freezeCard);
    freezeLay->setSpacing(12);
    
    QLabel* freezeTitle = new QLabel("❄️ Account Freeze / Security Center");
    freezeTitle->setStyleSheet("font-size:18px; font-weight:bold; color:#fb7185;");
    freezeLay->addWidget(freezeTitle);
    
    QLabel* freezeDesc = new QLabel("Enter an Account ID below to immediately suspend or restore trading and transfer privileges for that account. Frozen accounts are strictly read-only and cannot process outgoing funds.");
    freezeDesc->setStyleSheet("color:#cbd5e1; font-size:14px; line-height: 1.4;");
    freezeDesc->setWordWrap(true);
    freezeLay->addWidget(freezeDesc);
    
    QHBoxLayout* fRow = new QHBoxLayout();
    fRow->setSpacing(15);
    
    m_adminFreezeIdInput = new QLineEdit(); 
    m_adminFreezeIdInput->setPlaceholderText("Enter Account ID e.g. 1004"); 
    m_adminFreezeIdInput->setFixedHeight(46);
    m_adminFreezeIdInput->setStyleSheet("font-size:15px; padding: 0px 15px; background:#0f172a; border:2px solid #334155; border-radius:8px; color:#f8fafc; font-weight:bold;");
    
    QPushButton* btnFreeze = new QPushButton("❄️ Freeze Account"); 
    btnFreeze->setFixedHeight(46);
    btnFreeze->setCursor(Qt::PointingHandCursor);
    btnFreeze->setStyleSheet("QPushButton { background: qlineargradient(x1:0,y1:0,x2:0,y2:1,stop:0 #ef4444,stop:1 #b91c1c); color:white; padding:0px 24px; border-radius:8px; font-weight:bold; font-size:14px; border: 1px solid #991b1b; } QPushButton:hover { background: #dc2626; }");
    
    QPushButton* btnUnfreeze = new QPushButton("☀️ Unfreeze Account"); 
    btnUnfreeze->setFixedHeight(46);
    btnUnfreeze->setCursor(Qt::PointingHandCursor);
    btnUnfreeze->setStyleSheet("QPushButton { background: qlineargradient(x1:0,y1:0,x2:0,y2:1,stop:0 #10b981,stop:1 #047857); color:white; padding:0px 24px; border-radius:8px; font-weight:bold; font-size:14px; border: 1px solid #065f46; } QPushButton:hover { background: #059669; }");
    
    connect(btnFreeze, &QPushButton::clicked, this, &MainWindow::onAdminFreezeAccount);
    connect(btnUnfreeze, &QPushButton::clicked, this, &MainWindow::onAdminUnfreezeAccount);
    
    fRow->addWidget(m_adminFreezeIdInput, 1);
    fRow->addWidget(btnFreeze);
    fRow->addWidget(btnUnfreeze);
    freezeLay->addLayout(fRow);
    lay->addWidget(freezeCard);
    
    QFrame* paramCard = new QFrame();
    paramCard->setStyleSheet("background:#1e293b; border-radius:10px; padding:12px;");
    QVBoxLayout* paramLay = new QVBoxLayout(paramCard);
    paramLay->setSpacing(6);
    QLabel* paramTitle = new QLabel("Financial Parameters");
    paramTitle->setStyleSheet("font-size:15px; font-weight:bold; color:#fbbf24;");
    paramLay->addWidget(paramTitle);
    
    QGridLayout* pGrid = new QGridLayout();
    pGrid->setSpacing(4);
    m_adminInterestRate = new QLineEdit(); m_adminInterestRate->setFixedHeight(40);
    m_adminCurrencyCombo = new QComboBox();
    m_adminCurrencyCombo->addItems({"USD", "EUR", "GBP", "SAR", "AED", "KES", "CNY", "JPY", "CHF", "CAD", "INR", "ZAR", "EGP", "TRY", "AUD"});
    m_adminExchangeRateInput = new QLineEdit(); m_adminExchangeRateInput->setFixedHeight(40);
    
    QLabel* rl1 = new QLabel("Loan Interest Rate (%):"); rl1->setStyleSheet("color:#94a3b8; font-size:12px;");
    QLabel* rl2 = new QLabel("Select Currency:"); rl2->setStyleSheet("color:#94a3b8; font-size:12px;");
    QLabel* rl3 = new QLabel("Buy Rate (ETB):"); rl3->setStyleSheet("color:#94a3b8; font-size:12px;");
    
    pGrid->addWidget(rl1, 0, 0); pGrid->addWidget(m_adminInterestRate, 0, 1);
    pGrid->addWidget(rl2, 1, 0); pGrid->addWidget(m_adminCurrencyCombo, 1, 1);
    pGrid->addWidget(rl3, 2, 0); pGrid->addWidget(m_adminExchangeRateInput, 2, 1);
    
    connect(m_adminCurrencyCombo, &QComboBox::currentTextChanged, this, [this](const QString& code) {
        m_adminExchangeRateInput->setText(QString::number(m_bank->getExchangeRate(code), 'f', 2));
    });
    paramLay->addLayout(pGrid);
    
    QPushButton* btnUpdateRates = new QPushButton("Update Parameters");
    btnUpdateRates->setFixedHeight(34);
    btnUpdateRates->setStyleSheet("background:#f59e0b; color:#1e293b; padding:6px; border-radius:6px; font-weight:bold; font-size:13px;");
    connect(btnUpdateRates, &QPushButton::clicked, this, &MainWindow::onAdminUpdateRates);
    paramLay->addWidget(btnUpdateRates);
    lay->addWidget(paramCard);
    
    lay->addStretch();
    return page;
}

QWidget* MainWindow::createExchangeRatesPage() {
    QWidget* page = new QWidget();
    QVBoxLayout* lay = new QVBoxLayout(page);
    QLabel* t = new QLabel("Live Currency Exchange Rates"); t->setObjectName("pageTitle"); lay->addWidget(t);
    QLabel* sub = new QLabel("Official bank exchange rates for currency conversion. All rates are quoted against Ethiopian Birr (ETB).");
    sub->setStyleSheet("color:#94a3b8; font-size:13px; margin-bottom:10px;"); sub->setWordWrap(true);
    lay->addWidget(sub);
    
    QFrame* card = new QFrame();
    card->setStyleSheet("background:#1e293b; border-radius:12px; padding:20px;");
    QVBoxLayout* cardLay = new QVBoxLayout(card);
    QLabel* cardTitle = new QLabel("Foreign Currency to ETB");
    cardTitle->setStyleSheet("font-size:18px; font-weight:bold; color:#38bdf8; margin-bottom:10px;");
    cardLay->addWidget(cardTitle);
    
    QTableWidget* table = new QTableWidget(15, 4);
    table->setHorizontalHeaderLabels(QStringList() << "Currency" << "Code" << "Buy Rate (ETB)" << "Sell Rate (ETB)");
    table->horizontalHeader()->setStretchLastSection(true);
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    
    if (m_currentUser.getRole() == UserRole::ADMIN) {
        table->setEditTriggers(QTableWidget::DoubleClicked | QTableWidget::SelectedClicked | QTableWidget::AnyKeyPressed);
    } else {
        table->setEditTriggers(QTableWidget::NoEditTriggers);
    }
    table->setSelectionBehavior(QTableWidget::SelectRows);
    
    QStringList names = QStringList() << "US Dollar" << "Euro" << "British Pound" << "Saudi Riyal" << "UAE Dirham" << "Kenyan Shilling" << "Chinese Yuan" << "Japanese Yen" << "Swiss Franc" << "Canadian Dollar" << "Indian Rupee" << "South African Rand" << "Egyptian Pound" << "Turkish Lira" << "Australian Dollar";
    QStringList codes = QStringList() << "USD" << "EUR" << "GBP" << "SAR" << "AED" << "KES" << "CNY" << "JPY" << "CHF" << "CAD" << "INR" << "ZAR" << "EGP" << "TRY" << "AUD";
    
    QFont rateFont("Consolas", 14, QFont::Bold);
    QColor buyColor(52, 211, 153);
    QColor sellColor(248, 113, 113);
    
    table->blockSignals(true);
    for (int i = 0; i < 15; ++i) {
        double buyRate = m_bank->getExchangeRate(codes[i]);
        double sellRate = buyRate * 1.02;
        
        QTableWidgetItem* nameItem = new QTableWidgetItem(names[i]);
        nameItem->setFlags(nameItem->flags() & ~Qt::ItemIsEditable);
        
        QTableWidgetItem* codeItem = new QTableWidgetItem(codes[i]);
        codeItem->setFlags(codeItem->flags() & ~Qt::ItemIsEditable);
        
        QTableWidgetItem* buyItem = new QTableWidgetItem(QString::number(buyRate, 'f', 2));
        buyItem->setFont(rateFont);
        buyItem->setForeground(buyColor);
        buyItem->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
        if (m_currentUser.getRole() != UserRole::ADMIN) {
            buyItem->setFlags(buyItem->flags() & ~Qt::ItemIsEditable);
        }
        
        QTableWidgetItem* sellItem = new QTableWidgetItem(QString::number(sellRate, 'f', 2));
        sellItem->setFont(rateFont);
        sellItem->setForeground(sellColor);
        sellItem->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
        sellItem->setFlags(sellItem->flags() & ~Qt::ItemIsEditable);
        
        table->setItem(i, 0, nameItem);
        table->setItem(i, 1, codeItem);
        table->setItem(i, 2, buyItem);
        table->setItem(i, 3, sellItem);
    }
    table->blockSignals(false);
    
    connect(table, &QTableWidget::cellChanged, this, [this, table](int row, int col) {
        if (col == 2) {
            QString code = table->item(row, 1)->text();
            bool ok;
            double newRate = table->item(row, col)->text().toDouble(&ok);
            if (ok && newRate > 0) {
                m_bank->setExchangeRate(code, newRate);
                double sellRate = newRate * 1.02;
                table->blockSignals(true);
                table->item(row, 3)->setText(QString::number(sellRate, 'f', 2));
                table->blockSignals(false);
                showStatusMessage(code + " exchange rate updated to " + QString::number(newRate, 'f', 2));
            } else {
                showStatusMessage("Invalid rate entered.", true);
                table->blockSignals(true);
                table->item(row, col)->setText(QString::number(m_bank->getExchangeRate(code), 'f', 2));
                table->blockSignals(false);
            }
        }
    });
    
    cardLay->addWidget(table);
    lay->addWidget(card);
    lay->addSpacing(15);
    
    QFrame* infoCard = new QFrame();
    infoCard->setStyleSheet("background:#1e293b; border-radius:12px; padding:20px;");
    QVBoxLayout* infoLay = new QVBoxLayout(infoCard);
    QLabel* infoTitle = new QLabel("Bank Information");
    infoTitle->setStyleSheet("font-size:18px; font-weight:bold; color:#fbbf24; margin-bottom:10px;");
    infoLay->addWidget(infoTitle);
    
    QGridLayout* infoGrid = new QGridLayout();
    auto addInfo = [&](int row, const QString& label, const QString& value) {
        QLabel* lbl = new QLabel(label); lbl->setStyleSheet("color:#94a3b8; font-size:14px;");
        QLabel* val = new QLabel(value); val->setStyleSheet("color:#f8fafc; font-weight:bold; font-size:14px;");
        infoGrid->addWidget(lbl, row, 0); infoGrid->addWidget(val, row, 1);
    };
    addInfo(0, "Bank Name:", "Simple Banking System (SBS)");
    addInfo(1, "SWIFT Code:", "SBSEETAA");
    addInfo(2, "Operating Hours:", "Mon-Fri 8:00 AM - 5:00 PM");
    addInfo(3, "Head Office:", "Addis Ababa, Ethiopia");
    addInfo(4, "Contact:", "+251-111-000-000");
    addInfo(5, "Minimum Balance:", "100.00 ETB");
    addInfo(6, "Loan Interest Rate:", QString("%1% per annum").arg(m_bank->getLoanInterestRate() * 100.0, 0, 'f', 2));
    addInfo(7, "Large Withdrawal Limit:", "100,000.00 ETB (Manager approval required above)");
    infoLay->addLayout(infoGrid);
    lay->addWidget(infoCard);
    
    lay->addStretch();
    return page;
}

void MainWindow::onAddUser() {
    QString firstName = m_newFirstNameInput->text().trimmed();
    QString lastName = m_newLastNameInput->text().trimmed();
    int age = m_newAgeInput->text().toInt();
    QString sex = m_newSexCombo->currentText();
    QString nid = m_newNationalIdInput->text().trimmed();
    QString username = m_newUsernameInput->text().trimmed();
    QString password = m_newPasswordInput->text();
    QString edu = m_newEducationCombo->currentText();
    QString degree = m_newDegreeInput->text().trimmed();
    QString roleStr = m_newUserRoleCombo->currentText();
    QString picPath = m_newProfilePicPath->text().trimmed();

    if (firstName.isEmpty() || lastName.isEmpty() || username.isEmpty() || password.isEmpty() || nid.isEmpty()) {
        showStatusMessage("Please fill all required fields.", true);
        return;
    }

    UserRole role = User::stringToRole(roleStr);

    if (m_currentUser.getRole() != UserRole::ADMIN && m_currentUser.getRole() >= role) {
        showStatusMessage("You cannot create a user with a role equal or higher than your own.", true);
        return;
    }

    User newUser(0, username, password, firstName, lastName, age, sex, nid, picPath, edu, degree, role);

    if (m_bank->addUser(newUser)) {
        showStatusMessage(QString("User '%1' registered successfully as %2.").arg(username).arg(roleStr));
        m_newFirstNameInput->clear(); m_newLastNameInput->clear();
        m_newAgeInput->clear(); m_newNationalIdInput->clear();
        m_newUsernameInput->clear(); m_newPasswordInput->clear();
        m_newDegreeInput->clear(); m_newProfilePicPath->clear();
        refreshUsersTable();
    } else {
        showStatusMessage(m_bank->getLastError(), true);
    }
}

void MainWindow::onDeleteUser() {
    int row = m_usersTable->currentRow();
    if (row < 0) { showStatusMessage("Select a user to delete.", true); return; }
    
    int id = m_usersTable->item(row, 0)->text().toInt();
    QString username = m_usersTable->item(row, 1)->text();
    UserRole targetRole = User::stringToRole(m_usersTable->item(row, 3)->text());
    
    if (id == m_currentUser.getUserId() || username == "admin") {
        showStatusMessage("Cannot delete current user or default admin.", true);
        return;
    }
    
    if (m_currentUser.getRole() != UserRole::ADMIN && m_currentUser.getRole() >= targetRole) {
        showStatusMessage("You do not have permission to delete this user.", true);
        return;
    }
    
    if (QMessageBox::question(this, "Confirm", QString("Delete user '%1'?").arg(username)) == QMessageBox::Yes) {
        if (m_bank->removeUser(id)) {
            showStatusMessage(QString("User '%1' deleted.").arg(username));
            refreshUsersTable();
        } else {
            showStatusMessage(m_bank->getLastError(), true);
        }
    }
}

void MainWindow::refreshUsersTable() {
    QVector<User> users = m_bank->getUsers();
    m_usersTable->setRowCount(users.size());
    for (int i = 0; i < users.size(); i++) {
        m_usersTable->setItem(i, 0, new QTableWidgetItem(QString::number(users[i].getUserId())));
        m_usersTable->setItem(i, 1, new QTableWidgetItem(users[i].getUsername()));
        m_usersTable->setItem(i, 2, new QTableWidgetItem(users[i].getFullName()));
        m_usersTable->setItem(i, 3, new QTableWidgetItem(users[i].roleString()));
        m_usersTable->setItem(i, 4, new QTableWidgetItem(users[i].getSex()));
        m_usersTable->setItem(i, 5, new QTableWidgetItem(users[i].getNationalId()));
        m_usersTable->setItem(i, 6, new QTableWidgetItem(users[i].getEducationLevel()));
    }
}

void MainWindow::onAdminSelectUser(int row, int col) {
    if (row < 0) return;
    m_newUsernameInput->setText(m_usersTable->item(row, 1)->text());
    m_newUsernameInput->setReadOnly(true);
    m_newFirstNameInput->setText(m_usersTable->item(row, 2)->text());
    m_newLastNameInput->clear();
    m_newUserRoleCombo->setCurrentText(m_usersTable->item(row, 3)->text());
    
    m_btnUpdateUser->setText("Update Employee");
}

void MainWindow::onAdminUpdateUser() {
    QString un = m_newUsernameInput->text().trimmed();
    QString fn = m_newFirstNameInput->text().trimmed();
    QString ln = m_newLastNameInput->text().trimmed();
    QString pw = m_newPasswordInput->text().trimmed();
    QString roleStr = m_newUserRoleCombo->currentText();
    
    if (un.isEmpty() || fn.isEmpty()) {
        showStatusMessage("Please select a user and fill out fields.", true);
        return;
    }
    
    QVector<User> users = m_bank->getUsers();
    User target;
    bool found = false;
    for (const auto& u : users) {
        if (u.getUsername() == un) {
            target = u;
            found = true;
            break;
        }
    }
    
    if (!found) {
        showStatusMessage("User not found.", true);
        return;
    }
    
    UserRole newRole = UserRole::CUSTOMER;
    if (roleStr == "Admin") newRole = UserRole::ADMIN;
    else if (roleStr == "Manager") newRole = UserRole::MANAGER;
    else if (roleStr == "Accountant") newRole = UserRole::ACCOUNTANT;
    
    if (m_currentUser.getRole() != UserRole::ADMIN) {
        if (m_currentUser.getRole() >= target.getRole() || m_currentUser.getRole() >= newRole) {
            showStatusMessage("You do not have permission to modify this user to this role.", true);
            return;
        }
    }
    
    target.setFirstName(fn);
    target.setLastName(ln);
    target.setFullName(fn + " " + ln);
    target.setRole(newRole);
    
    if (m_bank->updateUser(target)) {
        if (!pw.isEmpty()) m_bank->changePassword(un, pw);
        showStatusMessage("User updated successfully.");
        m_newUsernameInput->clear();
        m_newUsernameInput->setReadOnly(false);
        m_newFirstNameInput->clear();
        m_newLastNameInput->clear();
        m_newPasswordInput->clear();
        m_btnUpdateUser->setText("Register Employee");
        refreshUsersTable();
    } else {
        showStatusMessage("Failed to update user.", true);
    }
}

void MainWindow::onAdminFreezeAccount() {
    int id = m_adminFreezeIdInput->text().toInt();
    if (m_bank->freezeAccount(id, true)) {
        showStatusMessage("Account #" + QString::number(id) + " successfully frozen.");
    } else {
        showStatusMessage(m_bank->getLastError(), true);
    }
}

void MainWindow::onAdminUnfreezeAccount() {
    int id = m_adminFreezeIdInput->text().toInt();
    if (m_bank->freezeAccount(id, false)) {
        showStatusMessage("Account #" + QString::number(id) + " successfully unfrozen.");
    } else {
        showStatusMessage(m_bank->getLastError(), true);
    }
}

void MainWindow::onAdminUpdateRates() {
    bool ok1, ok2;
    double interest = m_adminInterestRate->text().toDouble(&ok1);
    double rate = m_adminExchangeRateInput->text().toDouble(&ok2);
    QString currency = m_adminCurrencyCombo->currentText();
    
    if (ok1 && ok2) {
        m_bank->setLoanInterestRate(interest / 100.0);
        m_bank->setExchangeRate(currency, rate);
        
        QWidget* oldEx = m_stackedWidget->widget(15);
        QWidget* oldLoan = m_stackedWidget->widget(13);
        
        m_stackedWidget->removeWidget(oldEx);
        m_stackedWidget->removeWidget(oldLoan);
        
        QScrollArea* s1 = new QScrollArea();
        s1->setWidget(createGetLoanPage());
        s1->setWidgetResizable(true);
        s1->setFrameShape(QFrame::NoFrame);
        
        QScrollArea* s2 = new QScrollArea();
        s2->setWidget(createExchangeRatesPage());
        s2->setWidgetResizable(true);
        s2->setFrameShape(QFrame::NoFrame);

        m_stackedWidget->insertWidget(13, s1);
        m_stackedWidget->insertWidget(15, s2);
        
        showStatusMessage("Financial parameters updated successfully!");
    } else {
        showStatusMessage("Invalid input format for rates.", true);
    }
}

void MainWindow::onCurrencyChanged(const QString& currency) {
    if (currency == "ETB") {
        m_currencySymbol = "ETB";
        m_exchangeRate = 1.0;
    } else {
        m_currencySymbol = currency;
        double bankRate = m_bank->getExchangeRate(currency);
        m_exchangeRate = (bankRate > 0) ? (1.0 / bankRate) : 1.0;
    }
    
    refreshDashboard();
    refreshAccountTable();
    if (m_stackedWidget->currentIndex() == 5) showMyAccounts();
    if (m_stackedWidget->currentIndex() == 9) onViewHistory();
    if (m_stackedWidget->currentIndex() == 11) onDetailRefresh();
}

QWidget* MainWindow::createWorkerPaymentPage() {
    QWidget* page = new QWidget();
    QVBoxLayout* lay = new QVBoxLayout(page);
    QLabel* t = new QLabel("Worker Salary Payments"); t->setObjectName("pageTitle"); lay->addWidget(t);

    QLabel* desc = new QLabel("Select a Manager or Accountant from the list below to process their monthly salary payment.");
    desc->setStyleSheet("color:#94a3b8; font-size:14px; margin-bottom:10px;");
    lay->addWidget(desc);

    m_workerTable = new QTableWidget(0, 4);
    m_workerTable->setHorizontalHeaderLabels({"User ID", "Full Name", "Role", "National ID"});
    m_workerTable->horizontalHeader()->setStretchLastSection(true);
    m_workerTable->setEditTriggers(QTableWidget::NoEditTriggers);
    m_workerTable->setSelectionBehavior(QTableWidget::SelectRows);
    m_workerTable->setStyleSheet("background:#1e293b; color:#f8fafc; border:1px solid #334155;");
    lay->addWidget(m_workerTable);

    QFrame* payFrame = new QFrame();
    payFrame->setStyleSheet("background:#1e293b; border-radius:12px; padding:20px; margin-top:15px;");
    QHBoxLayout* payLay = new QHBoxLayout(payFrame);
    
    payLay->addWidget(new QLabel("Salary Amount:"));
    m_workerSalaryInput = new QLineEdit();
    m_workerSalaryInput->setPlaceholderText("Enter amount to pay");
    m_workerSalaryInput->setValidator(new QDoubleValidator(0, 1000000, 2, this));
    payLay->addWidget(m_workerSalaryInput);

    QPushButton* payBtn = new QPushButton("Process Payment");
    payBtn->setObjectName("actionBtn");
    connect(payBtn, &QPushButton::clicked, this, &MainWindow::onProcessWorkerPayment);
    payLay->addWidget(payBtn);
    
    lay->addWidget(payFrame);
    lay->addStretch();
    return page;
}

QString MainWindow::formatCurrency(double amount) {
    return QString("%1 %2").arg(amount * m_exchangeRate, 0, 'f', 2).arg(m_currencySymbol);
}