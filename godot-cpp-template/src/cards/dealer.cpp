//dealer.cpp
#include "dealerClass.h"
#include "debug.h" //For all the if(Debug_debug) lines.
#include <random>
#include <cmath>

void Dealer::_bind_methods() {
	ClassDB::bind_method(D_METHOD("generateDeck"), &Dealer::generateDeck);
}

// ==================== Game Initialize ====================//
Dealer::Dealer() {
	//Initialize CardArrs;
	hand = nullptr;
	deck = nullptr;
	play = nullptr;
	discard = nullptr;
	joker = nullptr;
	tarot = nullptr;
}

void Dealer::_ready() {
	/*
	On Ready:
	Initialize variables.

	Generate the Cards.
	Put each new card into the Array as they get generated.
	Shuffle cards.
	*/

	setAllTo(true); //To show if(Debug_debug) lines.

	deck = memnew(CardArr(50));
	discard = memnew(CardArr(50));
	hand = memnew(CardArr(7));

	play = memnew(CardArr(5)); //Default cards per play is 5.
	joker = memnew(CardArr(5)); //Default joker slots is 5.
	tarot = memnew(CardArr(2)); //Default tarot storage is 2.

	if (deck->isEmpty()) {
		generateDeck();
	}

	//*
	// Debug_debug Purposes

	displayCardInfo(deck, deck->cap);
	shuffleCard(deck, deck->cap);
	displayCardInfo(deck, deck->cap);

	if (Debug_debug)
		print_line(hand->cap - hand->size);

	drawCards();

	displayCardInfo(hand, hand->cap);
	//*/
}
// ==================== Game Initialize ====================//

// ==================== Game Loop ====================//
void Dealer::_process(double delta) {
}
// ==================== Game Loop ====================//

// ==================== Dealer ====================//
void Dealer::generateDeck() {
	if (Debug_debug || Debug_startEnd)
		print_line("[generateDeck()] Start");

	//generateDeck() is bound to GDScript, so it may be called before _ready().
	if (deck == nullptr) {
		deck = memnew(CardArr(50));
	}

	for (int i = 0; i < EvidenceType::TypeCount; i++) {
		for (int j = 0; j < 5; j++) {
			//Adds two card each.
			Card *blankCard1 = memnew(Card);
			Card *blankCard2 = memnew(Card);

			blankCard1->setEvi(i, j);
			add_child(blankCard1);
			deck->push_back(blankCard1);
			if (Debug_debug)
				print_line("Added Card1 ", i, " ", j);

			blankCard2->setEvi(i, j);
			add_child(blankCard2);
			deck->push_back(blankCard2);
			if (Debug_debug)
				print_line("Added Card2 ", i, " ", j);
		}
	}

	if (Debug_debug || Debug_startEnd)
		print_line("[generateDeck()] End");
}

void Dealer::clearCard(int *size) {
}

//Shuffles only the live cards (arr->array[0 .. size-1]), so no nullptr gets scattered into the middle.
void Dealer::shuffleCard(CardArr *arr, int cap) {
	if (Debug_debug && Debug_startEnd)
		print_line("[shuffleCard(*arr, ", cap, ")] Start");

	if (arr == nullptr) {
		return;
	}

	int n = (cap < arr->size) ? cap : arr->size; //Number of cards to shuffle.
	if (n <= 1) {
		return; //Nothing to shuffle.
	}

	Card **tempArr = initializeCardArr(arr->cap);

	if (Debug_debug)
		print_line("Initialized tempArr");

	for (int i = 0; i < n; i++) {
		int randNum = (rand() % n); //Picks a random number
		if (Debug_debug)
			print_line("[shuffleCards] randnum: ", randNum);
		while (tempArr[randNum] != nullptr) { //If the tempDeck index is not empty
			randNum = ((randNum + 1) % n); //Linear Probing
		}
		if (Debug_debug)
			print_line("[shuffleCards] tempdeck[", randNum, "] = arr[", i, "]");

		tempArr[randNum] = arr->array[i];
	}

	//Cards past n (only when cap < size) keep their place.
	for (int i = n; i < arr->size; i++) {
		tempArr[i] = arr->array[i];
	}

	memdelete_arr(arr->array);
	arr->array = tempArr;

	if (Debug_debug && Debug_startEnd)
		print_line("[shuffleCard(*arr, ", cap, ")] End");
}

