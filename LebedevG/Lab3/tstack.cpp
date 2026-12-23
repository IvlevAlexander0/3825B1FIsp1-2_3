#include "tstack.h"
#include <string>
#include <stdexcept>
#include <algorithm>

template <class T>
void TStack<T>::Resize(int newCapacity) {
    T* newData = new T[newCapacity];
    try {
        for (int i = 0; i < size; ++i) {
            newData[i] = data[i];
        }
    } catch (...) {
        delete[] newData;
        throw;
    }
    delete[] data;
    data = newData;
    capacity = newCapacity;
}

template <class T>
TStack<T>::TStack(int initialCapacity) : size(0), capacity(initialCapacity) {
    if (initialCapacity <= 0) {
        throw std::invalid_argument("Stack capacity must be positive");
    }
    data = new T[capacity];
}

template <class T>
TStack<T>::TStack(const TStack& other) : size(0), capacity(other.capacity) {
    if (capacity <= 0) {
        throw std::invalid_argument("Stack capacity must be positive");
    }
    data = new T[capacity];
    try {
        for (int i = 0; i < other.size; ++i) {
            data[i] = other.data[i];
            ++size;
        }
    } catch (...) {
        delete[] data;
        data = nullptr;
        throw;
    }
}

template <class T>
TStack<T>::~TStack() {
    delete[] data;
}

template <class T>
TStack<T>& TStack<T>::operator=(const TStack& other) {
    if (this == &other) return *this;

    T* tmp = new T[other.capacity];
    try {
        for (int i = 0; i < other.size; ++i) {
            tmp[i] = other.data[i];
        }
    } catch (...) {
        delete[] tmp;
        throw;
    }

    delete[] data;
    data = tmp;
    size = other.size;
    capacity = other.capacity;
    return *this;
}

template <class T>
void TStack<T>::Push(const T& value) {
    if (size == capacity) {
        Resize(capacity * 2);
    }
    data[size] = value;
    ++size;
}

template <class T>
T TStack<T>::Pop() {
    if (IsEmpty()) {
        throw std::underflow_error("Pop from empty stack");
    }
    return data[--size];
}

template <class T>
T& TStack<T>::Top() {
    if (IsEmpty()) {
        throw std::underflow_error("Top from empty stack");
    }
    return data[size - 1];
}

template <class T>
const T& TStack<T>::Top() const {
    if (IsEmpty()) {
        throw std::underflow_error("Top from empty stack");
    }
    return data[size - 1];
}

template <class T>
bool TStack<T>::IsEmpty() const {
    return size == 0;
}

template <class T>
int TStack<T>::GetSize() const {
    return size;
}

template <class T>
void TStack<T>::Clear() {
    size = 0;
}

template class TStack<int>;
template class TStack<double>;
template class TStack<char>;
template class TStack<std::string>;