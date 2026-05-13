#include "LoginDialog.h"
#include <QApplication>
#include <QScreen>
#include <QPainter>
#include <QPainterPath>
#include <QIntValidator>

LoginDialog::LoginDialog(DatabaseManager* dbManager, QWidget* parent)
    : QDialog(parent), m_dbManager(dbManager)
{
    setWindowTitle("Banking System - Login");
    setWindowFlags(Qt::Dialog | Qt::FramelessWindowHint);
    setAttribute(Qt::WA_TranslucentBackground);
    setFixedSize(460, 800);

    if (QScreen* screen = QApplication::primaryScreen()) {
        QRect sg = screen->availableGeometry();
        move(sg.center() - rect().center());
    }

    QWidget* card = new QWidget(this);
    card->setGeometry(0, 0, 460, 800);
    card->setStyleSheet(
        "QWidget#loginCard {"
        "  background: qlineargradient(x1:0,y1:0,x2:0,y2:1,"
        "      stop:0 #1a2540, stop:1 #0f172a);"
        "  border-radius: 20px;"
        "  border: 1px solid rgba(56,189,248,0.18);"
        "}"
    );
    card->setObjectName("loginCard");

    QPushButton* closeBtn = new QPushButton("✕", card);
    closeBtn->setGeometry(410, 15, 30, 30);
    closeBtn->setStyleSheet("QPushButton { background: transparent; color: #94a3b8; font-size: 18px; border: none; border-radius: 15px; } QPushButton:hover { color: #f87171; background: rgba(248, 113, 113, 0.1); }");
    closeBtn->setCursor(Qt::PointingHandCursor);
    connect(closeBtn, &QPushButton::clicked, this, &QDialog::reject);

    QVBoxLayout* root = new QVBoxLayout(card);
    root->setContentsMargins(40, 36, 40, 32);
    root->setSpacing(0);

    QLabel* iconLbl = new QLabel("\xF0\x9F\x8F\xA6");
    iconLbl->setAlignment(Qt::AlignCenter);
    iconLbl->setStyleSheet("font-size: 44px; background: transparent;");
    root->addWidget(iconLbl);
    root->addSpacing(10);

    QLabel* titleLbl = new QLabel("Simple Banking System");
    titleLbl->setAlignment(Qt::AlignCenter);
    titleLbl->setStyleSheet(
        "font-size: 22px; font-weight: 800;"
        "color: #f8fafc; background: transparent; letter-spacing: 0.5px;"
    );
    root->addWidget(titleLbl);
    root->addSpacing(4);

    QLabel* subLbl = new QLabel("Sign in to your account");
    subLbl->setAlignment(Qt::AlignCenter);
    subLbl->setStyleSheet("font-size: 13px; color: #94a3b8; background: transparent;");
    root->addWidget(subLbl);
    root->addSpacing(28);

    QFrame* formBox = new QFrame();
    formBox->setStyleSheet(
        "QFrame {"
        "  background: rgba(30,41,59,0.85);"
        "  border-radius: 16px;"
        "  border: 1px solid rgba(51,65,85,0.8);"
        "}"
    );
    QVBoxLayout* fl = new QVBoxLayout(formBox);
    fl->setContentsMargins(24, 24, 24, 24);
    fl->setSpacing(6);

    auto makeLabel = [](const QString& text) -> QLabel* {
        QLabel* l = new QLabel(text);
        l->setStyleSheet(
            "font-size: 12px; font-weight: 700; color: #cbd5e1;"
            "background: transparent; border: none; letter-spacing: 0.5px;"
        );
        return l;
    };

    auto makeInput = [](const QString& placeholder) -> QLineEdit* {
        QLineEdit* e = new QLineEdit();
        e->setPlaceholderText(placeholder);
        e->setFixedHeight(46);
        e->setStyleSheet(
            "QLineEdit {"
            "  padding: 0 14px;"
            "  border: 2px solid #334155;"
            "  border-radius: 10px;"
            "  font-size: 14px;"
            "  background: #0f172a;"
            "  color: #f8fafc;"
            "}"
            "QLineEdit:focus { border-color: #38bdf8; }"
        );
        return e;
    };

    fl->addWidget(makeLabel("Select Role"));
    m_roleCombo = new QComboBox();
    m_roleCombo->addItems({"Admin", "Manager", "Accountant", "Customer"});
    m_roleCombo->setFixedHeight(46);
    m_roleCombo->setStyleSheet(
        "QComboBox {"
        "  padding: 0 14px;"
        "  border: 2px solid #334155;"
        "  border-radius: 10px;"
        "  font-size: 14px;"
        "  background: #0f172a;"
        "  color: #f8fafc;"
        "}"
        "QComboBox:focus { border-color: #38bdf8; }"
        "QComboBox::drop-down { border: none; width: 30px; }"
        "QComboBox::down-arrow { image: none; border: none; }"
        "QComboBox QAbstractItemView {"
        "  background: #1e293b;"
        "  color: #f8fafc;"
        "  selection-background-color: #38bdf8;"
        "  border: 1px solid #334155;"
        "}"
    );
    fl->addWidget(m_roleCombo);
    fl->addSpacing(14);

    fl->addWidget(makeLabel("Username or National ID"));
    m_usernameInput = makeInput("Enter username or ID");
    fl->addWidget(m_usernameInput);
    fl->addSpacing(14);

    fl->addWidget(makeLabel("Password"));
    QHBoxLayout* passRow = new QHBoxLayout();
    passRow->setSpacing(8);
    passRow->setContentsMargins(0, 0, 0, 0);
    m_passwordInput = makeInput("Enter your password");
    m_passwordInput->setEchoMode(QLineEdit::Password);
    passRow->addWidget(m_passwordInput, 1);

    QPushButton* visBtn = new QPushButton("Show");
    visBtn->setFixedSize(58, 46);
    visBtn->setCursor(Qt::PointingHandCursor);
    visBtn->setStyleSheet(
        "QPushButton {"
        "  background: #1e293b; color: #94a3b8; border: 2px solid #334155;"
        "  border-radius: 10px; font-size: 11px; font-weight: 600;"
        "}"
        "QPushButton:hover { background: #0f172a; color: #38bdf8; border-color: #38bdf8; }"
    );
    connect(visBtn, &QPushButton::clicked, this, [this, visBtn]() {
        if (m_passwordInput->echoMode() == QLineEdit::Password) {
            m_passwordInput->setEchoMode(QLineEdit::Normal);
            visBtn->setText("Hide");
        } else {
            m_passwordInput->setEchoMode(QLineEdit::Password);
            visBtn->setText("Show");
        }
    });
    passRow->addWidget(visBtn, 0);
    fl->addLayout(passRow);
    fl->addSpacing(14);

    m_errorLabel = new QLabel("");
    m_errorLabel->setAlignment(Qt::AlignCenter);
    m_errorLabel->setFixedHeight(20);
    m_errorLabel->setStyleSheet(
        "font-size: 12px; font-weight: 600; color: #f87171;"
        "background: transparent; border: none;"
    );
    fl->addWidget(m_errorLabel);
    fl->addSpacing(6);

    QPushButton* loginBtn = new QPushButton("Sign In");
    loginBtn->setFixedHeight(48);
    loginBtn->setCursor(Qt::PointingHandCursor);
    loginBtn->setStyleSheet(
        "QPushButton {"
        "  background: qlineargradient(x1:0,y1:0,x2:1,y2:0,"
        "      stop:0 #0284c7, stop:1 #0ea5e9);"
        "  color: #ffffff; border: none; border-radius: 10px;"
        "  font-size: 15px; font-weight: 700; letter-spacing: 0.5px;"
        "}"
        "QPushButton:hover {"
        "  background: qlineargradient(x1:0,y1:0,x2:1,y2:0,"
        "      stop:0 #0369a1, stop:1 #0284c7);"
        "}"
        "QPushButton:pressed { background: #075985; }"
    );
    connect(loginBtn, &QPushButton::clicked, this, &LoginDialog::onLogin);
    connect(m_usernameInput, &QLineEdit::returnPressed, this, &LoginDialog::onLogin);
    connect(m_passwordInput, &QLineEdit::returnPressed, this, &LoginDialog::onLogin);
    fl->addWidget(loginBtn);

    QPushButton* showRegBtn = new QPushButton("New Customer? Register here");
    showRegBtn->setStyleSheet("QPushButton { background: transparent; color: #38bdf8; border: none; font-size: 13px; margin-top: 5px; } QPushButton:hover { text-decoration: underline; }");
    showRegBtn->setCursor(Qt::PointingHandCursor);
    connect(showRegBtn, &QPushButton::clicked, this, &LoginDialog::onShowRegister);
    fl->addWidget(showRegBtn);

    m_stackedWidget = new QStackedWidget();
    m_stackedWidget->addWidget(formBox);

    QFrame* regBox = new QFrame();
    regBox->setStyleSheet(formBox->styleSheet());
    QVBoxLayout* rl = new QVBoxLayout(regBox);
    rl->setContentsMargins(24, 24, 24, 24);
    rl->setSpacing(4);

    rl->addWidget(makeLabel("First Name"));
    m_regFirstNameInput = makeInput("Enter first name");
    rl->addWidget(m_regFirstNameInput);
    rl->addSpacing(4);

    rl->addWidget(makeLabel("Last Name"));
    m_regLastNameInput = makeInput("Enter last name");
    rl->addWidget(m_regLastNameInput);
    rl->addSpacing(4);

    QHBoxLayout* ageSexRow = new QHBoxLayout();
    QVBoxLayout* ageCol = new QVBoxLayout();
    ageCol->addWidget(makeLabel("Age"));
    m_regAgeInput = makeInput("Age");
    m_regAgeInput->setValidator(new QIntValidator(1, 150, this));
    ageCol->addWidget(m_regAgeInput);
    ageSexRow->addLayout(ageCol);

    QVBoxLayout* sexCol = new QVBoxLayout();
    sexCol->addWidget(makeLabel("Sex"));
    m_regSexCombo = new QComboBox();
    m_regSexCombo->addItems({"Male", "Female"});
    m_regSexCombo->setFixedHeight(46);
    m_regSexCombo->setStyleSheet(m_roleCombo->styleSheet());
    sexCol->addWidget(m_regSexCombo);
    ageSexRow->addLayout(sexCol);
    rl->addLayout(ageSexRow);
    rl->addSpacing(4);

    rl->addWidget(makeLabel("National ID (also your username)"));
    m_regNatIdInput = makeInput("Enter National ID");
    rl->addWidget(m_regNatIdInput);
    rl->addSpacing(4);

    rl->addWidget(makeLabel("Password"));
    m_regPasswordInput = makeInput("Create Password");
    m_regPasswordInput->setEchoMode(QLineEdit::Password);
    rl->addWidget(m_regPasswordInput);
    rl->addSpacing(4);

    m_regErrorLabel = new QLabel("");
    m_regErrorLabel->setAlignment(Qt::AlignCenter);
    m_regErrorLabel->setFixedHeight(20);
    m_regErrorLabel->setStyleSheet(m_errorLabel->styleSheet());
    rl->addWidget(m_regErrorLabel);
    rl->addSpacing(4);

    QPushButton* regBtn = new QPushButton("Register");
    regBtn->setFixedHeight(48);
    regBtn->setCursor(Qt::PointingHandCursor);
    regBtn->setStyleSheet(loginBtn->styleSheet());
    connect(regBtn, &QPushButton::clicked, this, &LoginDialog::onRegister);
    rl->addWidget(regBtn);

    QPushButton* backToLoginBtn = new QPushButton("Back to Login");
    backToLoginBtn->setStyleSheet("QPushButton { background: transparent; color: #94a3b8; border: none; font-size: 13px; margin-top: 5px; } QPushButton:hover { color: #f8fafc; text-decoration: underline; }");
    backToLoginBtn->setCursor(Qt::PointingHandCursor);
    connect(backToLoginBtn, &QPushButton::clicked, this, &LoginDialog::onShowLogin);
    rl->addWidget(backToLoginBtn);

    m_stackedWidget->addWidget(regBox);
    root->addWidget(m_stackedWidget);
    root->addStretch();
}

