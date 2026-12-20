//dealer.cpp
#include "dealerClass.h"
#include "debug.h" //For all the if(Debug_debug) lines.
#include <assert.h>
#include <ctime> //For seeding rand().
#include <random>
#include <cmath>
#include <algorithm>

void Dealer::_bind_methods() {
	ClassDB::bind_method(D_METHOD("pickCard", "indices", "is_discard"), &Dealer::pickCard);
	ClassDB::bind_method(D_METHOD("generateDeck"), &Dealer::generateDeck);
	ClassDB::bind_method(D_METHOD("getHandSize"), &Dealer::getHandSize);
	ClassDB::bind_method(D_METHOD("getHandCard", "index"), &Dealer::getHandCard);
	ClassDB::bind_method(D_METHOD("getDeckSize"), &Dealer::getDeckSize);
}

int Dealer::getHandSize() const {
	return hand ? hand->size : 0;
}

Card *Dealer::getHandCard(int index) const {
	if (index < 0 || index >= getHandSize()) {
		return nullptr;
	}
	return hand->array[index];
}

int Dealer::getDeckSize() const {
	return deck ? deck->size : 0;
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

Dealer::~Dealer() {
	//Frees the CardArr containers. The Card nodes are children of this node, so the scene tree frees them.
	if (hand) memdelete(hand);
	if (deck) memdelete(deck);
	if (play) memdelete(play);
	if (discard) memdelete(discard);
	if (joker) memdelete(joker);
	if (tarot) memdelete(tarot);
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

	srand((unsigned int)time(nullptr)); //Seed once, otherwise the shuffle is identical every run.

	deck = memnew(CardArr(50));
	discard = memnew(CardArr(50));
	hand = memnew(CardArr(8));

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
		print_error("[Dealer::drawCards()] Error: called before deck/hand were created.");
		assert(arr != nullptr && hand != nullptr); //Stop the Program.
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

Dictionary Dealer::pickCard(PackedInt32Array indices, bool isDiscard) {
	Dictionary result;
	const int count = indices.size();
	if (!hand || !play || !deck || !discard || play->size || count < 1 || count > 5) {
		result["error"] = "Dealer unavailable or invalid selection size.";
		return result;
	}

	// Scoring IDs are shared by duplicate cards. Validate slots before moving anything.
	indices.sort();
	for (int i = 0; i < count; ++i) {
		Card *card = getHandCard(indices[i]);
		if (!card || !card->getEvi() || card->getCardId() <= 0 || (i && indices[i] == indices[i - 1])) {
			result["error"] = "Invalid hand slot, duplicate selection or missing evidence.";
			return result;
		}
	}
	for (int i = count - 1; i >= 0; --i) {
		play->push_front(hand->takeAt(indices[i]));
	}

	if (!isDiscard) {
		int award = calculatePoints(&result);
		if (award <= 0 || !result.has("classification")) {
			result["error"] = "Scoring failed or hand classification is unsupported.";
		} else {
			result["award"] = award;
		}
	}

	// Insert each replacement at its original slot, keeping unselected cards stationary.
	// On scoring failure restore the originals without consuming a draw.
	bool restore = result.has("error");
	for (int i = 0; i < count; ++i) {
		Card *original = play->pop_front();
		if (restore) {
			hand->push_back(original);
		} else {
			discard->push_back(original);
			if (!deck->size) {
				continue;
			}
			drawCards(1);
		}
		std::rotate(hand->array + indices[i], hand->array + hand->size - 1, hand->array + hand->size);
	}
	return result;
}


bool isDivBy(unsigned long long a, unsigned long long b) { //Helper for calculation.
	if (a == 0 || b == 0) //0 is never a valid ID, and % 0 is undefined.
		return false;
	return (a % b == 0);
}

int Dealer::calculatePoints(Dictionary *details) {
	if (play == nullptr || play->size <= 0) {
		return 0; //Nothing played.
	}

	unsigned int totalPoints = 0;
	unsigned long long totalID = 1; //64-bit: a 5-card product can reach ~3.3e12.
	// The table reveals cards from right to left. Index totals by card position.
	PackedInt32Array revealTotals;
	revealTotals.resize(play->size);
	for (int i = play->size - 1; i >= 0; --i) {
		Card *card = play->array[i];
		if (card == nullptr || card->getCardId() <= 0) {
			print_error("[Dealer::calculatePoints()] Error: found an invalid card in play.");
			assert(card != nullptr && card->getCardId() > 0); //Stop the Program.
			return 0;
		}
		totalPoints += card->getCardValue();
		revealTotals.set(i, totalPoints);
		totalID *= (unsigned long long)card->getCardId();
	}

	const char *classification = nullptr;
	double totalMultipliers = 1;
	unsigned int resultPoints = 0;

	unsigned long long A = 2;
	unsigned long long B = 3;
	unsigned long long C = 5;
	unsigned long long D = 7;
	unsigned long long E = 11;
	unsigned long long Tes = 13;
	unsigned long long Doc = 17;
	unsigned long long Phy = 19;
	unsigned long long For = 23;
	unsigned long long Cir = 29;

	double highCard_mult = 1.1;
	double pair_mult = 1.3;
	double three_mult = 1.5;
	double four_mult = 1.8;
	double five_mult = 2.0;
	double straight_mult = 1.7;
	double flush_mult = 2.0;
	double straightFlush_mult = 2.5;

	unsigned long long a_pair =A *A; //a_pair to e_pair
	unsigned long long b_pair = B * B;
	unsigned long long c_pair = C * C;
	unsigned long long d_pair = D * D;
	unsigned long long e_pair = E * E;

	unsigned long long a_three =A *A *A; //a_three to e_three
	unsigned long long b_three = B * B * B;
	unsigned long long c_three = C * C * C;
	unsigned long long d_three = D * D * D;
	unsigned long long e_three = E * E * E;

	unsigned long long a_four =A *A *A *A; //a_four to e_four
	unsigned long long b_four = B * B * B * B;
	unsigned long long c_four = C * C * C * C;
	unsigned long long d_four = D * D * D * D;
	unsigned long long e_four = E * E * E * E;

	unsigned long long a_five =A *A *A *A *A; ////a_five to e_five
	unsigned long long b_five = B * B * B * B * B;
	unsigned long long c_five = C * C * C * C * C;
	unsigned long long d_five = D * D * D * D * D;
	unsigned long long e_five = E * E * E * E * E;

	unsigned long long straight = A * B * C * D * E;

	unsigned long long tes_flush = Tes * Tes * Tes * Tes * Tes; //tes_flush to cir_flush
	unsigned long long doc_flush = Doc * Doc * Doc * Doc * Doc;
	unsigned long long phy_flush = Phy * Phy * Phy * Phy * Phy;
	unsigned long long for_flush = For * For * For * For * For;
	unsigned long long cir_flush = Cir * Cir * Cir * Cir * Cir;

	//A straight flush is a straight where all 5 cards share the type, so the type prime appears 5 times.
	unsigned long long tes_straightFlush = straight * tes_flush; //tes_straightFlush to cir_straightFlush
	unsigned long long doc_straightFlush = straight * doc_flush;
	unsigned long long phy_straightFlush = straight * phy_flush;
	unsigned long long for_straightFlush = straight * for_flush;
	unsigned long long cir_straightFlush = straight * cir_flush;

	//Full house: 3 of one letter plus a pair of a DIFFERENT letter.
	//(a_three is always divisible by a_pair, so the pair must come from another letter.)
	unsigned long long letterPrimes[5] = { A, B, C, D, E };
	bool fullHouse = false;
	for (int x = 0; x < 5; x++) {
		for (int y = 0; y < 5; y++) {
			if (x != y && isDivBy(totalID, letterPrimes[x] * letterPrimes[x] * letterPrimes[x]) && isDivBy(totalID, letterPrimes[y] * letterPrimes[y])) {
				fullHouse = true;
			}
		}
	}

	if (isDivBy(totalID, tes_straightFlush) || isDivBy(totalID, doc_straightFlush) || isDivBy(totalID, phy_straightFlush) || isDivBy(totalID, for_straightFlush) || isDivBy(totalID, cir_straightFlush)) {
		classification = "Straight Flush";
		totalMultipliers *= straightFlush_mult;
	} else if (isDivBy(totalID, straight)) {
		classification = "Straight";
		totalMultipliers *= straight_mult;
	} else if (isDivBy(totalID, tes_flush) || isDivBy(totalID, doc_flush) || isDivBy(totalID, phy_flush) || isDivBy(totalID, for_flush) || isDivBy(totalID, cir_flush)) {
		classification = "Flush";
		totalMultipliers *= flush_mult;
	} else {
		if (isDivBy(totalID, a_five) || isDivBy(totalID, b_five) || isDivBy(totalID, c_five) || isDivBy(totalID, d_five) || isDivBy(totalID, e_five)) {
			classification = "Five of a Kind";
			totalMultipliers *= five_mult;
		} else if (isDivBy(totalID, a_four) || isDivBy(totalID, b_four) || isDivBy(totalID, c_four) || isDivBy(totalID, d_four) || isDivBy(totalID, e_four)) {
			classification = "Four of a Kind";
			totalMultipliers *= four_mult;
		} else if (isDivBy(totalID, a_three) || isDivBy(totalID, b_three) || isDivBy(totalID, c_three) || isDivBy(totalID, d_three) || isDivBy(totalID, e_three)) {
			if (fullHouse) /*for cases where 3 of a kind and 2 of a kind exists*/ {
				classification = "Full House";
				totalMultipliers *= three_mult * pair_mult;
			} else {
				classification = "Three of a Kind";
				totalMultipliers *= three_mult;
			}
		} else if (isDivBy(totalID, a_pair) || isDivBy(totalID, b_pair) || isDivBy(totalID, c_pair) || isDivBy(totalID, d_pair) || isDivBy(totalID, e_pair)) {
			classification = "Pair";
			// Report the current Pair fallback without introducing a new scoring rule.
			int pairs = 0;
			for (auto prime : letterPrimes) {
				if (isDivBy(totalID, prime * prime)) ++pairs;
			}
			if (details && pairs > 1) {
				(*details)["warning"] = "Double Corroboration is unsupported. Dealer scored this as Pair.";
			}
			totalMultipliers *= pair_mult;
		} else {
			classification = "High Card";
			totalMultipliers *= highCard_mult;
		}
	}
	resultPoints = (unsigned int)ceil(totalPoints * totalMultipliers);
	if (details && classification) {
		(*details)["classification"] = String(classification);
		(*details)["base"] = totalPoints;
		(*details)["reveal_totals"] = revealTotals;
		(*details)["multiplier"] = totalMultipliers;
	}
	return (int)resultPoints;
}

// ==================== Game Loop ==================== //
