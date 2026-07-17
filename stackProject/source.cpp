#include <iostream>
using namespace std;

template <typename T>
struct Element {
	T data;
	Element* Next;
};

template <typename T>
class List {
private:
	Element<T>* Head;
	Element<T>* Tail;
	int Count;

public:
	List() {
		Head = Tail = NULL;
		Count = 0;
	}

	~List() {
		DelAll();
	}

	int GetCount() const {
		return Count;
	}

	bool IsEmpty() const {
		return Count == 0;
	}

	void Add(T data) {
		Element<T>* temp = new Element<T>;
		temp->data = data;
		temp->Next = NULL;

		if (Head != NULL) {
			Tail->Next = temp;
			Tail = temp;
		}
		else {
			Head = Tail = temp;
		}
		Count++;
	}

	void Del() {
		if (Head == NULL) return;

		Element<T>* temp = Head;
		Head = Head->Next;
		delete temp;
		Count--;

		if (Head == NULL) {
			Tail = NULL;
		}
	}

	void DelAll() {
		while (Head != NULL) {
			Del();
		}
	}

	void Print() {
		Element<T>* temp = Head;
		while (temp != NULL) {
			cout << temp->data << " ";
			temp = temp->Next;
		}
		cout << "\n";
	}

	void Push(T data, int pos) {
		if (pos < 0 || pos > Count) {
			cout << "Position out of bounds\n";
			return;
		}

		Element<T>* temp = new Element<T>;
		temp->data = data;
		temp->Next = NULL;

		if (pos == 0) {
			temp->Next = Head;
			Head = temp;
			if (Tail == NULL) {
				Tail = temp;
			}
		}
		else {
			Element<T>* current = Head;
			for (int i = 0; i < pos - 1 && current != NULL; i++) {
				current = current->Next;
			}
			if (current != NULL) {
				temp->Next = current->Next;
				current->Next = temp;
				if (temp->Next == NULL) {
					Tail = temp;
				}
			}
		}
		Count++;
	}

	int Find(T data) {
		Element<T>* temp = Head;
		int pos = 1;
		while (temp != NULL) {
			if (temp->data == data) {
				return pos;
			}
			temp = temp->Next;
			pos++;
		}
		return 0;
	}

	T GetHeadData() const {
		if (Head != NULL) {
			return Head->data;
		}
		return T();
	}
};

template <typename T>
class Stack {
private:
	List<T> list;
public:
	Stack() {}
	void Push(T data) {
		list.Push(data, 0);
	}

	T Pop() {
		if (IsEmpty()) {
			cout << "Stack is empty!\n";
			return T();
		}
		T value = list.GetHeadData();
		list.Del();
		return value;
	}

	T Peek() {
		if (IsEmpty()) {
			return T();
		}
		return list.GetHeadData();
	}

	bool IsEmpty() {
		return list.IsEmpty();
	}

	int GetSize() {
		return list.GetCount();
	}

	void Print() {
		list.Print();
	}
};

int main() {
	List<char> lists;
	lists.Add('H');
	lists.Add('e');
	lists.Add('l');
	lists.Add('l');
	lists.Add('o');
	cout << "Original list: ";
	lists.Print();
	cout << "Inserting 'X' at position 2...\n";
	lists.Push('X', 2);
	cout << "List after insertion: ";
	lists.Print();
	char searchChar = 'X';
	int pos = lists.Find(searchChar);
	if (pos != 0) {
		cout << "Element '" << searchChar << "' found at position: " << pos << "\n";
	}
	else {
		cout << "Element not found (0)\n";
	}
	Stack<int> s;
	cout << "Pushing 10, 20, 30 to stack...\n";
	s.Push(10);
	s.Push(20);
	s.Push(30);
	cout << "Stack elements (top to bottom): ";
	s.Print();
	cout << "Top element (Peek): " << s.Peek() << "\n";
	cout << "Popping elements:\n";
	cout << "Popped: " << s.Pop() << "\n";
	cout << "Popped: " << s.Pop() << "\n";
	cout << "Stack after pops: ";
	s.Print();
}