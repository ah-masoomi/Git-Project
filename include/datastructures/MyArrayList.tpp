#pragma once

template <typename T>
MyArrayList<T>::MyArrayList() : data(nullptr), capacity(0), length(0) {}

template <typename T>
MyArrayList<T>::MyArrayList(std::size_t initialCapacity)
    : data(nullptr), capacity(initialCapacity), length(0) {
    if (capacity > 0) {
        data = new T[capacity];
    }
}

template <typename T>
MyArrayList<T>::MyArrayList(const MyArrayList<T>& other)
    : data(nullptr), capacity(other.capacity), length(other.length) {
    if (capacity > 0) {
        data = new T[capacity];
        for (std::size_t i = 0; i < length; ++i) {
            data[i] = other.data[i];
        }
    }
}

template <typename T>
MyArrayList<T>& MyArrayList<T>::operator=(const MyArrayList<T>& other) {
    if (this == &other) return *this;
    delete[] data;
    capacity = other.capacity;
    length = other.length;
    data = capacity > 0 ? new T[capacity] : nullptr;
    for (std::size_t i = 0; i < length; ++i) {
        data[i] = other.data[i];
    }
    return *this;
}

template <typename T>
MyArrayList<T>::~MyArrayList() {
    delete[] data;
}

template <typename T>
void MyArrayList<T>::grow() {
    std::size_t newCapacity = capacity == 0 ? 4 : capacity * 2;
    T* newData = new T[newCapacity];
    for (std::size_t i = 0; i < length; ++i) {
        newData[i] = data[i];
    }
    delete[] data;
    data = newData;
    capacity = newCapacity;
}

template <typename T>
void MyArrayList<T>::add(const T& value) {
    if (length == capacity) grow();
    data[length++] = value;
}

template <typename T>
void MyArrayList<T>::addAt(std::size_t index, const T& value) {
    if (index > length) throw IndexOutOfBoundsException();
    if (length == capacity) grow();
    for (std::size_t i = length; i > index; --i) {
        data[i] = data[i - 1];
    }
    data[index] = value;
    ++length;
}

template <typename T>
T& MyArrayList<T>::get(std::size_t index) {
    if (index >= length) throw IndexOutOfBoundsException();
    return data[index];
}

template <typename T>
const T& MyArrayList<T>::get(std::size_t index) const {
    if (index >= length) throw IndexOutOfBoundsException();
    return data[index];
}

template <typename T>
void MyArrayList<T>::set(std::size_t index, const T& value) {
    if (index >= length) throw IndexOutOfBoundsException();
    data[index] = value;
}

template <typename T>
T MyArrayList<T>::removeAt(std::size_t index) {
    if (index >= length) throw IndexOutOfBoundsException();
    T removed = data[index];
    for (std::size_t i = index; i < length - 1; ++i) {
        data[i] = data[i + 1];
    }
    --length;
    return removed;
}

template <typename T>
bool MyArrayList<T>::remove(const T& value) {
    int idx = indexOf(value);
    if (idx < 0) return false;
    removeAt(static_cast<std::size_t>(idx));
    return true;
}

template <typename T>
int MyArrayList<T>::indexOf(const T& value) const {
    for (std::size_t i = 0; i < length; ++i) {
        if (data[i] == value) return static_cast<int>(i);
    }
    return -1;
}

template <typename T>
bool MyArrayList<T>::contains(const T& value) const {
    return indexOf(value) >= 0;
}

template <typename T>
std::size_t MyArrayList<T>::size() const {
    return length;
}

template <typename T>
std::size_t MyArrayList<T>::getCapacity() const {
    return capacity;
}

template <typename T>
bool MyArrayList<T>::isEmpty() const {
    return length == 0;
}

template <typename T>
void MyArrayList<T>::clear() {
    length = 0;
}