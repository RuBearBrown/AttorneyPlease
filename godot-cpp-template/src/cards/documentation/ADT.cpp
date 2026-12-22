//ADT.cpp  (DOCUMENTATION COPY: logic stripped, not compiled)
#include "ADT.h"

// ==================== Initialize ====================//
Hash::Hash(int num) {
	//memnew_arr(int, num), zero every bucket, size = num.
}

Hash::~Hash() {
	//memdelete_arr(llist).
}

// ==================== Hash ====================//
int *Hash::hash(int id, int *intArr) {
	//Adds 1 to intArr[id] and returns intArr.
	//Rejects (print_error) a null array or an id outside 0 .. size-1, e.g. the TypeCount/NameCount "uninitialized" value.
}

int *Hash::sortDescending(int *intArr, int *arrSize) {
	//Insertion sort into a NEW memnew_arr array, largest count first; intArr is left unchanged.
	//arrSize defaults to this->size. The caller must free the result with memdelete_arr.
	//Used so classifyHand() can read "most of one letter / type" from index 0.
}
