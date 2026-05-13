#include "Bank.h"
#include <QDebug>
#include <algorithm>
#include <QtMath>
#include <QRandomGenerator>

Bank::Bank(DatabaseManager* dbManager)
    : m_dbManager(dbManager), m_nextAccountId(1), m_nextTransId(1), m_nextRequestId(1),
      m_loanInterestRate(0.09) {
          
    m_exchangeRates.insert("USD", 120.00);
    m_exchangeRates.insert("EUR", 130.00);
    m_exchangeRates.insert("GBP", 150.00);
    m_exchangeRates.insert("SAR", 32.00);
    m_exchangeRates.insert("AED", 32.65);
    m_exchangeRates.insert("KES", 0.93);
    m_exchangeRates.insert("CNY", 16.55);
    m_exchangeRates.insert("JPY", 0.80);
    m_exchangeRates.insert("CHF", 135.00);
    m_exchangeRates.insert("CAD", 88.00);
    m_exchangeRates.insert("INR", 1.43);
    m_exchangeRates.insert("ZAR", 6.60);
    m_exchangeRates.insert("EGP", 2.45);
    m_exchangeRates.insert("TRY", 3.70);
    m_exchangeRates.insert("AUD", 78.00);

    if (m_dbManager && m_dbManager->isConnected()) {
        loadFromDatabase();
    }
}

Bank::~Bank() {
}

bool Bank::createAccount(const QString& name, double initialBalance, const QString& nationalId, const QString& pin) {
    if (name.trimmed().isEmpty()) {
        m_lastError = "Account holder name cannot be empty.";
        return false;
    }
    if (initialBalance < 100) {
        m_lastError = "Initial balance must be at least 100.";
        return false;
    }

    int newId = m_nextAccountId++;
    Account newAccount(newId, name.trimmed(), initialBalance, nationalId.trimmed(), pin);

    m_accountList.insert(newAccount);
    qDebug() << "Account inserted into LinkedList. List size:" << m_accountList.size();

    if (m_dbManager && m_dbManager->isConnected()) {
        if (!m_dbManager->insertAccount(newAccount)) {
            m_lastError = "Failed to save account to database.";
            m_accountList.remove(newId);
            m_nextAccountId--;
            return false;
        }
    }

    if (initialBalance > 0) {
        Transaction t(m_nextTransId++, newId, TransactionType::DEPOSIT,
                      initialBalance);
        m_transQueue.enqueue(t);
        processTransactions();
    }

    m_lastError.clear();
    return true;
}

bool Bank::deleteAccount(int accountId) {
    Account* found = m_accountList.search(accountId);
    if (found == nullptr) {
        m_lastError = QString("Account #%1 not found.").arg(accountId);
        return false;
    }

    if (!m_accountList.remove(accountId)) {
        m_lastError = "Failed to remove account from linked list.";
        return false;
    }

    if (m_dbManager && m_dbManager->isConnected()) {
        m_dbManager->deleteAccount(accountId);
    }

    m_lastError.clear();
    return true;
}

Account* Bank::searchAccount(int accountId) {
    return m_accountList.search(accountId);
}

Account* Bank::searchAccountByName(const QString& name) {
    return m_accountList.searchByName(name);
}

bool Bank::freezeAccount(int accountId, bool freeze) {
    Account* acc = searchAccount(accountId);
    if (!acc) {
        m_lastError = "Account not found.";
        return false;
    }
    acc->setFrozen(freeze);
    if (m_dbManager && m_dbManager->isConnected()) {
        m_dbManager->updateAccount(*acc);
    }
    return true;
}

double Bank::getBalance(int accountId) {
    Account* account = m_accountList.search(accountId);
    if (account != nullptr) {
        return account->getBalance();
    }
    m_lastError = QString("Account #%1 not found.").arg(accountId);
    return -1.0;
}

QVector<Account> Bank::getAllAccounts() {
    return m_accountList.getAll();
}

QVector<Account> Bank::getAccountsByNationalId(const QString& nationalId) {
    QVector<Account> all = m_accountList.getAll();
    QVector<Account> filtered;
    for (const Account& acc : all) {
        if (acc.getNationalId() == nationalId) {
            filtered.append(acc);
        }
    }
    return filtered;
}

bool Bank::validatePin(int accountId, const QString& pin) {
    Account* acc = m_accountList.search(accountId);
    if (acc != nullptr) {
        return acc->getPin() == pin;
    }
    return false;
}

