#include<iostream>

using namespace std;

class List {
public:
	List();
	~List();
	void push_back(int val);
	void pop_back();
	void push_front(int val);
	void pop_front();
	void swap(int s_1,int s_2);
	void filter();
	int	getsize();
	void getlast();
	void getfirst();
	void allout();
private:
	class Node {
	public:
		Node(int pass_value = 0, Node* ptr_next = nullptr, Node* ptr_prev=nullptr);
		~Node() { cout << "Node d-r" << endl; };
		Node* ptr_next;
		Node* ptr_prev;
		int value;

	};
	Node* ptr_last;
	Node* ptr_first;
	int size;


};

List::List() {
	cout << "List c-r" << endl;
	ptr_last = nullptr;
	ptr_first = nullptr;
	size = 0;
}
List::~List() { cout << "List d-r" << endl; }

void List::push_back(int val) {
	size++;

	if (ptr_first == nullptr) {
		ptr_first = new Node(val);
		this->ptr_last = ptr_first;
		/*cout << "---push---------" << endl;
		cout << this->ptr_last->ptr_prev << endl;
		cout << this->ptr_last << endl;
		cout << this->ptr_last->ptr_next << endl;
		cout << "----------------" << endl;*/
	}
	else
	{
		Node* current_ptr = this->ptr_last;
		current_ptr->ptr_next = new Node(val);
		this->ptr_last = current_ptr->ptr_next;
		this->ptr_last->ptr_prev = current_ptr;
		/*cout << "----push--------" << endl;
		cout << this->ptr_last->ptr_prev << endl;
		cout << this->ptr_last << endl;
		cout << this->ptr_last->ptr_next << endl;
		cout << "----------------" << endl;*/
	}


}

void List::push_front(int val) {
	size++;
	if (ptr_first == nullptr) {
		ptr_first = new Node(val);
		this->ptr_last = ptr_first;
	}
	else {
		Node* current_ptr = this->ptr_first;
		current_ptr->ptr_prev = new Node(val);
		this->ptr_first = current_ptr->ptr_prev;
		this->ptr_first->ptr_next = current_ptr;
	}

}

void List::pop_back() {
	if(size!=0) size--;
	if (size == 0) {
		ptr_first = nullptr;
		ptr_last = nullptr;
	}
	else
	{
		Node* current_ptr = this->ptr_last->ptr_prev;
		current_ptr->ptr_next = nullptr;
		this->ptr_last = current_ptr;
		/*cout << "------pop-------" << endl;
		cout << this->ptr_last->ptr_prev << endl;
		cout << this->ptr_last << endl;
		cout << this->ptr_last->ptr_next << endl;
		cout << "----------------" << endl;*/
	}
}

void List::pop_front() {
	if (size != 0) size--;
	if (size == 0) {
		ptr_first = nullptr;
		ptr_last = nullptr;
	}
	else
	{
		Node* current_ptr = this->ptr_first->ptr_next;
		current_ptr->ptr_prev = nullptr;
		this->ptr_first = current_ptr;
	}
}


