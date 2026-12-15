#pragma once
#include <cstddef>
#include "core/VcsException.hpp"

class IndexOutOfBoundsException : public VcsException {
public:
    explicit IndexOutOfBoundsException(const std::string& msg = "Index out of bounds")
        : VcsException(msg) {}
    std::string getName() const override { return "IndexOutOfBoundsException"; }
};

template <typename T>
class MyArrayList {
private:
    T* data;
    std::size_t capacity;
    std::size_t length;

    void grow();

public:
    MyArrayList();
    explicit MyArrayList(std::size_t initialCapacity);
    MyArrayList(const MyArrayList<T>& other);
    MyArrayList<T>& operator=(const MyArrayList<T>& other);
    ~MyArrayList();

    void add(const T& value);
    void addAt(std::size_t index, const T& value);
    T& get(std::size_t index);
    const T& get(std::size_t index) const;
    void set(std::size_t index, const T& value);
    T removeAt(std::size_t index);
    bool remove(const T& value);
    int indexOf(const T& value) const;
    bool contains(const T& value) const;
    std::size_t size() const;
    std::size_t getCapacity() const;
    bool isEmpty() const;
    void clear();
};

#include "datastructures/MyArrayList.tpp"