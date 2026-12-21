#include "ADT.h"
#include <assert.h>

// ==================== Initialize ====================//
LinkedList::LinkedList() {
	head = tail = nullptr;
	size = 0;
}

Hash::Hash(int num) {
	llist = memnew_arr(int, num);
	for (int i = 0; i < num; i++) {
		llist[i] = 0;
	}
	size = num;
}

Hash::~Hash() {
	memdelete_arr(llist); //memnew_arr pairs with memdelete_arr.
}
// ==================== Initialize ====================//

// ==================== LinkedList ====================//
void LinkedList::push_back(ListNode *node) {
	ListNode *cursor = node;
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
void LinkedList::pop_back() {
	ListNode *cursor = tail;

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

void LinkedList::push_front(ListNode *node) {
	ListNode *cursor = node;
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

void LinkedList::pop_front() {
	ListNode *cursor = head;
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

LinkedList::~LinkedList() {
	while (size > 0) {
		pop_back();
	}
}
// ==================== LinkedList ====================//

// ==================== Hash ====================//
//Counts one id into its bucket. intArr must hold at least `size` ints (normally this->llist).
int *Hash::hash(int id, int *intArr) { //Processes array one index at a time.
	if (intArr == nullptr || id < 0 || id >= size) {
		//id >= size is the "Count" sentinel (uninitialized). % size would silently put it in bucket 0.
		print_error("[Hash::hash()] Error: invalid id or array.");
		return intArr;
	}
	intArr[id % size]++;
	return intArr;
}

//Returns a NEW array holding intArr's values, largest first. intArr itself is not changed.
//The caller owns the result and must free it with memdelete_arr().
int *Hash::sortDescending(int *intArr, int *arrSize) {
	if (intArr == nullptr) {
		return nullptr;
	}
    if(arrSize == nullptr) {
        arrSize = &size;
    }


	int *tempArr = memnew_arr(int, *arrSize);
	int tempSize = 0; //tempArr[0 .. tempSize-1] is already sorted, largest first.

	//Insertion sort: take the next value from intArr and put it in its place in the sorted part.
	for (int tempIndex = 0; tempIndex < *arrSize; tempIndex++) {
		int value = intArr[tempIndex];
		int pos = tempSize;

		//Shift every smaller value one slot right, to open a gap for value.
		while (pos > 0 && tempArr[pos - 1] < value) {
			tempArr[pos] = tempArr[pos - 1];
			pos--;
		}
		tempArr[pos] = value;
		tempSize++;
	}

	return tempArr;
}
// ==================== Hash ====================//