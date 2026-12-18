#pragma once
#include <cstddef>
#include "core/VcsException.hpp"
#include "datastructures/MyArrayList.hpp"

template <typename T>
class BST {
private:
    struct Node {
        T value;
        Node* left;
        Node* right;
        Node(const T& v) : value(v), left(nullptr), right(nullptr) {}
    };

    Node* root;
    std::size_t count;

    Node* insertNode(Node* node, const T& value);
    Node* minNode(Node* node);
    Node* removeNode(Node* node, const T& value);
    Node* findNode(Node* node, const T& value) const;
    void inorderCollect(Node* node, MyArrayList<T>& out) const;
    void destroy(Node* node);

public:
    BST();
    ~BST();

    void insert(const T& value);
    bool remove(const T& value);
    bool search(const T& value) const;
    T* find(const T& value);
    const T* find(const T& value) const;
    MyArrayList<T> inorder() const;
    std::size_t size() const;
    bool isEmpty() const;
    void clear();
};

#include "datastructures/BST.tpp"