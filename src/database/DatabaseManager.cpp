#include "DatabaseManager.h"
#include <QSqlRecord>
#include <QDebug>

DatabaseManager::DatabaseManager()
    : m_connected(false)
{
}

DatabaseManager::~DatabaseManager() {
    disconnect();
}

bool DatabaseManager::connect(const QString& host, int port,
                              const QString& dbName,
                              const QString& user, const QString& password)
{
    if (QSqlDatabase::isDriverAvailable("QMYSQL")) {
        m_db = QSqlDatabase::addDatabase("QMYSQL");
        m_db.setHostName(host);
        m_db.setPort(port);
        m_db.setDatabaseName(dbName);
        m_db.setUserName(user);
        m_db.setPassword(password);
    } 
    else if (QSqlDatabase::isDriverAvailable("QODBC")) {
        m_db = QSqlDatabase::addDatabase("QODBC");
        QString dsn = QString("DRIVER={MySQL ODBC 9.7 Unicode Driver};SERVER=%1;PORT=%2;DATABASE=%3;UID=%4;PWD=%5;")
                      .arg(host).arg(port).arg(dbName).arg(user).arg(password);
        m_db.setDatabaseName(dsn);
    } 
    else {
        qDebug() << "CRITICAL: Neither QMYSQL nor QODBC drivers are available in your Qt installation!";
        m_connected = false;
        return false;
    }

    if (!m_db.open()) {
        qDebug() << "Database connection failed:" << m_db.lastError().text();
        m_connected = false;
        return false;
    }

    m_connected = true;
    qDebug() << "Database connected successfully to" << dbName;

    createTables();
    createUsersTable();

    return true;
}

void DatabaseManager::disconnect() {
    if (m_db.isOpen()) {
        m_db.close();
    }
    m_connected = false;
}

bool DatabaseManager::isConnected() const {
    return m_connected && m_db.isOpen();
}

QString DatabaseManager::lastError() const {
    return m_db.lastError().text();
}

bool DatabaseManager::createTables() {
    QSqlQuery query(m_db);

    QString createAccounts =
        "CREATE TABLE IF NOT EXISTS accounts ("
        "  account_id   INT            PRIMARY KEY AUTO_INCREMENT,"
        "  name         VARCHAR(100)   NOT NULL,"
        "  balance      DECIMAL(15,2)  NOT NULL DEFAULT 0.00,"
        "  created_at   DATETIME       NOT NULL DEFAULT CURRENT_TIMESTAMP"
        ") ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;";

    if (!query.exec(createAccounts)) {
        qDebug() << "Failed to create accounts table:" << query.lastError().text();
        return false;
    }

    query.exec("ALTER TABLE accounts ADD COLUMN national_id VARCHAR(50) DEFAULT ''");
    query.exec("ALTER TABLE accounts ADD COLUMN pin VARCHAR(10) DEFAULT '0000'");
    query.exec("ALTER TABLE accounts ADD COLUMN loan_balance DECIMAL(15,2) DEFAULT 0.00");
    query.exec("ALTER TABLE accounts ADD COLUMN phone_number VARCHAR(20) DEFAULT ''");
    query.exec("ALTER TABLE accounts ADD COLUMN atm_card VARCHAR(20) DEFAULT ''");

    QString createTransactions =
        "CREATE TABLE IF NOT EXISTS transactions ("
        "  transaction_id    INT            PRIMARY KEY AUTO_INCREMENT,"
        "  account_id        INT            NOT NULL,"
        "  type              ENUM('deposit','withdraw','transfer') NOT NULL,"
        "  amount            DECIMAL(15,2)  NOT NULL,"
        "  target_account_id INT            DEFAULT NULL,"
        "  date_time         DATETIME       NOT NULL DEFAULT CURRENT_TIMESTAMP,"
        "  FOREIGN KEY (account_id) REFERENCES accounts(account_id) ON DELETE CASCADE,"
        "  INDEX idx_account_id (account_id),"
        "  INDEX idx_date_time (date_time)"
        ") ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;";

    if (!query.exec(createTransactions)) {
        qDebug() << "Failed to create transactions table:" << query.lastError().text();
        return false;
    }

    qDebug() << "Database tables verified/created successfully.";
    return true;
}

