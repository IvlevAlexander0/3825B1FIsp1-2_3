#pragma once
#include <vector>
#include <stdexcept>

template <typename T>
class TStack {
private:
    std::vector<T> data_;
    size_t capacity_;

public:
    explicit TStack(size_t capacity = 64)
        : capacity_(capacity) {
        if (capacity_ == 0) {
            throw std::invalid_argument("Capacity must be greater than zero");
        }
        data_.reserve(capacity_);
    }

    bool IsEmpty() const noexcept {
        return data_.empty();
    }

    bool IsFull() const noexcept {
        return data_.size() == capacity_;
    }

    size_t Size() const noexcept {
        return data_.size();
    }

    size_t Capacity() const noexcept {
        return capacity_;
    }

    void Clear() noexcept {
        data_.clear();
    }

    void Push(const T& value) {
        if (IsFull()) {
            throw std::overflow_error("Stack overflow");
        }
        data_.push_back(value);
    }

    T Pop() {
        if (IsEmpty()) {
            throw std::underflow_error("Stack underflow");
        }
        T value = data_.back();
        data_.pop_back();
        return value;
    }

    const T& Top() const {
        if (IsEmpty()) {
            throw std::underflow_error("Stack is empty");
        }
        return data_.back();
    }

    T& Top() {
        if (IsEmpty()) {
            throw std::underflow_error("Stack is empty");
        }
        return data_.back();
    }
};