#pragma once
#include <iostream>
#include <string>

template <class T>
class TStack {
private:
	struct Node
	{
		T data;
		Node* next;
	};

	Node* top;
	int size;
public:

	void Push(const T& value);  // Добавляем элемент.

	T Pop();  // Удаляем и получаем элемент.

	T& Top();  // Получаем верхний элемент.

	bool IsEmpty() const;  // Проверяем пустой ли стек.

	int Size() const;  // Получаем кол элементов стека.

	void Clear();  // Очищаем стек.

	TStack();  // Конструктор

	TStack(const TStack<T>& stack);  // Конструктор копирования

	TStack<T>& operator=(const TStack<T>& stack);  // Оператор присваивания

	~TStack();  // Деструктор
};

class TPostfix
{
private:
	std::string infix;  // Строка хранит изначальную форму записи.
	std::string postfix;  // Стркоа хранит постфиксную форму записи

	int GetPriority(const std::string& op) const;  // Приоритет операций

	bool IsUnaryMinus(size_t pos) const;  // проверка на унарный минус

	std::string ReadNumber(size_t& pos) const; // чтение токенами числа

	std::string ReadIdentifier(size_t& pos) const;  // Чтение токенами буквы\буквы-цифры\ln

	void SkipSpaces(size_t& pos) const;  // Пропуск пробела

	bool IsOperator(char ch) const; // Проверка на оператор

public:
	TPostfix(const std::string& expression); // Конструктор

	std::string GetInfix() const; // Получение изначальной формы выражения
	std::string GetPostfix() const; // Получение постфиксной формы

	void ToPostfix(); // Основной метод перевода обычной формы записи в постфиксную
	double Calculate(); // Реализации постфиксной записи

};