bool Bank::updateAccountName(int accountId, const QString& newName) {
    if (newName.trimmed().isEmpty()) {
        m_lastError = "New name cannot be empty.";
        return false;
    }

    Account* account = m_accountList.search(accountId);
    if (account == nullptr) {
        m_lastError = QString("Account #%1 not found.").arg(accountId);
        return false;
    }

    account->setName(newName.trimmed());

    if (m_dbManager && m_dbManager->isConnected()) {
        m_dbManager->updateAccount(*account);
    }

    m_lastError.clear();
    return true;
}

QVector<Account> Bank::getAllAccountsSorted(const QString& sortBy, bool ascending) {
    QVector<Account> accounts = m_accountList.getAll();
    int n = accounts.size();

    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            bool shouldSwap = false;

            if (sortBy == "ID") {
                shouldSwap = ascending ?
                    accounts[j].getAccountId() > accounts[j+1].getAccountId() :
                    accounts[j].getAccountId() < accounts[j+1].getAccountId();
            } else if (sortBy == "Name") {
                int cmp = accounts[j].getName().compare(accounts[j+1].getName(), Qt::CaseInsensitive);
                shouldSwap = ascending ? cmp > 0 : cmp < 0;
            } else if (sortBy == "Balance") {
                shouldSwap = ascending ?
                    accounts[j].getBalance() > accounts[j+1].getBalance() :
                    accounts[j].getBalance() < accounts[j+1].getBalance();
            }

            if (shouldSwap) {
                Account temp = accounts[j];
                accounts[j] = accounts[j+1];
                accounts[j+1] = temp;
            }
        }
    }

    return accounts;
}

bool Bank::updateTransaction(const Transaction& transaction) {
    if (m_dbManager->updateTransaction(transaction)) {
        return true;
    }
    m_lastError = m_dbManager->lastError();
    return false;
}

bool Bank::updateTransactionFull(int transId, TransactionType newType, double newAmount, int newAccountId, int newTargetAccountId) {
    if (!m_dbManager || !m_dbManager->isConnected()) {
        m_lastError = "Database not connected.";
        return false;
    }

    Transaction oldT = m_dbManager->getTransaction(transId);
    if (oldT.getTransactionId() == -1) {
        m_lastError = "Transaction not found in database.";
        return false;
    }

    // 1. Reverse old transaction
    Account* oldSrc = searchAccount(oldT.getAccountId());
    Account* oldTgt = (oldT.getTargetAccountId() > 0) ? searchAccount(oldT.getTargetAccountId()) : nullptr;
    
    if (oldSrc) {
        if (oldT.getType() == TransactionType::DEPOSIT) {
            oldSrc->withdraw(oldT.getAmount());
        } else if (oldT.getType() == TransactionType::WITHDRAW) {
            oldSrc->deposit(oldT.getAmount());
        } else if (oldT.getType() == TransactionType::TRANSFER) {
            oldSrc->deposit(oldT.getAmount());
            if (oldTgt) oldTgt->withdraw(oldT.getAmount());
        }
        m_dbManager->updateAccount(*oldSrc);
        if (oldTgt) m_dbManager->updateAccount(*oldTgt);
    }

    // 2. Apply new transaction
    Account* newSrc = searchAccount(newAccountId);
    Account* newTgt = (newTargetAccountId > 0) ? searchAccount(newTargetAccountId) : nullptr;
    
    if (!newSrc) {
        m_lastError = "New source account not found.";
        return false;
    }
    if (newType == TransactionType::TRANSFER && !newTgt) {
        m_lastError = "New target account not found.";
        return false;
    }

    if (newType == TransactionType::DEPOSIT) {
        newSrc->deposit(newAmount);
    } else if (newType == TransactionType::WITHDRAW) {
        newSrc->withdraw(newAmount);
    } else if (newType == TransactionType::TRANSFER) {
        newSrc->withdraw(newAmount);
        newTgt->deposit(newAmount);
    }
    
    m_dbManager->updateAccount(*newSrc);
    if (newTgt) m_dbManager->updateAccount(*newTgt);

    // 3. Update transaction record
    Transaction updatedT = oldT;
    updatedT.setType(newType);
    updatedT.setAmount(newAmount);
    updatedT.setAccountId(newAccountId);
    updatedT.setTargetAccountId(newTargetAccountId);
    
    if (!m_dbManager->updateTransaction(updatedT)) {
        m_lastError = "Failed to update transaction record in database.";
        return false;
    }
    
    // Update in-memory transactions vector
    for (int i = 0; i < m_inMemoryTransactions.size(); ++i) {
        if (m_inMemoryTransactions[i].getTransactionId() == transId) {
            m_inMemoryTransactions[i] = updatedT;
            break;
        }
    }
    
    m_lastError.clear();
    return true;
}

