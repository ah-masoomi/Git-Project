#pragma once
#include <cstddef>
#include <cstdint>
#include <string>
#include "core/VcsException.hpp"
#include "datastructures/MyArrayList.hpp"

class KeyNotFoundException : public VcsException {
public:
    explicit KeyNotFoundException(const std::string& msg = "Key not found")
        : VcsException(msg) {}
    std::string getName() const override { return "KeyNotFoundException"; }
};

template <typename K, typename V>
class MyHashMap {
private:
    struct Node {
        K key;
        V value;
        Node* next;
        Node(const K& k, const V& v) : key(k), value(v), next(nullptr) {}
    };

    Node** buckets;
    std::size_t bucketCount;
    std::size_t elementCount;

    std::size_t hashKey(const K& key) const;
    void rehash();
    void clearBuckets();

public:
    MyHashMap();
    explicit MyHashMap(std::size_t initialCapacity);
    MyHashMap(const MyHashMap<K, V>& other);
    MyHashMap<K, V>& operator=(const MyHashMap<K, V>& other);
    ~MyHashMap();

    void put(const K& key, const V& value);
    V& get(const K& key);
    const V& get(const K& key) const;
    bool containsKey(const K& key) const;
    bool remove(const K& key);
    std::size_t size() const;
    bool isEmpty() const;
    void clear();
    MyArrayList<K> keys() const;
    MyArrayList<V> values() const;
};

template <>
inline std::size_t MyHashMap<std::string, std::string>::hashKey(const std::string& key) const {
    std::size_t hash = 1469598103934665603ULL;
    for (std::size_t i = 0; i < key.size(); ++i) {
        hash ^= static_cast<unsigned char>(key[i]);
        hash *= 1099511628211ULL;
    }
    return hash;
}

#include "datastructures/MyHashMap.tpp"