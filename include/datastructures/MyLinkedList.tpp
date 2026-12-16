#pragma once

template <typename T>
MyLinkedList<T>::MyLinkedList() : head(nullptr), tail(nullptr), length(0) {}

template <typename T>
MyLinkedList<T>::MyLinkedList(const MyLinkedList<T>& other)
    : head(nullptr), tail(nullptr), length(0) {
    Node* cur = other.head;
    while (cur) {
        addLast(cur->value);
        cur = cur->next;
    }
}

template <typename T>
MyLinkedList<T>& MyLinkedList<T>::operator=(const MyLinkedList<T>& other) {
    if (this == &other) return *this;
    clear();
    Node* cur = other.head;
    while (cur) {
        addLast(cur->value);
        cur = cur->next;
    }
    return *this;
}

template <typename T>
MyLinkedList<T>::~MyLinkedList() {
    clear();
}

template <typename T>
void MyLinkedList<T>::addLast(const T& value) {
    Node* node = new Node(value);
    if (!tail) {
        head = tail = node;
    } else {
        node->prev = tail;
        tail->next = node;
        tail = node;
    }
    ++length;
}

template <typename T>
void MyLinkedList<T>::addFirst(const T& value) {
    Node* node = new Node(value);
    if (!head) {
        head = tail = node;
    } else {
        node->next = head;
        head->prev = node;
        head = node;
    }
    ++length;
}

template <typename T>
T MyLinkedList<T>::removeFirst() {
    if (!head) throw EmptyListException();
    Node* old = head;
    T value = old->value;
    head = old->next;
    if (head) head->prev = nullptr;
    else tail = nullptr;
    delete old;
    --length;
    return value;
}

template <typename T>
T MyLinkedList<T>::removeLast() {
    if (!tail) throw EmptyListException();
    Node* old = tail;
    T value = old->value;
    tail = old->prev;
    if (tail) tail->next = nullptr;
    else head = nullptr;
    delete old;
    --length;
    return value;
}

template <typename T>
T& MyLinkedList<T>::getFirst() {
    if (!head) throw EmptyListException();
    return head->value;
}

template <typename T>
T& MyLinkedList<T>::getLast() {
    if (!tail) throw EmptyListException();
    return tail->value;
}

template <typename T>
const T& MyLinkedList<T>::getFirst() const {
    if (!head) throw EmptyListException();
    return head->value;
}

template <typename T>
const T& MyLinkedList<T>::getLast() const {
    if (!tail) throw EmptyListException();
    return tail->value;
}

template <typename T>
T& MyLinkedList<T>::get(std::size_t index) {
    if (index >= length) throw IndexOutOfBoundsException();
    Node* cur = head;
    for (std::size_t i = 0; i < index; ++i) cur = cur->next;
    return cur->value;
}

template <typename T>
const T& MyLinkedList<T>::get(std::size_t index) const {
    if (index >= length) throw IndexOutOfBoundsException();
    Node* cur = head;
    for (std::size_t i = 0; i < index; ++i) cur = cur->next;
    return cur->value;
}

template <typename T>
bool MyLinkedList<T>::remove(const T& value) {
    Node* cur = head;
    while (cur) {
        if (cur->value == value) {
            if (cur->prev) cur->prev->next = cur->next;
            else head = cur->next;
            if (cur->next) cur->next->prev = cur->prev;
            else tail = cur->prev;
            delete cur;
            --length;
            return true;
        }
        cur = cur->next;
    }
    return false;
}

template <typename T>
void MyLinkedList<T>::clear() {
    Node* cur = head;
    while (cur) {
        Node* next = cur->next;
        delete cur;
        cur = next;
    }
    head = tail = nullptr;
    length = 0;
}

template <typename T>
std::size_t MyLinkedList<T>::size() const { return length; }

template <typename T>
bool MyLinkedList<T>::isEmpty() const { return length == 0; }

template <typename T>
MyArrayList<T> MyLinkedList<T>::toArrayList() const {
    MyArrayList<T> result;
    Node* cur = head;
    while (cur) {
        result.add(cur->value);
        cur = cur->next;
    }
    return result;
}