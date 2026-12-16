#pragma once
#include <cstddef>
#include "core/VcsException.hpp"
#include "datastructures/MyArrayList.hpp"

class EmptyListException : public VcsException {
public:
    explicit EmptyListException(const std::string& msg = "List is empty")
        : VcsException(msg) {}
    std::string getName() const override { return "EmptyListException"; }
};

template <typename T>
class MyLinkedList {
private:
    struct Node {
        T value;
        Node* prev;
        Node* next;
        Node(const T& v) : value(v), prev(nullptr), next(nullptr) {}
    };

    Node* head;
    Node* tail;
    std::size_t length;

public:
    MyLinkedList();
    MyLinkedList(const MyLinkedList<T>& other);
    MyLinkedList<T>& operator=(const MyLinkedList<T>& other);
    ~MyLinkedList();

    void addLast(const T& value);
    void addFirst(const T& value);
    T removeFirst();
    T removeLast();
    T& getFirst();
    T& getLast();
    const T& getFirst() const;
    const T& getLast() const;
    T& get(std::size_t index);
    const T& get(std::size_t index) const;
    bool remove(const T& value);
    void clear();
    std::size_t size() const;
    bool isEmpty() const;
    MyArrayList<T> toArrayList() const;
};

#include "datastructures/MyLinkedList.tpp"