void LoginDialog::paintEvent(QPaintEvent* event) {
    Q_UNUSED(event);
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);
    for (int i = 0; i < 8; ++i) {
        QColor glow(56, 189, 248, 6 - i);
        p.setPen(QPen(glow, 1));
        QPainterPath path;
        path.addRoundedRect(i, i, width() - 2*i, height() - 2*i, 22 - i, 22 - i);
        p.drawPath(path);
    }
}

void LoginDialog::onLogin() {
    QString username = m_usernameInput->text().trimmed();
    QString password = m_passwordInput->text();

    if (username.isEmpty() || password.isEmpty()) {
        m_errorLabel->setText("Please enter username and password.");
        return;
    }

    if (m_dbManager && m_dbManager->isConnected()) {
        User user = m_dbManager->authenticateUser(username, password);
        if (user.getUserId() > 0) {
            m_loggedInUser = user;
            accept();
            return;
        }
    }

    if (tryLoginInMemory(username, password)) {
        accept();
        return;
    }

    m_errorLabel->setStyleSheet("font-size: 12px; font-weight: 600; color: #f87171; background: transparent; border: none;");
    m_errorLabel->setText("Invalid credentials.");
    m_passwordInput->clear();
    m_passwordInput->setFocus();
}

void LoginDialog::onShowRegister() {
    m_stackedWidget->setCurrentIndex(1);
}

