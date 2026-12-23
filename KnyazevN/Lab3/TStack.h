#pragma once

#include <cstddef>
#include <stdexcept>

template <class T>
class TStack {
private:
    T* arr;
    size_t cap;
    size_t len;

    // расширение массива при нехватке места
    void resize(size_t new_cap) {
        T* tmp = new T[new_cap];
        try {
            for (size_t i = 0; i < len; ++i) {
                tmp[i] = arr[i];
            }
        }
        catch (...) {
            delete[] tmp;
            throw;
        }
        delete[] arr;
        arr = tmp;
        cap = new_cap;
    }

public:
    TStack(size_t n = 16) {
        cap = (n == 0) ? 1 : n;
        len = 0;
        arr = new T[cap];
    }

    TStack(const TStack& other) {
        cap = other.cap;
        len = other.len;
        arr = new T[cap];
        try {
            for (size_t i = 0; i < len; ++i) {
                arr[i] = other.arr[i];
            }
        }
        catch (...) {
            delete[] arr;
            throw;
        }
    }

    TStack& operator=(const TStack& other) {
        if (this == &other) return *this;
        T* tmp = new T[other.cap];
        try {
            for (size_t i = 0; i < other.len; ++i) {
                tmp[i] = other.arr[i];
            }
        }
        catch (...) {
            delete[] tmp;
            throw;
        }
        delete[] arr;
        arr = tmp;
        cap = other.cap;
        len = other.len;
        return *this;
    }

    ~TStack() {
        delete[] arr;
    }

    bool empty() const { return len == 0; }
    size_t size() const { return len; }

    void push(const T& val) {
        if (len == cap) {
            resize(cap * 2);
        }
        arr[len] = val;
        ++len;
    }

    void pop() {
        if (empty()) throw std::underflow_error("Stack is empty");
        --len;
    }

    T& top() {
        if (empty()) throw std::underflow_error("Stack is empty");
        return arr[len - 1];
    }

    const T& top() const {
        if (empty()) throw std::underflow_error("Stack is empty");
        return arr[len - 1];
    }

    void clear() { len = 0; }

    bool operator==(const TStack& rhs) const {
        if (len != rhs.len) return false;
        for (size_t i = 0; i < len; ++i) {
            if (!(arr[i] == rhs.arr[i])) return false;
        }
        return true;
    }

    bool operator!=(const TStack& rhs) const {
        return !(*this == rhs);
    }
};