bool DatabaseManager::createUsersTable() {
    QSqlQuery query(m_db);
    QString createUsers =
        "CREATE TABLE IF NOT EXISTS users ("
        "  user_id      INT            PRIMARY KEY AUTO_INCREMENT,"
        "  username     VARCHAR(50)    NOT NULL UNIQUE,"
        "  password     VARCHAR(255)   NOT NULL,"
        "  full_name    VARCHAR(100)   NOT NULL,"
        "  role         VARCHAR(20)    NOT NULL,"
        "  created_at   DATETIME       NOT NULL DEFAULT CURRENT_TIMESTAMP"
        ") ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;";

    if (!query.exec(createUsers)) {
        qDebug() << "Failed to create users table:" << query.lastError().text();
        return false;
    }

    query.exec("ALTER TABLE users ADD COLUMN first_name VARCHAR(50) DEFAULT ''");
    query.exec("ALTER TABLE users ADD COLUMN last_name VARCHAR(50) DEFAULT ''");
    query.exec("ALTER TABLE users ADD COLUMN age INT DEFAULT 0");
    query.exec("ALTER TABLE users ADD COLUMN sex VARCHAR(10) DEFAULT ''");
    query.exec("ALTER TABLE users ADD COLUMN national_id VARCHAR(50) DEFAULT ''");
    query.exec("ALTER TABLE users ADD COLUMN profile_pic VARCHAR(500) DEFAULT ''");
    query.exec("ALTER TABLE users ADD COLUMN education_level VARCHAR(50) DEFAULT ''");
    query.exec("ALTER TABLE users ADD COLUMN degree_name VARCHAR(100) DEFAULT ''");

    seedDefaultUsers();
    
    return createReportsTable();
}

bool DatabaseManager::createReportsTable() {
    QSqlQuery query(m_db);
    QString createSql = 
        "CREATE TABLE IF NOT EXISTS reports ("
        "report_id INT AUTO_INCREMENT PRIMARY KEY, "
        "sender_username VARCHAR(50), "
        "sender_role VARCHAR(20), "
        "subject VARCHAR(100), "
        "message TEXT, "
        "status VARCHAR(20) DEFAULT 'Unread', "
        "created_at DATETIME"
        ")";
        
    if (!query.exec(createSql)) {
        qDebug() << "Failed to create reports table:" << query.lastError().text();
        return false;
    }
    return true;
}

void DatabaseManager::seedDefaultUsers() {
    QSqlQuery query(m_db);
    query.exec("SELECT COUNT(*) FROM users");
    if (query.next() && query.value(0).toInt() == 0) {
        insertUser(User(0, "admin", "admin123", "System", "Administrator", 35, "Male", "ADM-0001", "", "Degree", "Information Technology", UserRole::ADMIN));
        qDebug() << "Seeded default admin user.";
    }
}

User DatabaseManager::authenticateUser(const QString& username, const QString& password) {
    QSqlQuery query(m_db);
    query.prepare("SELECT user_id, username, password, full_name, role, "
                  "first_name, last_name, age, sex, national_id, profile_pic, "
                  "education_level, degree_name "
                  "FROM users WHERE (username = :u OR national_id = :u) AND password = :p");
    query.bindValue(":u", username);
    query.bindValue(":p", password);

    if (query.exec() && query.next()) {
        return User(
            query.value("user_id").toInt(),
            query.value("username").toString(),
            query.value("password").toString(),
            query.value("first_name").toString(),
            query.value("last_name").toString(),
            query.value("age").toInt(),
            query.value("sex").toString(),
            query.value("national_id").toString(),
            query.value("profile_pic").toString(),
            query.value("education_level").toString(),
            query.value("degree_name").toString(),
            User::stringToRole(query.value("role").toString())
        );
    }
    return User();
}