void LoginDialog::onShowLogin() {
    m_stackedWidget->setCurrentIndex(0);
}

void LoginDialog::onRegister() {
    QString firstName = m_regFirstNameInput->text().trimmed();
    QString lastName = m_regLastNameInput->text().trimmed();
    QString nid = m_regNatIdInput->text().trimmed();
    QString pass = m_regPasswordInput->text();
    int age = m_regAgeInput->text().toInt();
    QString sex = m_regSexCombo->currentText();

    if (firstName.isEmpty() || lastName.isEmpty() || nid.isEmpty() || pass.isEmpty() || age <= 0) {
        m_regErrorLabel->setText("All fields are required.");
        return;
    }

    User newUser(0, nid, pass, firstName, lastName, age, sex, nid, "", "", "", UserRole::CUSTOMER);
    if (m_dbManager && m_dbManager->isConnected()) {
        if (m_dbManager->userExists(nid)) {
            m_regErrorLabel->setText("National ID already registered.");
            return;
        }
        if (m_dbManager->insertUser(newUser)) {
            m_regFirstNameInput->clear();
            m_regLastNameInput->clear();
            m_regNatIdInput->clear();
            m_regPasswordInput->clear();
            m_regAgeInput->clear();
            m_regErrorLabel->clear();
            m_stackedWidget->setCurrentIndex(0);
            m_usernameInput->setText(nid);
            m_passwordInput->clear();
            m_roleCombo->setCurrentText("Customer");
            m_errorLabel->setStyleSheet("font-size: 12px; font-weight: 600; color: #10b981; background: transparent; border: none;");
            m_errorLabel->setText("Registration successful. Please log in.");
        } else {
            m_regErrorLabel->setText("Registration failed.");
        }
    } else {
        m_regErrorLabel->setText("Database not connected.");
    }
}

bool LoginDialog::tryLoginInMemory(const QString& username, const QString& password) {
    if (username == "admin" && password == "admin123") {
        m_loggedInUser = User(0, "admin", "admin123", "System", "Administrator",
                              35, "Male", "ADM-0001", "", "Degree", "Information Technology", UserRole::ADMIN);
        return true;
    }
    return false;
}

User LoginDialog::getLoggedInUser() const {
    return m_loggedInUser;
}
