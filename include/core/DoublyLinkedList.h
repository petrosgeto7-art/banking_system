w/*
 * DoublyLinkedList.h — Template Doubly Linked List
 * ===================================================
 * Custom implementation for storing particles and fields.
 *
 * Why Linked List instead of std::vector?
 *   1. O(1) deletion by node pointer — particles removed mid-simulation
 *      don't require shifting elements.
 *   2. O(1) insertion at head/tail — particles spawned frequently.
 *   3. Demonstrates data structure mastery (academic requirement).
 *   4. std::vector is O(n) deletion from middle, O(1) amortized push_back.
 *
 * Complexity Analysis:
 *   append():       O(1)
 *   prepend():      O(1)
 *   removeNode():   O(1) given pointer
 *   removeById():   O(n) — linear search
 *   size():         O(1) — tracked counter
 *   iteration:      O(n) — full traversal via begin()/end()
 *
 * Template allows reuse for Particle*, AntigravityField*, etc.
 * Header-only because C++ templates must be defined where instantiated.
 */
#ifndef DOUBLY_LINKED_LIST_H
#define DOUBLY_LINKED_LIST_H

#include <functional>
#include <stdexcept>
#include <vector>

template <typename T>
class DoublyLinkedList {
public:
    struct Node {
        T data;
        Node* prev;
        Node* next;

        Node(const T& data) : data(data), prev(nullptr), next(nullptr) {}
    };

private:
    Node* head_;
    Node* tail_;
    int   size_;

public:
    DoublyLinkedList() : head_(nullptr), tail_(nullptr), size_(0) {}

    ~DoublyLinkedList() {
        clear();
    }

    DoublyLinkedList(const DoublyLinkedList&) = delete;
    DoublyLinkedList& operator=(const DoublyLinkedList&) = delete;

    DoublyLinkedList(DoublyLinkedList&& other) noexcept
        : head_(other.head_), tail_(other.tail_), size_(other.size_) {
        other.head_ = other.tail_ = nullptr;
        other.size_ = 0;
    }

    DoublyLinkedList& operator=(DoublyLinkedList&& other) noexcept {
        if (this != &other) {
            clear();
            head_ = other.head_; tail_ = other.tail_; size_ = other.size_;
            other.head_ = other.tail_ = nullptr; other.size_ = 0;
        }
        return *this;
    }

    /** Append at tail. O(1). Returns pointer to created node. */
    Node* append(const T& data) {
        Node* node = new Node(data);
        if (!tail_) {
            head_ = tail_ = node;
        } else {
            node->prev = tail_;
            tail_->next = node;
            tail_ = node;
        }
        size_++;
        return node;
    }

    /** Prepend at head. O(1). */
    Node* prepend(const T& data) {
        Node* node = new Node(data);
        if (!head_) {
            head_ = tail_ = node;
        } else {
            node->next = head_;
            head_->prev = node;
            head_ = node;
        }
        size_++;
        return node;
    }

    /** Remove by node pointer. O(1) — the key advantage over arrays. */
    void removeNode(Node* node) {
        if (!node) return;

        if (node->prev) node->prev->next = node->next;
        else            head_ = node->next;

        if (node->next) node->next->prev = node->prev;
        else            tail_ = node->prev;

        delete node;
        size_--;
    }

    /** Remove first element matching predicate. O(n) search. */
    bool removeIf(std::function<bool(const T&)> predicate) {
        Node* cur = head_;
        while (cur) {
            if (predicate(cur->data)) {
                removeNode(cur);
                return true;
            }
            cur = cur->next;
        }
        return false;
    }

    /** Remove all elements. O(n). */
    void clear() {
        Node* cur = head_;
        while (cur) {
            Node* next = cur->next;
            delete cur;
            cur = next;
        }
        head_ = tail_ = nullptr;
        size_ = 0;
    }

    T& front() { return head_->data; }
    T& back()  { return tail_->data; }
    int size() const { return size_; }
    bool empty() const { return size_ == 0; }

    /** Find element matching predicate. O(n). Returns nullptr if not found. */
    T* find(std::function<bool(const T&)> predicate) {
        Node* cur = head_;
        while (cur) {
            if (predicate(cur->data)) return &(cur->data);
            cur = cur->next;
        }
        return nullptr;
    }

    /** Convert to std::vector for indexed access (e.g., physics pairwise loop). O(n). */
    std::vector<T> toVector() const {
        std::vector<T> result;
        result.reserve(size_);
        Node* cur = head_;
        while (cur) {
            result.push_back(cur->data);
            cur = cur->next;
        }
        return result;
    }

    class Iterator {
        Node* current_;
    public:
        Iterator(Node* node) : current_(node) {}
        T& operator*()  { return current_->data; }
        T* operator->() { return &(current_->data); }
        Iterator& operator++() { current_ = current_->next; return *this; }
        bool operator!=(const Iterator& other) const { return current_ != other.current_; }
        bool operator==(const Iterator& other) const { return current_ == other.current_; }
    };

    class ConstIterator {
        const Node* current_;
    public:
        ConstIterator(const Node* node) : current_(node) {}
        const T& operator*()  const { return current_->data; }
        const T* operator->() const { return &(current_->data); }
        ConstIterator& operator++() { current_ = current_->next; return *this; }
        bool operator!=(const ConstIterator& other) const { return current_ != other.current_; }
    };

    Iterator begin() { return Iterator(head_); }
    Iterator end()   { return Iterator(nullptr); }
    ConstIterator begin() const { return ConstIterator(head_); }
    ConstIterator end()   const { return ConstIterator(nullptr); }
};

#endif
