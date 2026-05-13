#ifndef DATABASE_MANAGER_H
#define DATABASE_MANAGER_H

#include "Account.h"
#include "Transaction.h"
#include "User.h"
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QVector>
#include <QString>
#include <QDateTime>

struct Report {
    int reportId;
    QString senderUsername;
    QString senderRole;
    QString subject;
    QString message;
    QString status;
    QDateTime createdAt;
};

class DatabaseManager {
private:
    QSqlDatabase m_db;
    bool         m_connected;

public:
    DatabaseManager();
    ~DatabaseManager();

    bool connect(const QString& host, int port,
                 const QString& dbName,
                 const QString& user, const QString& password);
    void disconnect();
    bool isConnected() const;
    QString lastError() const;

    bool createTables();
    bool createReportsTable();

    bool insertAccount(const Account& account);
    bool deleteAccount(int accountId);
    bool updateAccount(const Account& account);
    Account getAccount(int accountId);
    QVector<Account> getAllAccounts();
    bool accountExists(int accountId);
    int  getMaxAccountId();

    bool insertTransaction(const Transaction& transaction);
    QVector<Transaction> getTransactions(int accountId = -1);
    Transaction getTransaction(int transId);
    QVector<Transaction> getRecentTransactions(int limit = 10);
    int getMaxTransactionId();
    bool updateTransaction(const Transaction& transaction);

    bool createUsersTable();
    void seedDefaultUsers();
    User authenticateUser(const QString& username, const QString& password);
    QVector<User> getAllUsers();
    bool insertUser(const User& user);
    bool deleteUser(int userId);
    bool updateUser(const User& user);
    bool updateUserPassword(const QString& username, const QString& newPassword);
    bool userExists(const QString& username);

    bool insertReport(const Report& report);
    QVector<Report> getAllReports();
    bool updateReportStatus(int reportId, const QString& status);
};

#endif
