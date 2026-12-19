#pragma once
#include <type_traits>

template <typename K, typename V>
MyHashMap<K, V>::MyHashMap() : buckets(nullptr), bucketCount(16), elementCount(0) {
    buckets = new Node*[bucketCount];
    for (std::size_t i = 0; i < bucketCount; ++i) buckets[i] = nullptr;
}

template <typename K, typename V>
MyHashMap<K, V>::MyHashMap(std::size_t initialCapacity)
    : buckets(nullptr), bucketCount(initialCapacity > 0 ? initialCapacity : 16), elementCount(0) {
    buckets = new Node*[bucketCount];
    for (std::size_t i = 0; i < bucketCount; ++i) buckets[i] = nullptr;
}

template <typename K, typename V>
MyHashMap<K, V>::MyHashMap(const MyHashMap<K, V>& other)
    : buckets(nullptr), bucketCount(other.bucketCount), elementCount(0) {
    buckets = new Node*[bucketCount];
    for (std::size_t i = 0; i < bucketCount; ++i) buckets[i] = nullptr;
    for (std::size_t i = 0; i < other.bucketCount; ++i) {
        Node* cur = other.buckets[i];
        while (cur) {
            put(cur->key, cur->value);
            cur = cur->next;
        }
    }
}

template <typename K, typename V>
MyHashMap<K, V>& MyHashMap<K, V>::operator=(const MyHashMap<K, V>& other) {
    if (this == &other) return *this;
    clearBuckets();
    delete[] buckets;
    bucketCount = other.bucketCount;
    elementCount = 0;
    buckets = new Node*[bucketCount];
    for (std::size_t i = 0; i < bucketCount; ++i) buckets[i] = nullptr;
    for (std::size_t i = 0; i < other.bucketCount; ++i) {
        Node* cur = other.buckets[i];
        while (cur) {
            put(cur->key, cur->value);
            cur = cur->next;
        }
    }
    return *this;
}

template <typename K, typename V>
MyHashMap<K, V>::~MyHashMap() {
    clearBuckets();
    delete[] buckets;
}

template <typename K, typename V>
void MyHashMap<K, V>::clearBuckets() {
    for (std::size_t i = 0; i < bucketCount; ++i) {
        Node* cur = buckets[i];
        while (cur) {
            Node* next = cur->next;
            delete cur;
            cur = next;
        }
        buckets[i] = nullptr;
    }
    elementCount = 0;
}

template <typename K, typename V>
void MyHashMap<K, V>::rehash() {
    std::size_t newCount = bucketCount * 2;
    Node** newBuckets = new Node*[newCount];
    for (std::size_t i = 0; i < newCount; ++i) newBuckets[i] = nullptr;
    for (std::size_t i = 0; i < bucketCount; ++i) {
        Node* cur = buckets[i];
        while (cur) {
            Node* next = cur->next;
            std::size_t idx = hashKey(cur->key) % newCount;
            cur->next = newBuckets[idx];
            newBuckets[idx] = cur;
            cur = next;
        }
    }
    delete[] buckets;
    buckets = newBuckets;
    bucketCount = newCount;
}

template <typename K, typename V>
void MyHashMap<K, V>::put(const K& key, const V& value) {
    std::size_t idx = hashKey(key) % bucketCount;
    Node* cur = buckets[idx];
    while (cur) {
        if (cur->key == key) {
            cur->value = value;
            return;
        }
        cur = cur->next;
    }
    Node* node = new Node(key, value);
    node->next = buckets[idx];
    buckets[idx] = node;
    ++elementCount;
    if (elementCount > bucketCount * 2) rehash();
}

template <typename K, typename V>
V& MyHashMap<K, V>::get(const K& key) {
    std::size_t idx = hashKey(key) % bucketCount;
    Node* cur = buckets[idx];
    while (cur) {
        if (cur->key == key) return cur->value;
        cur = cur->next;
    }
    throw KeyNotFoundException();
}

template <typename K, typename V>
const V& MyHashMap<K, V>::get(const K& key) const {
    std::size_t idx = hashKey(key) % bucketCount;
    Node* cur = buckets[idx];
    while (cur) {
        if (cur->key == key) return cur->value;
        cur = cur->next;
    }
    throw KeyNotFoundException();
}

template <typename K, typename V>
bool MyHashMap<K, V>::containsKey(const K& key) const {
    std::size_t idx = hashKey(key) % bucketCount;
    Node* cur = buckets[idx];
    while (cur) {
        if (cur->key == key) return true;
        cur = cur->next;
    }
    return false;
}

template <typename K, typename V>
bool MyHashMap<K, V>::remove(const K& key) {
    std::size_t idx = hashKey(key) % bucketCount;
    Node* cur = buckets[idx];
    Node* prev = nullptr;
    while (cur) {
        if (cur->key == key) {
            if (prev) prev->next = cur->next;
            else buckets[idx] = cur->next;
            delete cur;
            --elementCount;
            return true;
        }
        prev = cur;
        cur = cur->next;
    }
    return false;
}

template <typename K, typename V>
std::size_t MyHashMap<K, V>::size() const { return elementCount; }

template <typename K, typename V>
bool MyHashMap<K, V>::isEmpty() const { return elementCount == 0; }

template <typename K, typename V>
void MyHashMap<K, V>::clear() { clearBuckets(); }

template <typename K, typename V>
MyArrayList<K> MyHashMap<K, V>::keys() const {
    MyArrayList<K> result;
    for (std::size_t i = 0; i < bucketCount; ++i) {
        Node* cur = buckets[i];
        while (cur) {
            result.add(cur->key);
            cur = cur->next;
        }
    }
    return result;
}

template <typename K, typename V>
MyArrayList<V> MyHashMap<K, V>::values() const {
    MyArrayList<V> result;
    for (std::size_t i = 0; i < bucketCount; ++i) {
        Node* cur = buckets[i];
        while (cur) {
            result.add(cur->value);
            cur = cur->next;
        }
    }
    return result;
}

template <typename K, typename V>
std::size_t MyHashMap<K, V>::hashKey(const K& key) const {
    if constexpr (std::is_same_v<K, std::string>) {
        std::size_t hash = 1469598103934665603ULL;
        for (std::size_t i = 0; i < key.size(); ++i) {
            hash ^= static_cast<unsigned char>(key[i]);
            hash *= 1099511628211ULL;
        }
        return hash;
    } else {
        return static_cast<std::size_t>(key);
    }
}