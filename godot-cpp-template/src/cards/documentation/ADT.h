//ADT.h  (DOCUMENTATION COPY: logic stripped, not compiled)
//Counting buckets used by Dealer::evaluateCards() to tally card types and letters.

struct Hash {
	int *llist; //One counter per id (bucket).
	int size; //Number of buckets.

	Hash(int num); //Allocates `num` buckets (memnew_arr) set to 0.
	~Hash(); //Frees llist (memdelete_arr). Copying is disabled (would double-free).

	int *hash(int id, int *intArr); //Adds 1 to bucket `id`.
	int *sortDescending(int *intArr, int *arrSize = nullptr); //Returns a NEW array of the counts, largest first.
};
