#include "Transaction.h"

Transaction::Transaction()
    : m_transactionId(0), m_accountId(0),
      m_type(TransactionType::DEPOSIT), m_amount(0.0),
      m_targetAccountId(-1), m_dateTime(QDateTime::currentDateTime())
{
}

Transaction::Transaction(int transId, int accId, TransactionType type,
                         double amount, int targetAccId)
    : m_transactionId(transId), m_accountId(accId),
      m_type(type), m_amount(amount),
      m_targetAccountId(targetAccId),
      m_dateTime(QDateTime::currentDateTime())
{
}

int Transaction::getTransactionId() const {
    return m_transactionId;
}

int Transaction::getAccountId() const {
    return m_accountId;
}

TransactionType Transaction::getType() const {
    return m_type;
}

double Transaction::getAmount() const {
    return m_amount;
}

int Transaction::getTargetAccountId() const {
    return m_targetAccountId;
}

QDateTime Transaction::getDateTime() const {
    return m_dateTime;
}

void Transaction::setTransactionId(int id) {
    m_transactionId = id;
}

void Transaction::setAccountId(int id) {
    m_accountId = id;
}

void Transaction::setType(TransactionType type) {
    m_type = type;
}

void Transaction::setAmount(double amount) {
    m_amount = amount;
}

void Transaction::setTargetAccountId(int id) {
    m_targetAccountId = id;
}

void Transaction::setDateTime(const QDateTime& dt) {
    m_dateTime = dt;
}

QString Transaction::typeToString() const {
    switch (m_type) {
        case TransactionType::DEPOSIT:  return "deposit";
        case TransactionType::WITHDRAW: return "withdraw";
        case TransactionType::TRANSFER: return "transfer";
        default:                        return "unknown";
    }
}

TransactionType Transaction::stringToType(const QString& str) {
    QString lower = str.toLower().trimmed();
    if (lower == "deposit")  return TransactionType::DEPOSIT;
    if (lower == "withdraw") return TransactionType::WITHDRAW;
    if (lower == "transfer") return TransactionType::TRANSFER;
    return TransactionType::DEPOSIT;
}

QString Transaction::toString() const {
    return QString("Transaction[ID: %1, Account: %2, Type: %3, Amount: $%4, Date: %5]")
        .arg(m_transactionId)
        .arg(m_accountId)
        .arg(typeToString())
        .arg(m_amount, 0, 'f', 2)
        .arg(m_dateTime.toString("yyyy-MM-dd hh:mm:ss"));
}
