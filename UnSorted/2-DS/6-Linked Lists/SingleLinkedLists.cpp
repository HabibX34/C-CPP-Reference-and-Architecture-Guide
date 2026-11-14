#include <iostream>
using namespace std;


// single linked list
template <typename T>
class SingleLinkedList {

// private members
private:

	/* 
	create the Node struct to store 
	* Data
	* Nxet Node pointer
	*/
	struct Node {
		T Data;
		Node* Next;
	};

	/*
	create a varibale 
	* Head to store the first Node
	* Tail to store the last Node
	* S to count how many node in the likned list
	*/
	Node* Head = nullptr;
	Node* Tail = nullptr;
	int S = 0;

// public members
public:

	/*
	add data to the front of the single linked list
	* return a pointer to the new Node
	*/
	Node* AddFront(const T data) {

		// create a New Node
		Node* New = new Node;
		// set the data into the Node Data
		New->Data = data;
		// set Next to nullptr
		New->Next = nullptr;

		// check if head is empty (no node in the linked list)
		if (Head == nullptr) {
			// Head point to New
			Head = New;
			// Tail point to New
			Tail = New;
		}
		// else means there are Node in the linked list
		else {
			// New Next point to what Head point to
			New->Next = Head;
			// Head point to New
			Head = New;
		}

		// S+1 to say there is new Node in the linked list
		S++;
		return New;
	}

	/*
	add data to the end of the single linked list
	* return a pointer to the new Node
	*/
	Node* AddEnd(const T data) {

		// create a new Node
		Node* New = new Node;
		// set the data into the Node
		New->Data = data;
		// set Next into nullptr
		New->Next = nullptr;

		// check if head is empty (no node in the linked list)
		if (Head == nullptr) {
			// Head = New
			Head = New;
			// Tail = New
			Tail = New;
		}
		else {
			// set the last Next Node to New
			Tail->Next = New;
			// Tail = New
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

		// check if position is less then zero
		if (position < 0) {
			// out
			cout << "Invalid position" << endl;
			// return nullptr ( this position is not avaiable )
			return nullptr;
		}

		// create New Node
		Node* New = new Node;
		// set data into New Data
		New->Data = data;
		// set New Next to nullptr
		New->Next = nullptr;

		// if postion is 0 means that you want to form the front
		if (position == 0) {
			// AddFront operator
			New->Next = Head;
			Head = New;
			if (Tail == nullptr) {
				Tail = New;
			}
			S++;
			return New;
		}

		// C point to the Head
		Node* C = Head;
		// P point to nullptr
		Node* P = nullptr;

		// move into all Node until positon == 0 or C == nullptr
		while (C != nullptr && position != 0) {
			// P = C Node
			P = C;
			// C = Next Node
			C = C->Next;
			// position - 1
			position--;
		}

		// if position == 0
		if (position == 0) {
			// P Next = New 
			P->Next = New;
			// New Next = C 
			New->Next = C;

			// check if C == nullptr means that the position at the end of the linked list
			if (C == nullptr) {
				// Tail = New
				Tail = New;
			}
			// New Node in the list
			S++;
			// return a pointer to the New Node
			return New;
		}
		// else means you have exit the list limit
		else {
			// out
			cout << "We went too far into the list" << endl;
			// delete New
			delete New;
			// return nullptr
			return nullptr;
		}
	}

	/*
	remove data from the single linked list
	* retrun ture (1) if the data found
	* return false (0) if the data not found
	*/
	bool Remove(const int data) {
		// make C point to the Head
		Node* C = Head;
		// P point to nullptr
		Node* P = nullptr;

		// move into all Nodes until C is nullptr
		while (C != nullptr) {

			// check if C Data == data
			if (C->Data == data) {

				// cheak if C is the only Node in the list
				if ((C == Head) && (C == Tail)) {
					// Head = C Next Node ( will be nullptr )
					Head = C->Next;
					// Tail = C Next Node ( will be nullptr )
					Tail = C->Next;
				}
				// cheak if C is in the front of the list
				else if (C == Head) {
					// Head = C Next Node 
					Head = C->Next;

				}
				// cheak if C is in the last of the list
				else if (C == Tail) {
					// P ( prev Node ) = nullptr
					P->Next = nullptr;
					// Tail = P
					Tail = P;
				}
				// C is in the middle 
				else {
					// P Nrxt = C Next Node
					P->Next = C->Next;
				}

				// selete the Node C 
				delete C;
				// S-1 
				S--;
				// return true means we found the Node that is store data and delete it
				return true;
			}
			// P = C
			P = C;
			// C = the Next Node
			C = C->Next;
		}
		// return false means we don`t found the Node
		return false;
	}

	// print a single Linked List
	void Print() {
		// ser C to the Head
		Node* C = Head;

		// run until C is nullptr
		while (C != nullptr) {
			// cout C Data
			cout << "-> " << C->Data << ' ';
			// C = Next Node
			C = C->Next;

		}cout << endl; // cout new line
		// return none
		return;
	}

	/*
	Search for a specific data in the single linked list
	* if it found, return Node pointer to it
	* else return nullptr if not found
	*/
	Node* Search(int data) {
		// ser C to the Head
		Node* C = Head;

		// run until C is nullptr
		while (C != nullptr) {
			
			// check if C Data equle to the data we want to search
			if (C->Data == data) {
				// return Node pointer the this data
				return C;
			}
			
			// C  = Next Node
			C = C->Next;
		}
		// return nullptr ( the data isn`t in the linked list )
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
	bool empty() { return S == 0; }

	// Reverse a Linked List
	void Reverse() {

		// set P to nullptr
		Node* P = nullptr;
		// set C to Head
		Node* C = Head;
		// set N to nullptr
		Node* N = nullptr;

		// run until C is nullptr
		while (C != nullptr) {
			// set N = C Next Node
			N = C->Next;
			// set C Next to P
			C->Next = P;
			
			P = C;

			C = N;
		}
		// set the head to P
		Head = P;
	}
};