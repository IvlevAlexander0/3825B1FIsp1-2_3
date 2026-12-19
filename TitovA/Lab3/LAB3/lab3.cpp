
#include "interface.h"
#include <stdexcept>
#include <cctype>
#include <string>
#include <iostream>
#include <sstream>
#include <unordered_map>
#include <cmath>
#include <utility>


// Описание методов класса TStak

template <class T>
TStack<T>::TStack() : top(nullptr), size(0)
{
}

template <class T>
TStack<T>::TStack(const TStack<T>& stack) : top(nullptr), size(0)
{
	Node** next = &top;

	try
	{
		for (const Node* current = stack.top; current != nullptr; current = current->next)
		{
			*next = new Node{ current->data, nullptr };
			next = &((*next)->next);
			size++;
		}
	}
	catch (...)
	{
		Clear();
		throw;
	}
}

template <class T>
TStack<T>& TStack<T>::operator=(const TStack<T>& stack)
{
	if (this == &stack)
		return *this;

	TStack<T> temp(stack);

	std::swap(top, temp.top);
	std::swap(size, temp.size);

	return *this;
}

template <class T>
void TStack<T>::Push(const T& value) {

	Node* newNode = new Node{ value, top };

	top = newNode;

	size++;

}

template <class T>
T TStack<T>::Pop() {

	if (IsEmpty())
		throw std::out_of_range("Stack is empty");

	Node* temp = top;
	T value = top->data;
	top = top->next;

	delete temp;
	size--;

	return value;
}

template <class T>
T& TStack<T>::Top() {

	if (IsEmpty())
		throw std::out_of_range("Stack is empty");

	return top->data;

}

template <class T>
bool TStack<T>::IsEmpty() const {

	return size == 0;

}

template <class T>
int TStack<T>::Size() const {

	return size;

}

template <class T>
void TStack<T>::Clear() {

	while (top != nullptr) {

		Node* temp = top;
		top = top->next;
		delete temp;

	}
	size = 0;
}

template <class T>
TStack<T>::~TStack() {

	Clear();
}


// Описание методов TPostfix

TPostfix::TPostfix(const std::string& expression)
	: infix(expression), postfix("")
{
}

std::string TPostfix::GetInfix() const {

	return infix;
}

std::string TPostfix::GetPostfix() const {

	return postfix;
}

// получение приоритета операции
int TPostfix::GetPriority(const std::string& op) const {


	if (op == "+" || op == "-") return 1;

	if (op == "*" || op == "/") return 2;

	if (op == "u-") return 3;

	return 0;
}

// Проверка на унарный минус
bool TPostfix::IsUnaryMinus(size_t pos) const
{
	if (pos == 0)
		return true;

	size_t i = pos;

	while (i > 0)
	{
		--i;

		if (!isspace(static_cast<unsigned char>(infix[i])))
		{
			char prev = infix[i];

			return prev == '(' ||
				prev == '+' ||
				prev == '-' ||
				prev == '*' ||
				prev == '/';
		}
	}

	return true;
}

// Чтение чисел (ReadNumber) и 
// переменных\логарифма (ReadIdentifier) 
// для дальнейшего определения в токены.

std::string TPostfix::ReadNumber(size_t& pos) const
{
	std::string number = "";
	int dotCount = 0;

	while (pos < infix.length() &&
		((infix[pos] >= '0' && infix[pos] <= '9') || infix[pos] == '.'))
	{
		if (infix[pos] == '.') // Проверка на корректность значения
		{
			dotCount++;

			if (dotCount > 1)
				throw std::runtime_error(
					"Invalid number at position " + std::to_string(pos + 1)
				);
		}

		number += infix[pos];
		pos++;
	}

	if (number.back() == '.')
		throw std::runtime_error(
			"Invalid number at position " + std::to_string(pos)
		);

	return number;
}

std::string TPostfix::ReadIdentifier(size_t& pos) const
{
	std::string identifier = "";

	while (pos < infix.length() &&
		isalnum(static_cast<unsigned char>(infix[pos])))
	{
		identifier += infix[pos];
		pos++;
	}

	return identifier;
}

// Метод для скипа пробелов.
void TPostfix::SkipSpaces(size_t& pos) const
{
	while (pos < infix.length() &&
		isspace(static_cast<unsigned char>(infix[pos])))
	{
		pos++;
	}
}

// проверка на оператор.
bool TPostfix::IsOperator(char ch) const
{
	return ch == '+' || ch == '-' ||
		ch == '*' || ch == '/';
}