QVector<User> DatabaseManager::getAllUsers() {
    QVector<User> users;
    QSqlQuery query(m_db);
    if (query.exec("SELECT user_id, username, password, full_name, role, "
                   "first_name, last_name, age, sex, national_id, profile_pic, "
                   "education_level, degree_name "
                   "FROM users ORDER BY user_id")) {
        while (query.next()) {
            users.append(User(
                query.value("user_id").toInt(),
                query.value("username").toString(),
                query.value("password").toString(),
                query.value("first_name").toString(),
                query.value("last_name").toString(),
                query.value("age").toInt(),
                query.value("sex").toString(),
                query.value("national_id").toString(),
                query.value("profile_pic").toString(),
                query.value("education_level").toString(),
                query.value("degree_name").toString(),
                User::stringToRole(query.value("role").toString())
            ));
        }
    }
    return users;
}

bool DatabaseManager::insertUser(const User& user) {
    QSqlQuery query(m_db);
    query.prepare("INSERT INTO users (username, password, full_name, role, "
                  "first_name, last_name, age, sex, national_id, profile_pic, "
                  "education_level, degree_name) "
                  "VALUES (:u, :p, :f, :r, :fn, :ln, :age, :sex, :nid, :pic, :edu, :deg)");
    query.bindValue(":u", user.getUsername());
    query.bindValue(":p", user.getPassword());
    query.bindValue(":f", user.getFullName());
    query.bindValue(":r", user.roleString());
    query.bindValue(":fn", user.getFirstName());
    query.bindValue(":ln", user.getLastName());
    query.bindValue(":age", user.getAge());
    query.bindValue(":sex", user.getSex());
    query.bindValue(":nid", user.getNationalId());
    query.bindValue(":pic", user.getProfilePicPath());
    query.bindValue(":edu", user.getEducationLevel());
    query.bindValue(":deg", user.getDegreeName());
    if (!query.exec()) {
        qDebug() << "Insert user failed:" << query.lastError().text();
        return false;
    }
    return true;
}

bool DatabaseManager::deleteUser(int userId) {
    QSqlQuery query(m_db);
    query.prepare("DELETE FROM users WHERE user_id = :id");
    query.bindValue(":id", userId);
    if (!query.exec()) {
        qDebug() << "Delete user failed:" << query.lastError().text();
        return false;
    }
    return query.numRowsAffected() > 0;
}

bool DatabaseManager::updateUser(const User& user) {
    QSqlQuery query(m_db);
    query.prepare("UPDATE users SET full_name = :f, role = :r, "
                  "first_name = :fn, last_name = :ln, age = :age, sex = :sex, "
                  "national_id = :nid, profile_pic = :pic, "
                  "education_level = :edu, degree_name = :deg "
                  "WHERE username = :u");
    query.bindValue(":u", user.getUsername());
    query.bindValue(":f", user.getFullName());
    query.bindValue(":r", user.roleString());
    query.bindValue(":fn", user.getFirstName());
    query.bindValue(":ln", user.getLastName());
    query.bindValue(":age", user.getAge());
    query.bindValue(":sex", user.getSex());
    query.bindValue(":nid", user.getNationalId());
    query.bindValue(":pic", user.getProfilePicPath());
    query.bindValue(":edu", user.getEducationLevel());
    query.bindValue(":deg", user.getDegreeName());
    
    if (!query.exec()) {
        qDebug() << "Update user failed:" << query.lastError().text();
        return false;
    }
    return query.numRowsAffected() > 0;
}

