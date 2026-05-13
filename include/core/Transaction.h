#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <QString>
#include <QDateTime>

enum class TransactionType {
    DEPOSIT,
    WITHDRAW,
    TRANSFER
};

class Transaction {
private:
    int             m_transactionId;
    int             m_accountId;
    TransactionType m_type;
    double          m_amount;
    int             m_targetAccountId;
    QDateTime       m_dateTime;

public:
    Transaction();
    Transaction(int transId, int accId, TransactionType type,
                double amount, int targetAccId = -1);

    int             getTransactionId()   const;
    int             getAccountId()       const;
    TransactionType getType()            const;
    double          getAmount()          const;
    int             getTargetAccountId() const;
    QDateTime       getDateTime()        const;

    void setTransactionId(int id);
    void setAccountId(int id);
    void setType(TransactionType type);
    void setAmount(double amount);
    void setTargetAccountId(int id);
    void setDateTime(const QDateTime& dt);

    QString typeToString() const;
    static TransactionType stringToType(const QString& s);
    QString toString() const;
};

#endif
