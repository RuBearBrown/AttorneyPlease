#pragma once
#include "cardClass.h"

struct ListNode {
	ListNode *prev;
	ListNode *next;
	Card *card;

	ListNode() {
		next = prev = nullptr;
		card = nullptr;
	}
};

struct LinkedList {
	ListNode *head;
	ListNode *tail;
	int size;

	LinkedList();
	~LinkedList();

	void push_back(ListNode *node);
	void pop_back();

	void push_front(ListNode *node);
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