bool DatabaseManager::updateUserPassword(const QString& username, const QString& newPassword) {
    QSqlQuery query(m_db);
    query.prepare("UPDATE users SET password = :p WHERE username = :u");
    query.bindValue(":p", newPassword);
    query.bindValue(":u", username);
    
    if (!query.exec()) {
        qDebug() << "Update password failed:" << query.lastError().text();
        return false;
    }
    return query.numRowsAffected() > 0;
}

bool DatabaseManager::userExists(const QString& username) {
    QSqlQuery query(m_db);
    query.prepare("SELECT COUNT(*) FROM users WHERE username = :u");
    query.bindValue(":u", username);
    if (query.exec() && query.next()) {
        return query.value(0).toInt() > 0;
    }
    return false;
}

bool DatabaseManager::insertAccount(const Account& account) {
    QSqlQuery query(m_db);
    query.prepare("INSERT INTO accounts (account_id, name, balance, national_id, pin, loan_balance, phone_number, atm_card) "
                  "VALUES (:id, :name, :balance, :nid, :pin, :loan, :phone, :atm)");
    query.bindValue(":id",      account.getAccountId());
    query.bindValue(":name",    account.getName());
    query.bindValue(":balance", account.getBalance());
    query.bindValue(":nid",     account.getNationalId());
    query.bindValue(":pin",     account.getPin());
    query.bindValue(":loan",    account.getLoanBalance());
    query.bindValue(":phone",   account.getPhoneNumber());
    query.bindValue(":atm",     account.getAtmCardNumber());

    if (!query.exec()) {
        qDebug() << "Insert account failed:" << query.lastError().text();
        return false;
    }
    return true;
}

bool DatabaseManager::deleteAccount(int accountId) {
    QSqlQuery query(m_db);
    query.prepare("DELETE FROM accounts WHERE account_id = :id");
    query.bindValue(":id", accountId);

    if (!query.exec()) {
        qDebug() << "Delete account failed:" << query.lastError().text();
        return false;
    }
    return query.numRowsAffected() > 0;
}

bool DatabaseManager::updateAccount(const Account& account) {
    QSqlQuery query(m_db);
    query.prepare("UPDATE accounts SET name = :name, balance = :balance, national_id = :nid, pin = :pin, "
                  "loan_balance = :loan, phone_number = :phone, atm_card = :atm WHERE account_id = :id");
    query.bindValue(":name",    account.getName());
    query.bindValue(":balance", account.getBalance());
    query.bindValue(":nid",     account.getNationalId());
    query.bindValue(":pin",     account.getPin());
    query.bindValue(":loan",    account.getLoanBalance());
    query.bindValue(":phone",   account.getPhoneNumber());
    query.bindValue(":atm",     account.getAtmCardNumber());
    query.bindValue(":id",      account.getAccountId());

    if (!query.exec()) {
        qDebug() << "Update account failed:" << query.lastError().text();
        return false;
    }
    return query.numRowsAffected() > 0;
}

Account DatabaseManager::getAccount(int accountId) {
    QSqlQuery query(m_db);
    query.prepare("SELECT account_id, name, balance, national_id, pin, loan_balance, phone_number, atm_card FROM accounts "
                  "WHERE account_id = :id");
    query.bindValue(":id", accountId);

    if (query.exec() && query.next()) {
        Account acc(
            query.value("account_id").toInt(),
            query.value("name").toString(),
            query.value("balance").toDouble(),
            query.value("national_id").toString(),
            query.value("pin").toString()
        );
        acc.setLoanBalance(query.value("loan_balance").toDouble());
        acc.setPhoneNumber(query.value("phone_number").toString());
        acc.setAtmCardNumber(query.value("atm_card").toString());
        return acc;
    }
    return Account();
}