void Dealer::displayCardInfo(CardArr *arr, int cap, bool showNull) {
	if (Debug_debug && Debug_startEnd)
		print_line("[displayCardInfo(*arr, ", cap, ")] Start");

	if (arr == nullptr) {
		return;
	}
	if (cap > arr->cap) {
		cap = arr->cap; //Never read past the allocation.
	}

	for (int i = 0; i < cap; i++) {
		if (arr->array[i] != nullptr) {
			Evidence *evi = arr->array[i]->getEvi();
			if (evi != nullptr)
				print_line("Index ", i, " ", evi->getEviName());
			else
				print_line("Index ", i, ": card has no evidence");
		} else if (showNull) {
			print_line("Index ", i, ": nullptr");
		}
	}

	if (Debug_debug && Debug_startEnd)
		print_line("[displayCardInfo(*arr, ", cap, ")] End");
}

Card **Dealer::initializeCardArr(int cap, int *size) {
	if (Debug_debug && Debug_startEnd)
		print_line("[initializeCardArr(", cap, ")] Start");

	Card **res = memnew_arr(Card *, cap);
	for (int i = 0; i < cap; i++) {
		res[i] = nullptr;
	}

	if (size != nullptr) {
		*size = 0;
	}

	if (Debug_debug && Debug_startEnd)
		print_line("[initializeCardArr(", cap, ")] End");

	return res;
}

//Moves amt cards from arr (default: deck) into the hand. amt = 0 fills the hand.
//The size/arr_size parameters are unused: CardArr tracks its own size.
void Dealer::drawCards(int amt, int *size, CardArr *arr, int *arr_size) {
	if (Debug_debug && Debug_startEnd)
		print_line("[drawCards(", amt, "))] Start");

	setThisTo(&Debug_drawCard, true); //Debugs

	if (arr == nullptr) {
		arr = deck; //Make deck the default source.
	}

	if (arr == nullptr || hand == nullptr) {
		print_line("ERROR: drawCards() called before deck/hand were created.");
		return;
	}

	int space = hand->cap - hand->size;
	if (amt <= 0 || amt > space) {
		amt = space; //Fill the hand, never overflow it.
	}
	if (amt > arr->size) {
		amt = arr->size; //Never draw more than the source holds.
	}

	if (Debug_debug && Debug_drawCard)
		print_line("[drawCards()] Finished setting defaults. (amt = ", amt, ")");

	for (int i = 0; i < amt; i++) {
		hand->push_back(arr->pop_front());
	}

	if (Debug_debug && Debug_drawCard)
		print_line("[drawCards()] Reached End.");

	if (Debug_debug && Debug_startEnd)
		print_line("[drawCards(", amt, "))] End");
}

void Dealer::pickCard() {
	//Need Implementation for if "picked", pop from Hand to Play
}


bool isDivBy(int a, int b) { //Helper for calculation.
	if (a % b == 0)
		return true;
	else
		return false;
}

