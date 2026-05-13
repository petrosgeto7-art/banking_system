#ifndef LOGINDIALOG_H
#define LOGINDIALOG_H

#include <QDialog>
#include <QLineEdit>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFrame>
#include <QPaintEvent>
#include <QStackedWidget>
#include <QComboBox>
#include "User.h"
#include "DatabaseManager.h"

class LoginDialog : public QDialog {
    Q_OBJECT

public:
    LoginDialog(DatabaseManager* dbManager, QWidget* parent = nullptr);
    User getLoggedInUser() const;

protected:
    void paintEvent(QPaintEvent* event) override;

private slots:
    void onLogin();
    void onShowRegister();
    void onShowLogin();
    void onRegister();

private:
    DatabaseManager* m_dbManager;
    QLineEdit*       m_usernameInput;
    QLineEdit*       m_passwordInput;
    QComboBox*       m_roleCombo;
    QLabel*          m_errorLabel;

    QStackedWidget*  m_stackedWidget;
    QLineEdit*       m_regFirstNameInput;
    QLineEdit*       m_regLastNameInput;
    QLineEdit*       m_regNatIdInput;
    QLineEdit*       m_regPasswordInput;
    QComboBox*       m_regSexCombo;
    QLineEdit*       m_regAgeInput;
    QLabel*          m_regErrorLabel;

    User             m_loggedInUser;
    bool tryLoginInMemory(const QString& username, const QString& password);
};

#endif