bool Bank::deposit(int accountId, double amount) {
    if (amount <= 0) {
        m_lastError = "Deposit amount must be positive.";
        return false;
    }

    Account* account = m_accountList.search(accountId);
    if (account == nullptr) {
        m_lastError = QString("Account #%1 not found.").arg(accountId);
        return false;
    }

    account->deposit(amount);

    Transaction t(m_nextTransId++, accountId, TransactionType::DEPOSIT, amount);
    m_transQueue.enqueue(t);
    qDebug() << "Deposit enqueued. Queue size:" << m_transQueue.size();

    processTransactions();

    m_lastError.clear();
    return true;
}

bool Bank::withdraw(int accountId, double amount, bool forceApprove) {
    if (amount <= 0) {
        m_lastError = "Withdrawal amount must be positive.";
        return false;
    }

    if (!forceApprove && amount > 100000) {
        PendingRequest req;
        req.id = m_nextRequestId++;
        req.accountId = accountId;
        req.type = "Withdrawal";
        req.amount = amount;
        req.timestamp = QDateTime::currentDateTime();
        m_pendingRequests.append(req);
        
        m_lastError = "Withdrawal exceeds 100,000 ETB limit. Request sent to Manager for approval.";
        return false;
    }

    Account* account = m_accountList.search(accountId);
    if (account == nullptr) {
        m_lastError = QString("Account #%1 not found.").arg(accountId);
        return false;
    }
    
    if (account->isFrozen()) {
        m_lastError = "Account is frozen. Withdrawals are disabled.";
        return false;
    }

    if (account->getBalance() - amount < 100) {
        m_lastError = QString("Withdrawal drops balance below 100 minimum. Available: %1")
                        .arg(account->getBalance() - 100, 0, 'f', 2);
        return false;
    }

    account->withdraw(amount);

    Transaction t(m_nextTransId++, accountId, TransactionType::WITHDRAW, amount);
    m_transQueue.enqueue(t);
    qDebug() << "Withdrawal enqueued. Queue size:" << m_transQueue.size();

    processTransactions();

    m_lastError.clear();
    return true;
}

bool Bank::transfer(int fromAccountId, int toAccountId, double amount) {
    if (amount <= 0) {
        m_lastError = "Transfer amount must be positive.";
        return false;
    }
    if (fromAccountId == toAccountId) {
        m_lastError = "Cannot transfer to the same account.";
        return false;
    }

    Account* fromAccount = m_accountList.search(fromAccountId);
    if (fromAccount == nullptr) {
        m_lastError = QString("Source account #%1 not found.").arg(fromAccountId);
        return false;
    }

    Account* toAccount = m_accountList.search(toAccountId);
    if (toAccount == nullptr) {
        m_lastError = QString("Target account #%1 not found.").arg(toAccountId);
        return false;
    }

    if (fromAccount->getBalance() - amount < 100) {
        m_lastError = QString("Transfer drops balance below 100 minimum. Available: %1")
                        .arg(fromAccount->getBalance() - 100, 0, 'f', 2);
        return false;
    }

    fromAccount->withdraw(amount);
    toAccount->deposit(amount);

    Transaction t(m_nextTransId++, fromAccountId, TransactionType::TRANSFER,
                  amount, toAccountId);
    m_transQueue.enqueue(t);
    qDebug() << "Transfer enqueued. Queue size:" << m_transQueue.size();

    processTransactions();

    m_lastError.clear();
    return true;
}

bool Bank::requestLoan(int accountId, double principal, int months) {
    if (principal <= 0 || months <= 0) {
        m_lastError = "Invalid loan parameters.";
        return false;
    }
    Account* acc = m_accountList.search(accountId);
    if (!acc) {
        m_lastError = "Account not found.";
        return false;
    }
    if (acc->isFrozen()) {
        m_lastError = "Account is frozen. Loans disabled.";
        return false;
    }
    if (acc->getLoanBalance() > 0) {
        m_lastError = "Account already has an active loan. Please pay it off first.";
        return false;
    }
    if (acc->getBalance() < 1000) {
        m_lastError = "Minimum account balance of 1000 is required to apply for a loan.";
        return false;
    }
    if (principal > acc->getBalance() * 5) {
        m_lastError = QString("Requested amount exceeds your maximum loan limit of %1 (5x Balance).")
                        .arg(acc->getBalance() * 5, 0, 'f', 2);
        return false;
    }
    
    double r = m_loanInterestRate / 12.0;
    double emi = (principal * r * qPow(1 + r, months)) / (qPow(1 + r, months) - 1);
    double totalPayable = emi * months;

    acc->setLoanBalance(totalPayable);
    
    acc->deposit(principal);
    Transaction t(m_nextTransId++, accountId, TransactionType::DEPOSIT, principal);
    m_transQueue.enqueue(t);
    processTransactions();

    if (m_dbManager && m_dbManager->isConnected()) {
        m_dbManager->updateAccount(*acc);
    }
    
    m_lastError.clear();
    return true;
}

