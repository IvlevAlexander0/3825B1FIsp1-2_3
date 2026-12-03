#include <iostream>
//разобрать отличие списков 
struct Node {
	int data;
	Node* next;
};

class Stack 
{
private:
	Node* top;
public:
	Stack()
	{
		top = nullptr;
	}
	
	void push(int val) 
	{
		Node* newNode = new Node{ val, top };

		top = newNode;
	};

	void peek() {
		std::cout << "\nfirst element: " << top->data; 
	
	};

	void pop() 
	{
		if (top == nullptr) {
			std::cout << "\nStek clear";
		}

		Node* temp = top;
		top = top->next;

		delete temp;
	
	};


	~Stack() {

		while (top != nullptr) {

			Node* temp = top;
			top = top->next;
			delete temp;

		}

	}
};



int main() {
	Stack s;

	s.push(10);
	s.push(20);
	s.push(30);

	s.peek();

	s.pop();

	s.peek();
	
}