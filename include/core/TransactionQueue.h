#ifndef TRANSACTION_QUEUE_H
#define TRANSACTION_QUEUE_H

#include "Transaction.h"

struct QueueNode {
    Transaction data;
    QueueNode*  next;
    QueueNode(const Transaction& t) : data(t), next(nullptr) {}
};

class TransactionQueue {
private:
    QueueNode* m_front;
    QueueNode* m_rear;
    int        m_size;

public:
    TransactionQueue();
    ~TransactionQueue();

    void enqueue(const Transaction& transaction);
    Transaction dequeue();
    Transaction peek() const;

    bool isEmpty() const;
    int  size()    const;

    void clear();
};

#endif
