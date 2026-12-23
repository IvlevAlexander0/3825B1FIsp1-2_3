#pragma once

#include <cstddef>
#include <stdexcept>
#include <utility>
#include <vector>

template <class T>
class TStack {
public:
    bool Empty() const noexcept { return elements.empty(); }
    std::size_t Size() const noexcept { return elements.size(); }

    void Push(const T& value) { elements.push_back(value); }
    void Push(T&& value) { elements.push_back(std::move(value)); }

    typename std::vector<T>::reference Top()
    {
        CheckNotEmpty();
        return elements.back();
    }

    typename std::vector<T>::const_reference Top() const
    {
        CheckNotEmpty();
        return elements.back();
    }

    T Pop()
    {
        CheckNotEmpty();
        T value = std::move(elements.back());
        elements.pop_back();
        return value;
    }

private:
    void CheckNotEmpty() const
    {
        if (Empty()) {
            throw std::underflow_error("стек пуст");
        }
    }

    std::vector<T> elements;
};
