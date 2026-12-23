#pragma once
#include <stdexcept>

template <class T>
class TStack {
private:
    T* pMem;
    int size;
    int top;

public:
    TStack(int _size = 100) {
        if (_size <= 0) {
            throw std::invalid_argument("Размер стека должен быть положительным");
        }
        size = _size;
        top = -1;
        pMem = new T[size];
    }

    TStack(const TStack<T>& st) {
        size = st.size;
        top = st.top;
        pMem = new T[size];
        for (int i = 0; i <= top; i++) {
            pMem[i] = st.pMem[i];
        }
    }

    ~TStack() {
        delete[] pMem;
    }

    TStack<T>& operator=(const TStack<T>& st) {
        if (this == &st) return *this;
        if (size != st.size) {
            delete[] pMem;
            size = st.size;
            pMem = new T[size];
        }
        top = st.top;
        for (int i = 0; i <= top; i++) {
            pMem[i] = st.pMem[i];
        }
        return *this;
    }

    bool IsEmpty() const {
        return top == -1;
    }

    bool IsFull() const {
        return top == size - 1;
    }

    void Push(const T& val) {
        if (IsFull()) {
            throw std::invalid_argument("Стек переполнен");
        }
        pMem[++top] = val;
    }

    T Pop() {
        if (IsEmpty()) {
            throw std::invalid_argument("Стек пуст");
        }
        return pMem[top--];
    }

    T Top() const {
        if (IsEmpty()) {
            throw std::invalid_argument("Стек пуст");
        }
        return pMem[top];
    }
};