bool Bank::approveRequest(int reqId) {
    for (int i = 0; i < m_pendingRequests.size(); ++i) {
        if (m_pendingRequests[i].id == reqId) {
            PendingRequest req = m_pendingRequests[i];
            m_pendingRequests.removeAt(i);
            
            if (req.type == "Withdrawal") {
                return withdraw(req.accountId, req.amount, true);
            }
            return true;
        }
    }
    m_lastError = "Request not found.";
    return false;
}

bool Bank::rejectRequest(int reqId) {
    for (int i = 0; i < m_pendingRequests.size(); ++i) {
        if (m_pendingRequests[i].id == reqId) {
            m_pendingRequests.removeAt(i);
            m_lastError.clear();
            return true;
        }
    }
    m_lastError = "Request not found.";
    return false;
}

bool Bank::payLoan(int accountId, double amount) {
    if (amount <= 0) {
        m_lastError = "Amount must be positive.";
        return false;
    }
    Account* acc = m_accountList.search(accountId);
    if (!acc) return false;
    if (acc->getLoanBalance() <= 0) {
        m_lastError = "No active loan on this account.";
        return false;
    }
    if (acc->getBalance() < amount) {
        m_lastError = "Insufficient balance to pay loan.";
        return false;
    }
    
    double payment = qMin(amount, acc->getLoanBalance());
    acc->withdraw(payment);
    acc->setLoanBalance(acc->getLoanBalance() - payment);
    
    if (m_dbManager && m_dbManager->isConnected()) {
        m_dbManager->updateAccount(*acc);
    }
    m_lastError.clear();
    return true;
}

bool Bank::issueAtmCard(int accountId) {
    Account* acc = m_accountList.search(accountId);
    if (!acc) return false;
    if (!acc->getAtmCardNumber().isEmpty()) {
        m_lastError = "ATM Card already issued.";
        return false;
    }
    
    QString card = "4000";
    for(int i=0; i<3; i++) {
        card += QString("%1").arg(QRandomGenerator::global()->bounded(1000, 10000), 4, 10, QChar('0'));
    }
    
    acc->setAtmCardNumber(card);
    if (m_dbManager && m_dbManager->isConnected()) {
        m_dbManager->updateAccount(*acc);
    }
    m_lastError.clear();
    return true;
}

bool Bank::linkMobileBanking(int accountId, const QString& phoneNumber) {
    if (phoneNumber.length() < 10) {
        m_lastError = "Invalid phone number.";
        return false;
    }
    Account* acc = m_accountList.search(accountId);
    if (!acc) return false;
    
    acc->setPhoneNumber(phoneNumber);
    if (m_dbManager && m_dbManager->isConnected()) {
        m_dbManager->updateAccount(*acc);
    }
    m_lastError.clear();
    return true;
}

bool Bank::addUser(const User& user) {
    if (m_dbManager && m_dbManager->isConnected()) {
        if (m_dbManager->userExists(user.getUsername())) {
            m_lastError = "Username already exists.";
            return false;
        }
        if (m_dbManager->insertUser(user)) {
            m_lastError.clear();
            return true;
        }
        m_lastError = m_dbManager->lastError();
    } else {
        m_lastError = "Database not connected. Cannot add user.";
    }
    return false;
}

bool Bank::removeUser(int userId) {
    if (m_dbManager && m_dbManager->isConnected()) {
        if (m_dbManager->deleteUser(userId)) {
            m_lastError.clear();
            return true;
        }
        m_lastError = m_dbManager->lastError();
    } else {
        m_lastError = "Database not connected. Cannot remove user.";
    }
    return false;
}

QVector<User> Bank::getUsers() {
    if (m_dbManager && m_dbManager->isConnected()) {
        return m_dbManager->getAllUsers();
    }
    return QVector<User>();
}

bool Bank::updateUser(const User& user) {
    if (m_dbManager && m_dbManager->isConnected()) {
        if (m_dbManager->updateUser(user)) {
            m_lastError.clear();
            return true;
        }
        m_lastError = m_dbManager->lastError();
    } else {
        m_lastError = "Database not connected.";
    }
    return false;
}

