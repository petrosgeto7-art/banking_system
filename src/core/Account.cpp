#include "Account.h"

Account::Account()
    : m_accountId(0), m_name(""), m_balance(0.0), m_nationalId(""), m_pin("0000"),
      m_loanBalance(0.0), m_phoneNumber(""), m_atmCardNumber(""), m_isFrozen(false)
{
}

Account::Account(int accountId, const QString& name, double balance, const QString& nationalId, const QString& pin)
    : m_accountId(accountId), m_name(name), m_balance(balance), m_nationalId(nationalId), m_pin(pin),
      m_loanBalance(0.0), m_phoneNumber(""), m_atmCardNumber(""), m_isFrozen(false)
{
}

int Account::getAccountId() const {
    return m_accountId;
}

QString Account::getName() const {
    return m_name;
}

double Account::getBalance() const {
    return m_balance;
}

QString Account::getNationalId() const {
    return m_nationalId;
}

QString Account::getPin() const {
    return m_pin;
}

void Account::setAccountId(int id) {
    m_accountId = id;
}

void Account::setName(const QString& name) {
    m_name = name;
}

void Account::setBalance(double balance) {
    m_balance = balance;
}

void Account::setNationalId(const QString& nid) {
    m_nationalId = nid;
}

void Account::setPin(const QString& pin) {
    m_pin = pin;
}

double Account::getLoanBalance() const {
    return m_loanBalance;
}

QString Account::getPhoneNumber() const {
    return m_phoneNumber;
}

QString Account::getAtmCardNumber() const {
    return m_atmCardNumber;
}

bool Account::isFrozen() const {
    return m_isFrozen;
}

void Account::setFrozen(bool frozen) {
    m_isFrozen = frozen;
}

void Account::setLoanBalance(double balance) {
    m_loanBalance = balance;
}

void Account::setPhoneNumber(const QString& phone) {
    m_phoneNumber = phone;
}

void Account::setAtmCardNumber(const QString& card) {
    m_atmCardNumber = card;
}

void Account::deposit(double amount) {
    if (amount > 0) {
        m_balance += amount;
    }
}

bool Account::withdraw(double amount) {
    if (amount > 0 && m_balance >= amount) {
        m_balance -= amount;
        return true;
    }
    return false;
}

QString Account::toString() const {
    return QString("Account[ID: %1, Name: %2, Balance: $%3]")
        .arg(m_accountId)
        .arg(m_name)
        .arg(m_balance, 0, 'f', 2);
}