void List::swap(int s_1, int s_2)
{

	if (s_1 <= 0 || s_2 <= 0 || s_1 > size || s_2 > size || s_1 == s_2) {
		cout << "input error" << endl;
		return;
	}

	if (s_1 > s_2) {
		swap(s_1, s_2);
	}

	Node* node1 = this->ptr_first;
	Node* node2 = this->ptr_first;

	for (int i = 1; i < s_1; i++) {
		node1 = node1->ptr_next;
	}
	for (int i = 1; i < s_2; i++) {
		node2 = node2->ptr_next;
	}

	Node* prev1 = node1->ptr_prev;
	Node* next1 = node1->ptr_next;
	Node* prev2 = node2->ptr_prev;
	Node* next2 = node2->ptr_next;

	//соседние узлы
	if (node1->ptr_next == node2) {

		node1->ptr_next = next2;
		node1->ptr_prev = node2;

		node2->ptr_next = node1;
		node2->ptr_prev = prev1;

		if (prev1 != nullptr) {
			prev1->ptr_next = node2;
		}
		else {
			this->ptr_first = node2;
		}

		if (next2 != nullptr) {
			next2->ptr_prev = node1;
		}
		else
		{
			this->ptr_last = node1;
		}

	}
	else if (node2->ptr_next == node1) {

		node2->ptr_next = next1;
		node2->ptr_prev = node1;

		node1->ptr_next = node2;
		node1->ptr_prev = prev2;

		if (prev2 != nullptr) {
			prev2->ptr_next = node1;
		}
		else {
			this->ptr_first = node1;
		}

		if (next1 != nullptr) {
			next1->ptr_prev = node2;
		}
		else
		{
			this->ptr_last = node2;
		}

	}
	else {
		//узлы не соседние

		node1->ptr_prev = prev2;
		node1->ptr_next = next2;

		node2->ptr_prev = prev1;
		node2->ptr_next = next1;

		if (prev2 != nullptr) {
			prev2->ptr_next = node1;
		}
		else {
			this->ptr_first = node1; 
		}

		if (next2 != nullptr) {
			next2->ptr_prev = node1;
		}
		else
		{
			this->ptr_last = node1;
		}

		if (prev1 != nullptr) {
			prev1->ptr_next = node2;
		}
		else {
			this->ptr_first = node2;
		}

		if (next1 != nullptr) {
			next1->ptr_prev = node2;
		}
		else
		{
			this->ptr_last = node2;
		}
	}

}

void List::filter() {
	int cnt = 1;
	Node* current_ptr = ptr_first;
	while (cnt < size)
	{
		if (current_ptr->value > current_ptr->ptr_next->value) { swap(cnt,cnt+1); 
		current_ptr = ptr_first;
		cnt = 1;
		}
		else {
			current_ptr = current_ptr->ptr_next;
			cnt++;
		}
	}
}

void List::allout() {
	Node* current_ptr = this->ptr_first;
	if (size == 0) { cout << "List empty" << endl; }
	else
	{
		while (current_ptr->ptr_next != nullptr)
		{

			cout << "------allout-------" << endl;
			cout << "value: " << current_ptr->value << endl;
			cout << "prev: " << current_ptr->ptr_prev << endl;
			cout << "curr: " << current_ptr << endl;
			cout << "next: " << current_ptr->ptr_next << endl;
			cout << "----------------" << endl;
			current_ptr = current_ptr->ptr_next;
		}
		cout << "------allout-------" << endl;
		cout << "value: " << current_ptr->value << endl;
		cout << "prev: " << current_ptr->ptr_prev << endl;
		cout << "curr: " << current_ptr << endl;
		cout << "next: " << current_ptr->ptr_next << endl;
		cout << "----------------" << endl;
	}
	
}

int List::getsize() { return size; }

List::Node::Node(int pass_value, Node* ptr_next, Node* ptr_prev)
{
	cout << "Node c-r" << endl;
	this->value = pass_value;
	this->ptr_next = ptr_next;
	this->ptr_prev = ptr_prev;
};

void List::getlast() {
	cout << "last: " << this->ptr_last << endl;
}
void List::getfirst() {
	cout << "first: " << this->ptr_first << endl;
}


int main() {
	/*
	void push_back(int val);		- Вставить в конец списка
	void pop_back();				- Удалить из конца списка
	void push_front(int val);		- Вставить в начало списка
	void pop_front();				- Удалить из начала списка
	void swap(int s_1, int s_2);	- Переставить ячейки списка местами
	void filter();					- Сортировка списка
	int	getsize();					- Теккущий размер списка
	void getlast();					- Вывести последний элемент
	void getfirst();				- Вывести первый элемент
	void allout();					- Вывести все элементы
	*/
	List A;
	

	A.push_back(5);
	A.push_front(3);
	A.push_back(2);
	A.push_back(7);
	A.push_front(4);
	A.allout();
	A.swap(2, 5);
	A.filter();

	cout << "///////////////////////////////////////////////" << endl;

	A.allout();
	A.push_back(5);
	A.push_front(3);
	A.push_back(2);
	A.push_back(7);
	A.push_front(4);

	cout << "///////////////////////////////////////////////" << endl;

	A.allout();
	A.filter();

	cout << "///////////////////////////////////////////////" << endl;

	A.allout();

	return 0;
}