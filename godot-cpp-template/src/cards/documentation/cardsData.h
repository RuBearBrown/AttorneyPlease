//cardsData.h  (DOCUMENTATION COPY: logic stripped, not compiled)
//Plain data shared by every class: card types/letters, the Evidence struct,
//the Clearance (joker) slots and their effects, and hand classification.

// ==================== Card data ====================//
enum EvidenceType : int { Testimonial, Documentary, Physical, Forensic, Circumstancial, TypeCount };
enum EvidenceLetter : int { A, B, C, D, E, F, NameCount };
//TypeCount / NameCount double as "how many" and as the "uninitialized" value.

const int DECK_SIZE = TypeCount * NameCount * 2; //5 types x 6 letters x 2 copies = 60 cards.

//The type + letter of one card.
struct Evidence {
	EvidenceType evidence_type;
	EvidenceLetter evidence_letter;

	Evidence(EvidenceType evi_type, int evi_let); //Stores the pair (letter cast from int).
	EvidenceType getEviType(); //Returns the type.
	EvidenceLetter getEviName(); //Returns the letter.
};

// ==================== Clearances (jokers) ====================//
enum Clearances : int {
	PaperTrail, //Count each scoring card's letter points again.
	ForensicDoctrine, //+20 points per scoring Forensic card.
	EyewitnessStandard, //+12 points per scoring Testimonial card.
	Undeniable, //Mult x1.5.
	CircumstancialWeb, //+2 Mult per scoring Circumstancial card.
	StatureOfLimitations, //First play's score x2 (handled by Dealer, not applyMultiplier).
	LastMinuteObjection, //+10 Mult on the last play (handled by Dealer, not applyMultiplier).
	ClearanceCount //"How many" and the "empty slot" marker.
};

//The player's joker slots: a fixed array of `cap` slots, empty ones hold ClearanceCount.
struct Clearance {
	Clearances *clearance; //The slots.
	int cap; //Number of slots (default 5).
	int size; //Number of filled slots.

	Clearance(int amt = 5); //memnew_arr's `amt` slots and marks them all empty.
	~Clearance(); //Frees the slots with memdelete_arr. Copying is disabled (would double-free).

	bool push_back(Clearances joker); //Puts joker in the next free slot. False if full or invalid (print_error).
	bool push_front(Clearances joker); //Shifts slots right and puts joker first. Same checks as push_back.
	Clearances pop_back(); //Removes the last filled slot, marks it empty, returns it (ClearanceCount if none).
	Clearances pop_front(); //Removes slot 0, shifts the rest left, returns it (ClearanceCount if none).
	bool switchTo(int indexA, int indexB); //Swaps any two slots (empty or not) so the player can reorder.
	int ifHas(Clearances id); //Counts how many of the `cap` slots hold id.

	//Applies ONE slot's effect to the running score. Dealer calls it once per slot, in slot order,
	//using the type_bucket / lett_bucket counts of the scoring cards. Empty slots do nothing.
	//  PaperTrail         -> totalPoints += letter points again (x n)
	//  ForensicDoctrine   -> totalPoints += 20 * Forensic count
	//  EyewitnessStandard -> totalPoints += 12 * Testimonial count
	//  Undeniable         -> totalMult   *= 1.5
	//  CircumstancialWeb  -> totalMult   += 2 * Circumstancial count
	void applyMultiplier(Clearances id, int *totalPoints, double *totalMult, int *type_bucket, int *lett_bucket, int n = 1);
};

// ==================== Hand classification ====================//
enum HandType : int {
	HighCard, Pair, TwoPair, ThreeKind, Straight, Flush, FullHouse, FourKind, FiveKind, StraightFlush, HandCount
};

//Decides the hand from the bucket counts (inline: defined in a header included by several .cpp files).
//  L = letter counts sorted largest first, T = type counts sorted largest first,
//  n = cards played, letters = UNSORTED letter counts.
//Flush = 5 cards of one type. Straight = 5 different letters with A or F missing (A-E or B-F).
//Then checks from best to worst: StraightFlush, FiveKind, FourKind, FullHouse, Flush,
//Straight, ThreeKind, TwoPair, Pair, otherwise HighCard.
inline HandType classifyHand(int *L, int *T, int n, int *letters);
