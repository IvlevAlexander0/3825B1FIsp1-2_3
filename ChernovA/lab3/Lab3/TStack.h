#pragma once

#include <stdexcept>
#include <vector>

template <class T>
class TStack {
private:
    std::vector<T> elements;

public:
    void push(const T& value) {
        elements.push_back(value);
    }  //добавляет элемент на вершину стека

    void pop() {
        if (empty()) {
            throw std::underflow_error("Stack is empty");
        }

        elements.pop_back();
    }  //удаляет верхний элемент, на пустом стеке выбрасывает исключение

    T top() const {
        if (empty()) {
            throw std::underflow_error("Stack is empty");
        }

        return elements.back();
    }  //возвращает копию верхнего элемента без удаления

    bool empty() const {
        return elements.empty();
    }  //возвращает true, если стек пуст
};