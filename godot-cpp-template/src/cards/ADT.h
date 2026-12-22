#pragma once
#include "cardClass.h"
#include <assert.h>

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