bool Bank::changePassword(const QString& username, const QString& newPassword) {
    if (m_dbManager && m_dbManager->isConnected()) {
        if (m_dbManager->updateUserPassword(username, newPassword)) {
            m_lastError.clear();
            return true;
        }
        m_lastError = m_dbManager->lastError();
    } else {
        m_lastError = "Database not connected.";
    }
    return false;
}

bool Bank::submitReport(const QString& username, const QString& role, const QString& subject, const QString& message) {
    if (m_dbManager && m_dbManager->isConnected()) {
        Report r;
        r.senderUsername = username;
        r.senderRole = role;
        r.subject = subject;
        r.message = message;
        r.status = "Unread";
        r.createdAt = QDateTime::currentDateTime();
        
        if (m_dbManager->insertReport(r)) {
            m_lastError.clear();
            return true;
        }
        m_lastError = m_dbManager->lastError();
    } else {
        m_lastError = "Database not connected.";
    }
    return false;
}

QVector<Report> Bank::getAllReports() {
    if (m_dbManager && m_dbManager->isConnected()) {
        return m_dbManager->getAllReports();
    }
    return QVector<Report>();
}

bool Bank::resolveReport(int reportId) {
    if (m_dbManager && m_dbManager->isConnected()) {
        if (m_dbManager->updateReportStatus(reportId, "Resolved")) {
            m_lastError.clear();
            return true;
        }
        m_lastError = m_dbManager->lastError();
    } else {
        m_lastError = "Database not connected.";
    }
    return false;
}

void Bank::processTransactions() {
    qDebug() << "Processing transaction queue. Pending:" << m_transQueue.size();

    while (!m_transQueue.isEmpty()) {
        Transaction t = m_transQueue.dequeue();
        qDebug() << "Processing:" << t.toString();
        m_inMemoryTransactions.append(t);

        if (m_dbManager && m_dbManager->isConnected()) {
            m_dbManager->insertTransaction(t);

            Account* acc = m_accountList.search(t.getAccountId());
            if (acc != nullptr) {
                m_dbManager->updateAccount(*acc);
            }

            if (t.getType() == TransactionType::TRANSFER &&
                t.getTargetAccountId() > 0) {
                Account* target = m_accountList.search(t.getTargetAccountId());
                if (target != nullptr) {
                    m_dbManager->updateAccount(*target);
                }
            }
        }
    }

    qDebug() << "Transaction queue processed. Queue is now empty.";
}

void Bank::loadFromDatabase() {
    if (!m_dbManager || !m_dbManager->isConnected()) {
        qDebug() << "Cannot load from database: not connected.";
        return;
    }

    m_accountList.clear();

    QVector<Account> accounts = m_dbManager->getAllAccounts();
    for (const Account& acc : accounts) {
        m_accountList.insert(acc);
    }

    m_nextAccountId = m_dbManager->getMaxAccountId() + 1;
    m_nextTransId   = m_dbManager->getMaxTransactionId() + 1;

    qDebug() << "Loaded" << m_accountList.size() << "accounts from database.";
    qDebug() << "Next account ID:" << m_nextAccountId
             << "| Next transaction ID:" << m_nextTransId;
}

int Bank::getAccountCount() const {
    return m_accountList.size();
}

int Bank::getPendingTransactions() const {
    return m_transQueue.size();
}

QString Bank::getLastError() const {
    return m_lastError;
}

QVector<Transaction> Bank::getRecentTransactions(int limit) {
    if (m_dbManager && m_dbManager->isConnected()) {
        return m_dbManager->getRecentTransactions(limit);
    }
    
    QVector<Transaction> result;
    int count = 0;
    for (int i = m_inMemoryTransactions.size() - 1; i >= 0 && count < limit; i--) {
        result.append(m_inMemoryTransactions[i]);
        count++;
    }
    return result;
}

QVector<Transaction> Bank::getAccountTransactions(int accountId) {
    if (m_dbManager && m_dbManager->isConnected()) {
        return m_dbManager->getTransactions(accountId);
    }
    
    QVector<Transaction> result;
    for (int i = m_inMemoryTransactions.size() - 1; i >= 0; i--) {
        if (m_inMemoryTransactions[i].getAccountId() == accountId || 
            m_inMemoryTransactions[i].getTargetAccountId() == accountId) {
            result.append(m_inMemoryTransactions[i]);
        }
    }
    return result;
}
