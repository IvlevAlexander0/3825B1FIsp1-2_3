#pragma once
#include <stdexcept>


template <typename T>
class TStack {
private:
    T* data_;
    size_t sz_;
    size_t top_;

public:
    explicit TStack(size_t sz = 64)
        : data_(nullptr), sz_(sz), top_(0) {
        if (sz_ == 0) {
            throw std::invalid_argument("Capacity must be greater than zero");
        }
        data_ = new T[sz_];
    }

    TStack(const TStack& other)
        : data_(new T[other.sz_]), sz_(other.sz_), top_(other.top_) {
        for (size_t i = 0; i < top_; ++i) {
            data_[i] = other.data_[i];
        }
    }

    TStack& operator=(const TStack& other) {
        if (this != &other) {
            T* new_data = new T[other.sz_];
            for (size_t i = 0; i < other.top_; ++i) {
                new_data[i] = other.data_[i];
            }
            delete[] data_;
            data_ = new_data;
            sz_ = other.sz_;
            top_ = other.top_;
        }
        return *this;
    }

    ~TStack() {
        delete[] data_;
    }

    bool IsEmpty() const noexcept {
        return top_ == 0;
    }

    bool IsFull() const noexcept {
        return top_ == sz_;
    }

    size_t Size() const noexcept {
        return top_;
    }

    size_t Capacity() const noexcept {
        return sz_;
    }

    void Clear() noexcept {
        top_ = 0;
    }

    void Push(const T& value) {
        if (IsFull()) {
            throw std::overflow_error("Stack overflow");
        }
        data_[top_++] = value;
    }

    T Pop() {
        if (IsEmpty()) {
            throw std::underflow_error("Stack underflow");
        }
        return data_[--top_];
    }

    const T& Top() const {
        if (IsEmpty()) {
            throw std::underflow_error("Stack is empty");
        }
        return data_[top_ - 1];
    }

    T& Top() {
        if (IsEmpty()) {
            throw std::underflow_error("Stack is empty");
        }
        return data_[top_ - 1];
    }
};