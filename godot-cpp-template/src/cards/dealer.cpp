//dealer.cpp
#include "dealerClass.h"
#include "debug.h" //For all the if(Debug_debug) lines.
#include <random>

void Dealer::_bind_methods() {
	ClassDB::bind_method(D_METHOD("generateDeck"), &Dealer::generateDeck);
}

// ==================== Game Initialize ====================//
Dealer::Dealer() {
	//Members must start as nullptr, otherwise they hold garbage addresses.
	hand = nullptr;
	deck = nullptr;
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
	joker = memnew(CardArr(5));
	tarot = memnew(CardArr(2));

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
}
int Dealer::calculatePoints() {
}
// ==================== Game Loop ==================== //
