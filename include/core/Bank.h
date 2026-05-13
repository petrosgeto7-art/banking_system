#ifndef BANK_H
#define BANK_H

#include "LinkedList.h"
#include "TransactionQueue.h"
#include "DatabaseManager.h"
#include <QString>
#include <QMap>

class Bank {
private:
    LinkedList       m_accountList;
    TransactionQueue m_transQueue;
    DatabaseManager* m_dbManager;
    int              m_nextAccountId;
    int              m_nextTransId;
    QString          m_lastError;
    QVector<Transaction> m_inMemoryTransactions;

public:
    Bank(DatabaseManager* dbManager);
    ~Bank();

    bool createAccount(const QString& name, double initialBalance, const QString& nationalId = "", const QString& pin = "0000");
    bool deleteAccount(int accountId);
    bool freezeAccount(int accountId, bool freeze);
    Account* searchAccount(int accountId);
    Account* searchAccountByName(const QString& name);
    double getBalance(int accountId);
    QVector<Account> getAllAccounts();
    QVector<Account> getAccountsByNationalId(const QString& nationalId);

    bool validatePin(int accountId, const QString& pin);
    bool updateAccountName(int accountId, const QString& newName);
    QVector<Account> getAllAccountsSorted(const QString& sortBy, bool ascending);

    bool deposit(int accountId, double amount);
    bool withdraw(int accountId, double amount, bool forceApprove = false);
    bool transfer(int fromAccountId, int toAccountId, double amount);
    
    bool requestLoan(int accountId, double principal, int months);
    bool payLoan(int accountId, double amount);
    bool issueAtmCard(int accountId);
    bool linkMobileBanking(int accountId, const QString& phoneNumber);

    struct PendingRequest {
        int id;
        int accountId;
        QString type;
        double amount;
        QDateTime timestamp;
    };
    QVector<PendingRequest> getPendingRequests() const { return m_pendingRequests; }
    bool approveRequest(int reqId);
    bool rejectRequest(int reqId);

    bool addUser(const User& user);
    bool removeUser(int userId);
    bool updateUser(const User& user);
    bool changePassword(const QString& username, const QString& newPassword);
    QVector<User> getUsers();

    bool submitReport(const QString& username, const QString& role, const QString& subject, const QString& message);
    QVector<Report> getAllReports();
    bool resolveReport(int reportId);

    void processTransactions();
    void loadFromDatabase();

    int getAccountCount() const;
    int getPendingTransactions() const;
    QString getLastError() const;
    DatabaseManager* getDbManager() const { return m_dbManager; }

    double getLoanInterestRate() const { return m_loanInterestRate; }
    void setLoanInterestRate(double rate) { m_loanInterestRate = rate; }
    double getExchangeRate(const QString& code) const { return m_exchangeRates.value(code, 1.0); }
    void setExchangeRate(const QString& code, double rate) { m_exchangeRates[code] = rate; }
    
    QVector<Transaction> m_recentTransactions;
    
    QVector<PendingRequest> m_pendingRequests;
    int m_nextRequestId;
    
    double m_loanInterestRate;
    QMap<QString, double> m_exchangeRates;
    
    QVector<Transaction> getRecentTransactions(int limit = 10);
    bool updateTransaction(const Transaction& transaction);
    bool updateTransactionFull(int transId, TransactionType newType, double newAmount, int newAccountId, int newTargetAccountId);
    QVector<Transaction> getAccountTransactions(int accountId);
};

#endif
