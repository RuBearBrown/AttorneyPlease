#pragma once
#include "cardClass.h"
#include <assert.h>

//Templates must be fully defined in the header: the compiler builds a separate
//LinkedList<T> for every T it sees, so every .cpp that uses it needs the full code.

template <typename T>
struct ListNode {
	ListNode<T> *prev;
	ListNode<T> *next;
	T data; //Card*, Clearances, int, ... anything copyable.

	ListNode() {
		next = prev = nullptr;
		data = T(); //nullptr for pointers, 0 for ints and enums.
	}

	ListNode(const T &value) {
		next = prev = nullptr;
		data = value;
	}
};

template <typename T>
struct LinkedList {
	ListNode<T> *head;
	ListNode<T> *tail;
	int size;

	LinkedList();
	~LinkedList();
	LinkedList(const LinkedList &) = delete; //Copying would make two lists free the same nodes.
	LinkedList &operator=(const LinkedList &) = delete;

	void push_back(ListNode<T> *node);
	void pop_back();

	void push_front(ListNode<T> *node);
	void pop_front();
};

struct Hash {
	int *llist;
	int size;

	Hash(int num);
	~Hash();
	Hash(const Hash &) = delete; //Copying would make two Hashes free the same llist.
	Hash &operator=(const Hash &) = delete;
	int *hash(int id, int *intArr);
	int *sortDescending(int *intArr, int *arrSize = nullptr);
};

// ==================== LinkedList ====================//
template <typename T>
LinkedList<T>::LinkedList() {
	head = tail = nullptr;
	size = 0;
}

template <typename T>
void LinkedList<T>::push_back(ListNode<T> *node) {
	ListNode<T> *cursor = node;
	if (size > 0) {
		tail->next = cursor;
		cursor->prev = tail;
		cursor->next = nullptr;
		tail = cursor;
	} else {
		cursor->prev = nullptr;
		cursor->next = nullptr;
		head = tail = node;
	}
	size++; //Count the node on both paths.
}

template <typename T>
void LinkedList<T>::pop_back() {
	ListNode<T> *cursor = tail;

	if (size > 1) {
		tail = tail->prev;
		tail->next = nullptr;
		memdelete(cursor);
	} else if (size == 1) {
		memdelete(tail);
		head = tail = nullptr;
	} else {
		print_error("[LinkedList::pop_back()] Error: insufficient size.");
		assert(size > 0); //Stop the Program.
		return; //Never let size go negative.
	}
	size--;
}

template <typename T>
void LinkedList<T>::push_front(ListNode<T> *node) {
	ListNode<T> *cursor = node;
	if (size > 0) {
		cursor->prev = nullptr;
		cursor->next = head;
		head->prev = cursor;
		head = cursor;
	} else {
		cursor->prev = nullptr;
		cursor->next = nullptr;
		head = tail = node;
	}
	size++; //Count the node on both paths.
}

template <typename T>
void LinkedList<T>::pop_front() {
	ListNode<T> *cursor = head;
	if (size > 1) {
		head = head->next;
		head->prev = nullptr;
		memdelete(cursor);
	} else if (size == 1) {
		memdelete(head);
		head = tail = nullptr;
	} else {
		print_error("[LinkedList::pop_front()] Error: insufficient size.");
		assert(size > 0); //Stop the Program.
		return; //Never let size go negative.
	}
	size--;
}

template <typename T>
LinkedList<T>::~LinkedList() {
	while (size > 0) {
		pop_back();
	}
}
// ==================== LinkedList ====================//
