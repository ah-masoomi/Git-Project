#pragma once
#include <cstddef>
#include "core/VcsException.hpp"
#include "datastructures/MyArrayList.hpp"

template <typename T>
class AVLTree {
private:
    struct Node {
        T value;
        int height;
        Node* left;
        Node* right;
        Node(const T& v) : value(v), height(1), left(nullptr), right(nullptr) {}
    };

    Node* root;
    std::size_t count;

    int getHeight(Node* node) const;
    int getBalance(Node* node) const;
    Node* rotateRight(Node* node);
    Node* rotateLeft(Node* node);
    Node* insertNode(Node* node, const T& value);
    Node* minNode(Node* node);
    Node* removeNode(Node* node, const T& value);
    Node* findNode(Node* node, const T& value) const;
    void inorderCollect(Node* node, MyArrayList<T>& out) const;
    void destroy(Node* node);

public:
    AVLTree();
    ~AVLTree();

    void insert(const T& value);
    bool remove(const T& value);
    bool search(const T& value) const;
    T* find(const T& value);
    const T* find(const T& value) const;
    MyArrayList<T> inorder() const;
    std::size_t size() const;
    bool isEmpty() const;
    void clear();
    int height() const;
};

#include "datastructures/AVLTree.tpp"