QVector<Account> DatabaseManager::getAllAccounts() {
    QVector<Account> accounts;
    QSqlQuery query(m_db);

    if (query.exec("SELECT account_id, name, balance, national_id, pin, loan_balance, phone_number, atm_card FROM accounts ORDER BY account_id")) {
        while (query.next()) {
            Account acc(
                query.value("account_id").toInt(),
                query.value("name").toString(),
                query.value("balance").toDouble(),
                query.value("national_id").toString(),
                query.value("pin").toString()
            );
            acc.setLoanBalance(query.value("loan_balance").toDouble());
            acc.setPhoneNumber(query.value("phone_number").toString());
            acc.setAtmCardNumber(query.value("atm_card").toString());
            accounts.append(acc);
        }
    }
    return accounts;
}

bool DatabaseManager::accountExists(int accountId) {
    QSqlQuery query(m_db);
    query.prepare("SELECT COUNT(*) FROM accounts WHERE account_id = :id");
    query.bindValue(":id", accountId);

    if (query.exec() && query.next()) {
        return query.value(0).toInt() > 0;
    }
    return false;
}

int DatabaseManager::getMaxAccountId() {
    QSqlQuery query(m_db);
    if (query.exec("SELECT COALESCE(MAX(account_id), 0) FROM accounts") && query.next()) {
        return query.value(0).toInt();
    }
    return 0;
}

bool DatabaseManager::insertTransaction(const Transaction& transaction) {
    QSqlQuery query(m_db);
    query.prepare("INSERT INTO transactions (account_id, type, amount, "
                  "target_account_id, date_time) "
                  "VALUES (:accId, :type, :amount, :targetId, :dateTime)");
    query.bindValue(":accId",    transaction.getAccountId());
    query.bindValue(":type",     transaction.typeToString());
    query.bindValue(":amount",   transaction.getAmount());

    if (transaction.getTargetAccountId() > 0) {
        query.bindValue(":targetId", transaction.getTargetAccountId());
    } else {
        query.bindValue(":targetId", QVariant(QMetaType::fromType<int>()));
    }

    query.bindValue(":dateTime", transaction.getDateTime()
                                     .toString("yyyy-MM-dd hh:mm:ss"));

    if (!query.exec()) {
        qDebug() << "Insert transaction failed:" << query.lastError().text();
        return false;
    }
    return true;
}

QVector<Transaction> DatabaseManager::getTransactions(int accountId) {
    QVector<Transaction> transactions;
    QSqlQuery query(m_db);

    if (accountId > 0) {
        query.prepare("SELECT * FROM transactions WHERE account_id = :id "
                      "ORDER BY date_time DESC");
        query.bindValue(":id", accountId);
    } else {
        query.prepare("SELECT * FROM transactions ORDER BY date_time DESC");
    }

    if (query.exec()) {
        while (query.next()) {
            Transaction t(
                query.value("transaction_id").toInt(),
                query.value("account_id").toInt(),
                Transaction::stringToType(query.value("type").toString()),
                query.value("amount").toDouble(),
                query.value("target_account_id").isNull() ?
                    -1 : query.value("target_account_id").toInt()
            );
            t.setDateTime(query.value("date_time").toDateTime());
            transactions.append(t);
        }
    }
    return transactions;
}

Transaction DatabaseManager::getTransaction(int transId) {
    QSqlQuery query(m_db);
    query.prepare("SELECT * FROM transactions WHERE transaction_id = :id");
    query.bindValue(":id", transId);

    if (query.exec() && query.next()) {
        Transaction t(
            query.value("transaction_id").toInt(),
            query.value("account_id").toInt(),
            Transaction::stringToType(query.value("type").toString()),
            query.value("amount").toDouble(),
            query.value("target_account_id").isNull() ?
                -1 : query.value("target_account_id").toInt()
        );
        t.setDateTime(query.value("date_time").toDateTime());
        return t;
    }
    return Transaction(-1, -1, TransactionType::DEPOSIT, 0); // Return invalid transaction
}

