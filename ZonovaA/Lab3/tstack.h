#pragma once
#include <stdexcept>
#include <cstddef>
using namespace std;
template <class T>
class TStack {
private:
    T* data;          //массив для хранения элементов стека
    int vol;     //вместимость массива
    int count;        //количество элементов в стеке

    //увеличение размера массива
    void Resize() {
        int newVol = vol * 2;
        T* newData = new T[newVol];
        for (int i = 0; i < count; ++i) {
            newData[i] = data[i];
        }
        delete[] data;
        data = newData;
        vol = newVol;
    }
public:
    //конструктор
    TStack() {
        vol = 10;
        count = 0;
        data = new T[vol];
    }
    //конструктор копирования
    TStack(const TStack& other) {
        vol = other.vol;
        count = other.count;
        data = new T[vol];
        for (int i = 0; i < count; ++i) {
            data[i] = other.data[i];
        }
    }
    //деструктор
    ~TStack() {
        delete[] data;
    }
    //добавление элемента
    void push(const T& value) {
        if (count == vol) {
            Resize();
        }
        data[count] = value;
        ++count;
    }
    //извлечение верхнего элемента
    T pop() {
        if (isEmpty()) {
            throw out_of_range("Stack is empty");
        }
        --count;
        return data[count];
    }
    //просмотр верхнего элемента
    const T& top() const {
        if (isEmpty()) {
            throw out_of_range("Stack is empty");
        }
        return data[count - 1];
    }
    //проверка на пустоту
    bool isEmpty() const {
        return count == 0;
    }
    //количество элементов
    int getSize() const {
        return count;
    }
    // Очистка стека
    void clear() {
        count = 0;
    }
};