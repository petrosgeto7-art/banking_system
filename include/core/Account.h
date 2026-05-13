#ifndef ACCOUNT_H
#define ACCOUNT_H

#include <QString>

class Account {
private:
    int     m_accountId;
    QString m_name;
    double  m_balance;
    QString m_nationalId;
    QString m_pin;
    double  m_loanBalance;
    QString m_phoneNumber;
    QString m_atmCardNumber;
    bool    m_isFrozen;

public:
    Account();
    Account(int accountId, const QString& name, double balance, const QString& nationalId = "", const QString& pin = "0000");

    int     getAccountId() const;
    QString getName()      const;
    double  getBalance()   const;
    QString getNationalId()const;
    QString getPin()       const;

    void setAccountId(int id);
    void setName(const QString& name);
    void setBalance(double balance);
    void setNationalId(const QString& nid);
    void setPin(const QString& pin);
    
    double  getLoanBalance() const;
    QString getPhoneNumber() const;
    QString getAtmCardNumber() const;

    void setLoanBalance(double balance);
    void setPhoneNumber(const QString& phone);
    void setAtmCardNumber(const QString& card);
    
    bool isFrozen() const;
    void setFrozen(bool frozen);

    void deposit(double amount);
    bool withdraw(double amount);

    QString toString() const;
};

#endif