QVector<Transaction> DatabaseManager::getRecentTransactions(int limit) {
    QVector<Transaction> transactions;
    QSqlQuery query(m_db);
    query.prepare("SELECT * FROM transactions ORDER BY date_time DESC LIMIT :limit");
    query.bindValue(":limit", limit);

    if (query.exec()) {
        while (query.next()) {
            Transaction t(
                query.value("transaction_id").toInt(),
                query.value("account_id").toInt(),
                Transaction::stringToType(query.value("type").toString()),
                query.value("amount").toDouble(),
                query.value("target_account_id").isNull() ?
                    -1 : query.value("target_account_id").toInt()
            );
            t.setDateTime(query.value("date_time").toDateTime());
            transactions.append(t);
        }
    }
    return transactions;
}

int DatabaseManager::getMaxTransactionId() {
    QSqlQuery query(m_db);
    if (query.exec("SELECT COALESCE(MAX(transaction_id), 0) FROM transactions")
        && query.next()) {
        return query.value(0).toInt();
    }
    return 0;
}

bool DatabaseManager::updateTransaction(const Transaction& transaction) {
    QSqlQuery query(m_db);
    query.prepare("UPDATE transactions SET type = :type, amount = :amount, "
                  "account_id = :accId, target_account_id = :targetId "
                  "WHERE transaction_id = :id");
    query.bindValue(":type", transaction.typeToString());
    query.bindValue(":amount", transaction.getAmount());
    query.bindValue(":accId", transaction.getAccountId());
    
    if (transaction.getTargetAccountId() > 0) {
        query.bindValue(":targetId", transaction.getTargetAccountId());
    } else {
        query.bindValue(":targetId", QVariant(QMetaType::fromType<int>()));
    }
    
    query.bindValue(":id", transaction.getTransactionId());

    if (!query.exec()) {
        qDebug() << "Update transaction failed:" << query.lastError().text();
        return false;
    }
    return query.numRowsAffected() > 0;
}

bool DatabaseManager::insertReport(const Report& report) {
    QSqlQuery query(m_db);
    query.prepare("INSERT INTO reports (sender_username, sender_role, subject, message, status, created_at) "
                  "VALUES (:user, :role, :sub, :msg, :status, :date)");
    query.bindValue(":user", report.senderUsername);
    query.bindValue(":role", report.senderRole);
    query.bindValue(":sub", report.subject);
    query.bindValue(":msg", report.message);
    query.bindValue(":status", report.status.isEmpty() ? "Unread" : report.status);
    query.bindValue(":date", report.createdAt.isValid() ? report.createdAt : QDateTime::currentDateTime());
    
    if (!query.exec()) {
        qDebug() << "Insert report failed:" << query.lastError().text();
        return false;
    }
    return true;
}

QVector<Report> DatabaseManager::getAllReports() {
    QVector<Report> reports;
    QSqlQuery query(m_db);
    query.prepare("SELECT report_id, sender_username, sender_role, subject, message, status, created_at "
                  "FROM reports ORDER BY created_at DESC");
    
    if (query.exec()) {
        while (query.next()) {
            Report r;
            r.reportId = query.value(0).toInt();
            r.senderUsername = query.value(1).toString();
            r.senderRole = query.value(2).toString();
            r.subject = query.value(3).toString();
            r.message = query.value(4).toString();
            r.status = query.value(5).toString();
            r.createdAt = query.value(6).toDateTime();
            reports.append(r);
        }
    } else {
        qDebug() << "Failed to fetch reports:" << query.lastError().text();
    }
    return reports;
}

bool DatabaseManager::updateReportStatus(int reportId, const QString& status) {
    QSqlQuery query(m_db);
    query.prepare("UPDATE reports SET status = :s WHERE report_id = :id");
    query.bindValue(":s", status);
    query.bindValue(":id", reportId);
    
    if (!query.exec()) {
        qDebug() << "Update report status failed:" << query.lastError().text();
        return false;
    }
    return query.numRowsAffected() > 0;
}
