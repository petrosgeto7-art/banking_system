#include "LinkedList.h"

LinkedList::LinkedList()
    : m_head(nullptr), m_tail(nullptr), m_size(0)
{
}

LinkedList::~LinkedList() {
    clear();
}

void LinkedList::insert(const Account& account) {
    Node* newNode = new Node(account);

    if (m_head == nullptr) {
        m_head = newNode;
        m_tail = newNode;
    } else {
        m_tail->next = newNode;
        m_tail = newNode;
    }

    m_size++;
}

bool LinkedList::remove(int accountId) {
    if (m_head == nullptr) {
        return false;
    }

    if (m_head->data.getAccountId() == accountId) {
        Node* temp = m_head;
        m_head = m_head->next;

        if (m_head == nullptr) {
            m_tail = nullptr;
        }

        delete temp;
        m_size--;
        return true;
    }

    Node* prev = m_head;
    Node* current = m_head->next;

    while (current != nullptr) {
        if (current->data.getAccountId() == accountId) {
            prev->next = current->next;

            if (current == m_tail) {
                m_tail = prev;
            }

            delete current;
            m_size--;
            return true;
        }
        prev = current;
        current = current->next;
    }

    return false;
}

Account* LinkedList::search(int accountId) {
    Node* current = m_head;

    while (current != nullptr) {
        if (current->data.getAccountId() == accountId) {
            return &(current->data);
        }
        current = current->next;
    }

    return nullptr;
}

Account* LinkedList::searchByName(const QString& name) {
    Node* current = m_head;

    while (current != nullptr) {
        if (current->data.getName().compare(name, Qt::CaseInsensitive) == 0) {
            return &(current->data);
        }
        current = current->next;
    }

    return nullptr;
}

Node* LinkedList::getHead() const {
    return m_head;
}

int LinkedList::size() const {
    return m_size;
}

bool LinkedList::isEmpty() const {
    return m_size == 0;
}

QVector<Account> LinkedList::getAll() const {
    QVector<Account> accounts;
    accounts.reserve(m_size);

    Node* current = m_head;
    while (current != nullptr) {
        accounts.append(current->data);
        current = current->next;
    }

    return accounts;
}

void LinkedList::clear() {
    Node* current = m_head;
    while (current != nullptr) {
        Node* next = current->next;
        delete current;
        current = next;
    }
    m_head = nullptr;
    m_tail = nullptr;
    m_size = 0;
}

bool LinkedList::update(const Account& account) {
    Account* found = search(account.getAccountId());
    if (found != nullptr) {
        found->setName(account.getName());
        found->setBalance(account.getBalance());
        return true;
    }
    return false;
}
