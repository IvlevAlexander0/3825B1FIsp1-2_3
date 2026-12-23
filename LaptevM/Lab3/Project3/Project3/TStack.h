#pragma once

template <typename T>
class TStack {
private:
    T* data;
    int topIndex;
    int maxSize;
public:
    TStack(int size = 100) {
        maxSize = size;
        data = new T[maxSize];
        topIndex = -1;
    }
    ~TStack() {
        delete[] data;
    }
    void push(T value) {
        if (topIndex >= maxSize - 1) {
            return; // переполнение
        }
        topIndex++;
        data[topIndex] = value;
    }
    T pop() {
        T value = data[topIndex];
        topIndex--;
        return value;
    }
    T top() {
        return data[topIndex];
    }
    bool isEmpty() {
        return topIndex == -1;
    }
    int size() {
        return topIndex + 1;
    }
    void clear() {
        topIndex = -1;
    }
};