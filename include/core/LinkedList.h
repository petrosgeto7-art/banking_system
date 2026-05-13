#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include "Account.h"
#include <QVector>

struct Node {
    Account data;
    Node*   next;
    Node(const Account& account) : data(account), next(nullptr) {}
};

class LinkedList {
private:
    Node* m_head;
    Node* m_tail;
    int   m_size;

public:
    LinkedList();
    ~LinkedList();

    void insert(const Account& account);
    bool remove(int accountId);

    Account* search(int accountId);
    Account* searchByName(const QString& name);

    Node* getHead() const;
    int   size()    const;
    bool  isEmpty() const;

    QVector<Account> getAll() const;

    void clear();
    bool update(const Account& account);
};

#endif