void TPostfix::ToPostfix()
{
	TStack<std::string> operators;

	postfix = "";

	size_t pos = 0;

	bool expectOperand = true;

	// Формирование сообщения об ошибке с указанием позиции.
	auto Error = [](const std::string& message, size_t position)
		{
			throw std::runtime_error(
				message + " at position " + std::to_string(position + 1)
			);
		};

	while (pos < infix.length())
	{
		SkipSpaces(pos);

		if (pos >= infix.length())
			break;

		// Проверка число ли перед нами и его обработка
		if (isdigit(static_cast<unsigned char>(infix[pos])))
		{
			if (!expectOperand)
				Error("Missing operator", pos);

			std::string number = ReadNumber(pos);
			postfix += number + " ";
			expectOperand = false;
		}

		// Проверка буква(буква+цифра или отдельно ln) ли перед нами и их обработка
		else if (isalpha(static_cast<unsigned char>(infix[pos])))
		{
			if (!expectOperand)
				Error("Missing operator", pos);

			size_t identifierPos = pos;
			std::string identifier = ReadIdentifier(pos);

			if (identifier == "ln")
			{
				size_t nextPos = pos;
				SkipSpaces(nextPos);

				if (nextPos >= infix.length() || infix[nextPos] != '(')
					Error("Function ln requires parentheses", identifierPos);

				operators.Push(identifier);
				expectOperand = true;
			}
			else
			{
				postfix += identifier + " ";
				expectOperand = false;
			}
		}

		// Проверка оператор ли перед нами и его обработка
		else if (IsOperator(infix[pos]))
		{
			std::string op;

			if (infix[pos] == '-' && IsUnaryMinus(pos))
			{
				op = "u-";
				operators.Push(op);
			}
			else
			{
				if (expectOperand)
					Error("Unexpected operator", pos);

				op = std::string(1, infix[pos]);

				while (!operators.IsEmpty() &&
					operators.Top() != "(" &&
					GetPriority(operators.Top()) >= GetPriority(op))
				{
					postfix += operators.Pop() + " ";
				}

				operators.Push(op);
				expectOperand = true;
			}

			pos++;
		}

		// Обрабатываем скобки
		else if (infix[pos] == '(')
		{
			if (!expectOperand)
				Error("Missing operator", pos);

			operators.Push("(");
			expectOperand = true;
			pos++;
		}

		// обработка закрывающей скобки и извлекаем все операторы до открывающей скобки
		else if (infix[pos] == ')')
		{
			if (expectOperand)
				Error("Unexpected closing parenthesis", pos);

			while (!operators.IsEmpty() && operators.Top() != "(")
			{
				postfix += operators.Pop() + " ";
			}

			if (operators.IsEmpty()) // если скобки нет, а стек закончился
				Error("Unmatched closing parenthesis", pos);

			operators.Pop();

			if (!operators.IsEmpty() && operators.Top() == "ln")
			{
				postfix += operators.Pop() + " ";
			}

			expectOperand = false;
			pos++;
		}

		else // Обработка иных символов
		{
			Error("Invalid character", pos);
		}
	}

	// Проверка флага на наличие операнда в конце выражения
	if (expectOperand)
		Error("Expression ends unexpectedly", infix.length());

	// Извлекаем оставшиеся операторы с проверкой на скобки
	while (!operators.IsEmpty())
	{
		if (operators.Top() == "(")
		{
			Error("Unclosed parenthesis", infix.length());
		}

		postfix += operators.Pop() + " ";
	}
}


double TPostfix::Calculate()
{
	// Сначала преобразуем выражение в ОПЗ.
	ToPostfix();

	// Стек для хранения чисел во время вычислений.
	TStack<double> numbers;

	// Здесь храним введённые значения переменных.
	std::unordered_map<std::string, double> variables;

	// Разбиваем строку postfix на отдельные элементы.
	std::istringstream input(postfix);

	std::string token;

	while (input >> token)
	{

		if (token == "u-")
		{
			if (numbers.Size() < 1)
				throw std::runtime_error("Not enough operands for unary minus");

			double value = numbers.Pop();

			numbers.Push(-value);
		}


		else if (token == "ln")
		{
			if (numbers.Size() < 1)
				throw std::runtime_error("Not enough operands for ln");

			double value = numbers.Pop();

			if (value <= 0.0)
				throw std::domain_error("ln argument must be positive");

			numbers.Push(std::log(value));
		}


		else if (token == "+" || token == "-" ||
			token == "*" || token == "/")
		{
			if (numbers.Size() < 2)
				throw std::runtime_error("Not enough operands for binary operator");

			// для корректных операций -, / сначала 
			// извлекаем правый операнд после левый.
			double right = numbers.Pop();


			double left = numbers.Pop();

			double result = 0.0;

			if (token == "+")
			{
				result = left + right;
			}
			else if (token == "-")
			{
				result = left - right;
			}
			else if (token == "*")
			{
				result = left * right;
			}
			else if (token == "/")
			{
				if (right == 0.0)
					throw std::runtime_error("Division by zero");

				result = left / right;
			}

			if (!std::isfinite(result))
				throw std::overflow_error("Arithmetic result is not finite");

			numbers.Push(result);
		}



		else
		{
			// Если число, то добавляем в стек.
			try
			{
				size_t processed = 0;

				double value = std::stod(token, &processed);

				// Элемент не является корректным числом
				if (processed != token.length())
					throw std::invalid_argument("Invalid number");

				if (!std::isfinite(value))
					throw std::out_of_range("Number is not finite");

				numbers.Push(value);
			}
			catch (const std::invalid_argument&)
			{
				// Если это не число,то элемент переменная

				auto it = variables.find(token);

				if (it != variables.end())
				{
					// Если значение уже вводили просто берем его
					numbers.Push(it->second);
				}
				else
				{
					double value;

					std::cout << "Enter value for variable "
						<< token << ": ";

					if (!(std::cin >> value))
					{
						throw std::runtime_error(
							"Invalid variable value"
						);
					}

					if (!std::isfinite(value))
						throw std::runtime_error(
							"Variable value must be finite"
						);

					variables[token] = value;

					numbers.Push(value);
				}
			}
		}
	}

	// После правильного вычисления в стеке одно число
	if (numbers.Size() != 1)
		throw std::runtime_error("Invalid postfix expression");

	return numbers.Pop();
}
