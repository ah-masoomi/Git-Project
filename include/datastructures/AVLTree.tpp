#pragma once

template <typename T>
AVLTree<T>::AVLTree() : root(nullptr), count(0) {}

template <typename T>
AVLTree<T>::~AVLTree() {
    destroy(root);
}

template <typename T>
void AVLTree<T>::destroy(Node* node) {
    if (!node) return;
    destroy(node->left);
    destroy(node->right);
    delete node;
}

template <typename T>
int AVLTree<T>::getHeight(Node* node) const {
    return node ? node->height : 0;
}

template <typename T>
int AVLTree<T>::getBalance(Node* node) const {
    return node ? getHeight(node->left) - getHeight(node->right) : 0;
}

template <typename T>
typename AVLTree<T>::Node* AVLTree<T>::rotateRight(Node* y) {
    Node* x = y->left;
    Node* t2 = x->right;
    x->right = y;
    y->left = t2;
    int hLeft = getHeight(y->left);
    int hRight = getHeight(y->right);
    y->height = 1 + (hLeft > hRight ? hLeft : hRight);
    hLeft = getHeight(x->left);
    hRight = getHeight(x->right);
    x->height = 1 + (hLeft > hRight ? hLeft : hRight);
    return x;
}

template <typename T>
typename AVLTree<T>::Node* AVLTree<T>::rotateLeft(Node* x) {
    Node* y = x->right;
    Node* t2 = y->left;
    y->left = x;
    x->right = t2;
    int hLeft = getHeight(x->left);
    int hRight = getHeight(x->right);
    x->height = 1 + (hLeft > hRight ? hLeft : hRight);
    hLeft = getHeight(y->left);
    hRight = getHeight(y->right);
    y->height = 1 + (hLeft > hRight ? hLeft : hRight);
    return y;
}

template <typename T>
typename AVLTree<T>::Node* AVLTree<T>::insertNode(Node* node, const T& value) {
    if (!node) {
        ++count;
        return new Node(value);
    }
    if (value < node->value) node->left = insertNode(node->left, value);
    else if (node->value < value) node->right = insertNode(node->right, value);
    else return node;

    int hLeft = getHeight(node->left);
    int hRight = getHeight(node->right);
    node->height = 1 + (hLeft > hRight ? hLeft : hRight);

    int balance = getBalance(node);
    if (balance > 1 && value < node->left->value) return rotateRight(node);
    if (balance < -1 && node->right->value < value) return rotateLeft(node);
    if (balance > 1 && node->left->value < value) {
        node->left = rotateLeft(node->left);
        return rotateRight(node);
    }
    if (balance < -1 && value < node->right->value) {
        node->right = rotateRight(node->right);
        return rotateLeft(node);
    }
    return node;
}

template <typename T>
void AVLTree<T>::insert(const T& value) {
    root = insertNode(root, value);
}

template <typename T>
typename AVLTree<T>::Node* AVLTree<T>::minNode(Node* node) {
    while (node && node->left) node = node->left;
    return node;
}

template <typename T>
typename AVLTree<T>::Node* AVLTree<T>::removeNode(Node* node, const T& value) {
    if (!node) return nullptr;
    if (value < node->value) node->left = removeNode(node->left, value);
    else if (node->value < value) node->right = removeNode(node->right, value);
    else {
        if (!node->left || !node->right) {
            Node* child = node->left ? node->left : node->right;
            delete node;
            --count;
            node = child;
        } else {
            Node* successor = minNode(node->right);
            node->value = successor->value;
            node->right = removeNode(node->right, successor->value);
        }
    }
    if (!node) return nullptr;

    int hLeft = getHeight(node->left);
    int hRight = getHeight(node->right);
    node->height = 1 + (hLeft > hRight ? hLeft : hRight);

    int balance = getBalance(node);
    if (balance > 1 && getBalance(node->left) >= 0) return rotateRight(node);
    if (balance > 1 && getBalance(node->left) < 0) {
        node->left = rotateLeft(node->left);
        return rotateRight(node);
    }
    if (balance < -1 && getBalance(node->right) <= 0) return rotateLeft(node);
    if (balance < -1 && getBalance(node->right) > 0) {
        node->right = rotateRight(node->right);
        return rotateLeft(node);
    }
    return node;
}

template <typename T>
bool AVLTree<T>::remove(const T& value) {
    if (!search(value)) return false;
    root = removeNode(root, value);
    return true;
}

template <typename T>
typename AVLTree<T>::Node* AVLTree<T>::findNode(Node* node, const T& value) const {
    while (node) {
        if (value < node->value) node = node->left;
        else if (node->value < value) node = node->right;
        else return node;
    }
    return nullptr;
}

template <typename T>
bool AVLTree<T>::search(const T& value) const {
    return findNode(root, value) != nullptr;
}

template <typename T>
T* AVLTree<T>::find(const T& value) {
    Node* node = findNode(root, value);
    return node ? &node->value : nullptr;
}

template <typename T>
const T* AVLTree<T>::find(const T& value) const {
    Node* node = findNode(root, value);
    return node ? &node->value : nullptr;
}

template <typename T>
void AVLTree<T>::inorderCollect(Node* node, MyArrayList<T>& out) const {
    if (!node) return;
    inorderCollect(node->left, out);
    out.add(node->value);
    inorderCollect(node->right, out);
}

template <typename T>
MyArrayList<T> AVLTree<T>::inorder() const {
    MyArrayList<T> result;
    inorderCollect(root, result);
    return result;
}

template <typename T>
std::size_t AVLTree<T>::size() const { return count; }

template <typename T>
bool AVLTree<T>::isEmpty() const { return count == 0; }

template <typename T>
void AVLTree<T>::clear() {
    destroy(root);
    root = nullptr;
    count = 0;
}

template <typename T>
int AVLTree<T>::height() const {
    return getHeight(root);
}