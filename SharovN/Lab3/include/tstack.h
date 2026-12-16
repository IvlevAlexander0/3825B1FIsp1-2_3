#pragma once

#include <cstddef>
#include <stdexcept>
#include <utility>
#include <vector>

template <class T>
class TStack {
public:
    bool Empty() const noexcept { return elements_.empty(); }
    std::size_t Size() const noexcept { return elements_.size(); }

    void Push(const T& value) { elements_.push_back(value); }
    void Push(T&& value) { elements_.push_back(std::move(value)); }

    typename std::vector<T>::reference Top()
    {
        CheckNotEmpty();
        return elements_.back();
    }

    typename std::vector<T>::const_reference Top() const
    {
        CheckNotEmpty();
        return elements_.back();
    }

    void Pop()
    {
        CheckNotEmpty();
        elements_.pop_back();
    }

private:
    void CheckNotEmpty() const
    {
        if (Empty()) {
            throw std::underflow_error("стек пуст");
        }
    }

    std::vector<T> elements_;
};
