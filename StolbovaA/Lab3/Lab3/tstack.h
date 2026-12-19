#pragma once
#include <stdexcept>

template <class T>
class TStack {
private:
    T* data;
    int capacity;
    int count;

    void Resize();
    static T* CopyArray(const T* src, int newCapacity, int n);

public:
    TStack();
    TStack(const TStack& s);
    ~TStack();
    TStack& operator=(const TStack& s);

    bool operator==(const TStack& s) const;
    bool operator!=(const TStack& s) const;

    int GetSize() const;
    bool IsEmpty() const;
    void Push(const T& value);
    T Pop();
    const T& Top() const;
    void Clear();
};

template <class T>
TStack<T>::TStack() : capacity(10), count(0) {
    data = new T[capacity];
}

template <class T>
TStack<T>::TStack(const TStack& s) : data(CopyArray(s.data, s.capacity, s.count)), capacity(s.capacity), count(s.count) {}

template <class T>
TStack<T>::~TStack() {
    delete[] data;
    data = nullptr;
}

template <class T>
TStack<T>& TStack<T>::operator=(const TStack& s) {
    if (this != &s) {
        T* newData = CopyArray(s.data, s.capacity, s.count);    // сначала копируем, потом удаляем старую память
        delete[] data;
        data = newData;
        capacity = s.capacity;
        count = s.count;
    }
    return *this;
}

template <class T>
bool TStack<T>::operator==(const TStack& s) const {
    if (count != s.count) {
        return false;
    }
    for (int i = 0; i < count; i++) {
        if (!(data[i] == s.data[i])) {
            return false;
        }
    }
    return true;
}

template <class T>
bool TStack<T>::operator!=(const TStack& s) const {
    return !(*this == s);
}

template <class T>
T* TStack<T>::CopyArray(const T* src, int newCapacity, int n) {
    T* result = new T[newCapacity];
    try {
        for (int i = 0; i < n; i++) {
            result[i] = src[i];
        }
    }
    catch (...) {
        delete[] result;
        throw;
    }
    return result;
}

template <class T>
void TStack<T>::Resize() {
    int newCapacity = capacity * 2;
    T* newData = CopyArray(data, newCapacity, count);
    delete[] data;
    data = newData;
    capacity = newCapacity;
}

template <class T>
int TStack<T>::GetSize() const {
    return count;
}

template <class T>
bool TStack<T>::IsEmpty() const {
    return count == 0;
}

template <class T>
void TStack<T>::Push(const T& value) {
    if (count == capacity) {
        Resize();
    }
    data[count] = value;
    count++;
}

template <class T>
T TStack<T>::Pop() {
    if (IsEmpty()) {
        throw std::out_of_range("Stack is empty");
    }
    count--;
    return data[count];
}

template <class T>
const T& TStack<T>::Top() const {
    if (IsEmpty()) {
        throw std::out_of_range("Stack is empty");
    }
    return data[count - 1];
}

template <class T>
void TStack<T>::Clear() {
    count = 0;
}
