#include "TransactionQueue.h"
#include <stdexcept>

TransactionQueue::TransactionQueue()
    : m_front(nullptr), m_rear(nullptr), m_size(0)
{
}

TransactionQueue::~TransactionQueue() {
    clear();
}

void TransactionQueue::enqueue(const Transaction& transaction) {
    QueueNode* newNode = new QueueNode(transaction);

    if (m_rear == nullptr) {
        m_front = newNode;
        m_rear = newNode;
    } else {
        m_rear->next = newNode;
        m_rear = newNode;
    }

    m_size++;
}

Transaction TransactionQueue::dequeue() {
    if (isEmpty()) {
        throw std::runtime_error("Cannot dequeue from an empty queue");
    }

    QueueNode* temp = m_front;
    Transaction data = temp->data;

    m_front = m_front->next;

    if (m_front == nullptr) {
        m_rear = nullptr;
    }

    delete temp;
    m_size--;

    return data;
}

Transaction TransactionQueue::peek() const {
    if (isEmpty()) {
        throw std::runtime_error("Cannot peek an empty queue");
    }
    return m_front->data;
}

bool TransactionQueue::isEmpty() const {
    return m_size == 0;
}

int TransactionQueue::size() const {
    return m_size;
}

void TransactionQueue::clear() {
    while (!isEmpty()) {
        dequeue();
    }
}
