#pragma once
#include <cstddef>
#include "core/VcsException.hpp"
#include "datastructures/MyArrayList.hpp"

class EmptyQueueException : public VcsException {
public:
    explicit EmptyQueueException(const std::string& msg = "Priority queue is empty")
        : VcsException(msg) {}
    std::string getName() const override { return "EmptyQueueException"; }
};

template <typename T>
class MyPriorityQueue {
private:
    MyArrayList<T> heap;

    void siftUp(std::size_t index);
    void siftDown(std::size_t index);

public:
    MyPriorityQueue();
    void push(const T& value);
    T pop();
    const T& peek() const;
    std::size_t size() const;
    bool isEmpty() const;
    void clear();
};

#include "datastructures/MyPriorityQueue.tpp"