#ifndef TSTACK_H
#define TSTACK_H

#include <cstddef>

template <class T>
class TStack {
private:
    T* data;
    int size;
    int capacity;

    void Resize(int newCapacity);

public:
    explicit TStack(int initialCapacity = 16);
    TStack(const TStack& other);
    ~TStack();

    TStack& operator=(const TStack& other);

    void Push(const T& value);
    T Pop();
    T& Top();
    const T& Top() const;

    bool IsEmpty() const;
    int GetSize() const;
    void Clear();
};

#endif