int Dealer::calculatePoints() {
	unsigned int totalPoints = 0;
	unsigned int totalID = 1;
	for (int i = 0; i < play->size; i++) {
		totalPoints += play->array[i]->getCardValue();
		totalID *= play->array[i]->getCardId();
	}

	double totalMultipliers = 1;
	unsigned int resultPoints = 0;

	unsigned int A = 2;
	unsigned int B = 3;
	unsigned int C = 5;
	unsigned int D = 7;
	unsigned int E = 11;
	unsigned int Tes = 13;
	unsigned int Doc = 17;
	unsigned int Phy = 19;
	unsigned int For = 23;
	unsigned int Cir = 29;

	double highCard_mult = 1.1;
	double pair_mult = 1.1;
	double three_mult = 1.1;
	double four_mult = 1.1;
	double five_mult = 1.1;
	double straight_mult = 1.1;
	double flush_mult = 1.1;
	double straightFlush_mult = 1.1;

	unsigned int a_pair =A *A; //a_pair to e_pair
	unsigned int b_pair = B * B;
	unsigned int c_pair = C * C;
	unsigned int d_pair = D * D;
	unsigned int e_pair = E * E;

	unsigned int a_three =A *A *A; //a_three to e_three
	unsigned int b_three = B * B * B;
	unsigned int c_three = C * C * C;
	unsigned int d_three = D * D * D;
	unsigned int e_three = E * E * E;

	unsigned int a_four =A *A *A *A; //a_four to e_four
	unsigned int b_four = B * B * B * B;
	unsigned int c_four = C * C * C * C;
	unsigned int d_four = D * D * D * D;
	unsigned int e_four = E * E * E * E;

	unsigned int a_five =A *A *A *A *A; ////a_five to e_five
	unsigned int b_five = B * B * B * B * B;
	unsigned int c_five = C * C * C * C * C;
	unsigned int d_five = D * D * D * D * D;
	unsigned int e_five = E * E * E * E * E;

	unsigned int straight = A * B * C * D * E;

	unsigned int tes_flush = Tes * Tes * Tes * Tes * Tes; //tes_flush to cir_flush
	unsigned int doc_flush = Doc * Doc * Doc * Doc * Doc;
	unsigned int phy_flush = Phy * Phy * Phy * Phy * Phy;
	unsigned int for_flush = For * For * For * For * For;
	unsigned int cir_flush = Cir * Cir * Cir * Cir * Cir;

	unsigned int tes_straightFlush = straight * Tes; //tes_straightFlush to cir_straightFlush
	unsigned int doc_straightFlush = straight * Doc;
	unsigned int phy_straightFlush = straight * Phy;
	unsigned int for_straightFlush = straight * For;
	unsigned int cir_straightFlush = straight * Cir;

	if (isDivBy(totalID, tes_straightFlush) || isDivBy(totalID, doc_straightFlush) || isDivBy(totalID, phy_straightFlush) || isDivBy(totalID, for_straightFlush) || isDivBy(totalID, cir_straightFlush)) {
		totalMultipliers *= straightFlush_mult;
	} else if (isDivBy(totalID, straight)) {
		totalMultipliers *= straight_mult;
	} else if (isDivBy(totalID, tes_flush) || isDivBy(totalID, doc_flush) || isDivBy(totalID, phy_flush) || isDivBy(totalID, for_flush) || isDivBy(totalID, cir_flush)) {
		totalMultipliers *= flush_mult;
	} else {
		if (isDivBy(totalID, a_five) || isDivBy(totalID, b_five) || isDivBy(totalID, c_five) || isDivBy(totalID, d_five) || isDivBy(totalID, e_five)) {
			totalMultipliers *= five_mult;
		} else if (isDivBy(totalID, a_four) || isDivBy(totalID, b_four) || isDivBy(totalID, c_four) || isDivBy(totalID, d_four) || isDivBy(totalID, e_four)) {
			totalMultipliers *= four_mult;
		} else if (isDivBy(totalID, a_three) || isDivBy(totalID, b_three) || isDivBy(totalID, c_three) || isDivBy(totalID, d_three) || isDivBy(totalID, e_three)) {
			if (isDivBy(totalID, a_pair) || isDivBy(totalID, b_pair) || isDivBy(totalID, c_pair) || isDivBy(totalID, d_pair) || isDivBy(totalID, e_pair)) /*for cases where 3 of a kind and 2 of a kind exists*/ {
				totalMultipliers *= three_mult * pair_mult;
			} else {
				totalMultipliers *= three_mult;
			}
		} else if (isDivBy(totalID, a_pair) || isDivBy(totalID, b_pair) || isDivBy(totalID, c_pair) || isDivBy(totalPoints, d_pair) || isDivBy(totalPoints, e_pair)) {
			totalMultipliers *= pair_mult;
		} else {
			totalMultipliers *= highCard_mult;
		}
	}
	resultPoints = ceil(totalPoints * totalMultipliers);
	return resultPoints;
}

// ==================== Game Loop ==================== //
