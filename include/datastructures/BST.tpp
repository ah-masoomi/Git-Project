#pragma once

template <typename T>
BST<T>::BST() : root(nullptr), count(0) {}

template <typename T>
BST<T>::~BST() {
    destroy(root);
}

template <typename T>
void BST<T>::destroy(Node* node) {
    if (!node) return;
    destroy(node->left);
    destroy(node->right);
    delete node;
}

template <typename T>
typename BST<T>::Node* BST<T>::insertNode(Node* node, const T& value) {
    if (!node) {
        ++count;
        return new Node(value);
    }
    if (value < node->value) node->left = insertNode(node->left, value);
    else if (node->value < value) node->right = insertNode(node->right, value);
    return node;
}

template <typename T>
void BST<T>::insert(const T& value) {
    root = insertNode(root, value);
}

template <typename T>
typename BST<T>::Node* BST<T>::minNode(Node* node) {
    while (node && node->left) node = node->left;
    return node;
}

template <typename T>
typename BST<T>::Node* BST<T>::removeNode(Node* node, const T& value) {
    if (!node) return nullptr;
    if (value < node->value) {
        node->left = removeNode(node->left, value);
    } else if (node->value < value) {
        node->right = removeNode(node->right, value);
    } else {
        if (!node->left && !node->right) {
            delete node;
            --count;
            return nullptr;
        }
        if (!node->left) {
            Node* right = node->right;
            delete node;
            --count;
            return right;
        }
        if (!node->right) {
            Node* left = node->left;
            delete node;
            --count;
            return left;
        }
        Node* successor = minNode(node->right);
        node->value = successor->value;
        node->right = removeNode(node->right, successor->value);
    }
    return node;
}

template <typename T>
bool BST<T>::remove(const T& value) {
    if (!search(value)) return false;
    root = removeNode(root, value);
    return true;
}

template <typename T>
typename BST<T>::Node* BST<T>::findNode(Node* node, const T& value) const {
    while (node) {
        if (value < node->value) node = node->left;
        else if (node->value < value) node = node->right;
        else return node;
    }
    return nullptr;
}

template <typename T>
bool BST<T>::search(const T& value) const {
    return findNode(root, value) != nullptr;
}

template <typename T>
T* BST<T>::find(const T& value) {
    Node* node = findNode(root, value);
    return node ? &node->value : nullptr;
}

template <typename T>
const T* BST<T>::find(const T& value) const {
    Node* node = findNode(root, value);
    return node ? &node->value : nullptr;
}

template <typename T>
void BST<T>::inorderCollect(Node* node, MyArrayList<T>& out) const {
    if (!node) return;
    inorderCollect(node->left, out);
    out.add(node->value);
    inorderCollect(node->right, out);
}

template <typename T>
MyArrayList<T> BST<T>::inorder() const {
    MyArrayList<T> result;
    inorderCollect(root, result);
    return result;
}

template <typename T>
std::size_t BST<T>::size() const { return count; }

template <typename T>
bool BST<T>::isEmpty() const { return count == 0; }

template <typename T>
void BST<T>::clear() {
    destroy(root);
    root = nullptr;
    count = 0;
}