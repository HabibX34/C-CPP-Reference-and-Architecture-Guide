#include <iostream>
using namespace std;

// Double Linked List
template <typename T>
class DoubleLinkedList {
	// create the Node struct
	struct Node {
		Node* Prev;
		T Data;
		Node* Next;
	};

	// head var
	Node* Head = nullptr;
	Node* Tail = nullptr;
	int S = 0;
public:

	/*
	add data to the front of the linked list
	* return a pointer to the new Node
	*/
	Node* AddFront(const T data) {
		Node* New = new Node;

		if (Head == nullptr) {
			New->Prev = nullptr;
			New->Data = data;
			New->Next = nullptr;
			Head = New;
			Tail = New;
		}
		else {
			New->Prev = nullptr;
			New->Data = data;
			New->Next = Head;
			Head->Prev = New;
			Head = New;
		}

		S++;
		return New;
	}

	/*
	add data to the end of the linked list
	* return a pointer to the new Node
	*/
	Node* AddEnd(const T data) {
		Node* New = new Node;

		if (Head == nullptr) {
			New->Prev = nullptr;
			New->Data = data;
			New->Next = nullptr;
			Head = New;
			Tail = New;
		}
		else {
			New->Prev = Tail;
			New->Data = data;
			New->Next = nullptr;
			Tail->Next = New;
			Tail = New;
		}

		S++;
		return New;
	}

	/*
	add data to any where in the single linked list
	* return a pointer to the new Node
	* return nullptr if an error happened and print way
	*/
	Node* Insert(const T data, int position) {
		
		if (position < 0) {
			cout << "Invalid position" << endl;
			return nullptr;
		}

		Node* New = new Node;
		New->Prev = nullptr;
		New->Data = data;
		New->Next = nullptr;

		if (position == 0) {
			New->Next = Head;
			Head = New;
			if (Tail == nullptr) {
				Tail == New;
			}
			S++;
			return New;
		}

		Node* C = Head;
		Node* P = nullptr;
		while (C != nullptr && position != 0) {
			P = C;
			C = C->Next;
			position--;
		}

		if (position == 0) {
			P->Next = New;
			New->Prev = P;
			New->Next = C;
			C->Prev = New;
			if (C == nullptr) {
				Tail == New;
			}
			S++;
			return New;
		}
		else {
			cout << "We went too far into the list" << endl;
			delete New;
			return nullptr;
		}
	}

	/*
	remove data from the single linked list
	* retrun ture (1) if the data found
	* return false (0) if the data not found
	*/
	bool Remove(T data) {
		Node* C = Head;
		Node* P = nullptr;
		while (C != nullptr) {

			if (C->Data == data) {
				Node* N = C->Next;
				P->Next = N;
				N->Prev = P;

				delete C;
				S--;
				return 1;
			}
			P = C;
			C = C->Next;
		}
		return 0;
	}

	/*
	remove data from the single linked list using psi
	* retrun ture (1) if the data found
	* return false (0) if the data not found
	*/
	bool RemoveP(T data) {
		Node* C = Head;
		Node* P = nullptr;
		while (C != nullptr) {

			if (C->Data == data) {

				if ((C == Head) && (C == Tail)) {
					Head = C->Next;
					Tail = C->Next;

				}
				else if (C == Head) {
					Head = C->Next;

				}
				else if (C == Tail) {
					P->Next = nullptr;
					Tail = P;
				}
				else {
					P->Next = C->Next;
				}

				Node* N = C->Next;
				P->Next = N;
				N->Prev = P;

				delete C;
				S--;
				return 1;
			}
			P = C;
			C = C->Next;
		}
		return 0;
	}

	// print a Linked List
	void Print() {
		Node* C = Head;
		while (C != nullptr) {
			cout << "-> " << C->Data << ' ';
			C = C->Next;
		}cout << endl;
	}

	/*
	Search for a specific data in the single linked list
	* if it found, return Node pointer to it
	* else return nullptr if not found
	*/
	Node* Search(int data) {
		Node* C = Head;
		while (C != nullptr) {

			if (C->Data == data) {
				return C;
			}
			C = C->Next;
		}
		return nullptr;
	}

	/*
	size of single linked list
	* if there are some thing return the size
	* elae 0
	*/
	int Size() { return S; }

	/*
	isempty
	* return 1 if is
	* 0 if not
	*/
	bool Empty() { return (S == false) ? 1 : 0; }

	// Reverse a Linked List
	void Reverse() {
		Node* T = nullptr;
		Node* C = Head;

		while (C != nullptr) {
			T = C->Prev;
			C->Prev = C->Next;
			C->Next = T;
			C = C->Prev;
		}
		if (T != nullptr) {
			Head = T->Prev;
		}
	}
};