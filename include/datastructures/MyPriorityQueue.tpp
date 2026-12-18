#pragma once

template <typename T>
MyPriorityQueue<T>::MyPriorityQueue() {}

template <typename T>
void MyPriorityQueue<T>::siftUp(std::size_t index) {
    while (index > 0) {
        std::size_t parent = (index - 1) / 2;
        if (heap.get(parent) < heap.get(index)) {
            T temp = heap.get(parent);
            heap.set(parent, heap.get(index));
            heap.set(index, temp);
            index = parent;
        } else {
            break;
        }
    }
}

template <typename T>
void MyPriorityQueue<T>::siftDown(std::size_t index) {
    std::size_t n = heap.size();
    while (true) {
        std::size_t left = 2 * index + 1;
        std::size_t right = 2 * index + 2;
        std::size_t largest = index;
        if (left < n && heap.get(largest) < heap.get(left)) largest = left;
        if (right < n && heap.get(largest) < heap.get(right)) largest = right;
        if (largest == index) break;
        T temp = heap.get(index);
        heap.set(index, heap.get(largest));
        heap.set(largest, temp);
        index = largest;
    }
}

template <typename T>
void MyPriorityQueue<T>::push(const T& value) {
    heap.add(value);
    siftUp(heap.size() - 1);
}

template <typename T>
T MyPriorityQueue<T>::pop() {
    if (heap.isEmpty()) throw EmptyQueueException();
    T top = heap.get(0);
    std::size_t last = heap.size() - 1;
    if (last > 0) {
        heap.set(0, heap.get(last));
    }
    heap.removeAt(last);
    if (!heap.isEmpty()) siftDown(0);
    return top;
}

template <typename T>
const T& MyPriorityQueue<T>::peek() const {
    if (heap.isEmpty()) throw EmptyQueueException();
    return heap.get(0);
}

template <typename T>
std::size_t MyPriorityQueue<T>::size() const {
    return heap.size();
}

template <typename T>
bool MyPriorityQueue<T>::isEmpty() const {
    return heap.isEmpty();
}

template <typename T>
void MyPriorityQueue<T>::clear() {
    heap.clear();
}