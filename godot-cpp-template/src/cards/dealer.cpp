//dealer.cpp
#include "ADT.h"
#include "cardsData.h"
#include "dealerClass.h"
#include "debug.h" //For all the if(Debug_debug) lines.
#include <assert.h>
#include <cmath>
#include <ctime> //For seeding rand().
#include <random>
#include <vector>

void Dealer::_bind_methods() {
	//Gameplay
	ClassDB::bind_method(D_METHOD("skipRound"), &Dealer::skipRound);
	ClassDB::bind_method(D_METHOD("generateDeck"), &Dealer::generateDeck);
	ClassDB::bind_method(D_METHOD("shuffleDeck"), &Dealer::shuffleDeck);
	ClassDB::bind_method(D_METHOD("drawToHand", "amt"), &Dealer::drawToHand, DEFVAL(0));
	ClassDB::bind_method(D_METHOD("pickCard", "index"), &Dealer::pickCard);
	ClassDB::bind_method(D_METHOD("discardCard", "index"), &Dealer::discardCard);
	ClassDB::bind_method(D_METHOD("getHandMultiplier", "type"), &Dealer::getHandMultiplier);
	ClassDB::bind_method(D_METHOD("previewHand", "indices"), &Dealer::previewHand);
	ClassDB::bind_method(D_METHOD("calculatePoints"), &Dealer::calculatePoints);
	ClassDB::bind_method(D_METHOD("returnAllToDeck"), &Dealer::returnAllToDeck);
	ClassDB::bind_method(D_METHOD("clearPlayHandToDiscard"), &Dealer::clearPlayHandToDiscard);

	//Getters
	ClassDB::bind_method(D_METHOD("getHandSize"), &Dealer::getHandSize);
	ClassDB::bind_method(D_METHOD("getDeckSize"), &Dealer::getDeckSize);
	ClassDB::bind_method(D_METHOD("getPlaySize"), &Dealer::getPlaySize);
	ClassDB::bind_method(D_METHOD("getDiscardSize"), &Dealer::getDiscardSize);
	ClassDB::bind_method(D_METHOD("getHandCard", "index"), &Dealer::getHandCard);
	ClassDB::bind_method(D_METHOD("getPlayCard", "index"), &Dealer::getPlayCard);
	ClassDB::bind_method(D_METHOD("getLastHandType"), &Dealer::getLastHandType);

	//Score / round
	ClassDB::bind_method(D_METHOD("getRoundPoints"), &Dealer::getRoundPoints);
	ClassDB::bind_method(D_METHOD("getPoints"), &Dealer::getPoints);
	ClassDB::bind_method(D_METHOD("getGoal"), &Dealer::getGoal);
	ClassDB::bind_method(D_METHOD("setGoal", "newGoal"), &Dealer::setGoal);
	ClassDB::bind_method(D_METHOD("getPlayNumber"), &Dealer::getPlayNumber);
	ClassDB::bind_method(D_METHOD("getMaxPlay"), &Dealer::getMaxPlay);
	ClassDB::bind_method(D_METHOD("getMaxDiscard"), &Dealer::getMaxDiscard);
	ClassDB::bind_method(D_METHOD("getLastBasePoints"), &Dealer::getLastBasePoints);
	ClassDB::bind_method(D_METHOD("getLastMult"), &Dealer::getLastMult);
	ClassDB::bind_method(D_METHOD("getLastPlayPoints"), &Dealer::getLastPlayPoints);

	//Clearances (jokers)
	ClassDB::bind_method(D_METHOD("getClearanceCap"), &Dealer::getClearanceCap);
	ClassDB::bind_method(D_METHOD("getClearance", "slot"), &Dealer::getClearance);
	ClassDB::bind_method(D_METHOD("switchClearance", "slotA", "slotB"), &Dealer::switchClearance);

	//Signals
	//round_finished(won, round_points): sent by calculatePoints() after the last play of a round.
	ADD_SIGNAL(MethodInfo("round_finished", PropertyInfo(Variant::BOOL, "won"), PropertyInfo(Variant::INT, "round_points")));
}

// ==================== Game Initialize ====================//
Dealer::Dealer() {
	setThisTo(&Debug_drawCard, true); //Debugs

	//Initialize CardArrs;
	hand = nullptr;
	deck = nullptr;
	play = nullptr;
	discard = nullptr;
	clearances = nullptr;
	points = 0;
	roundPoints = 0;
	goal = 100; //Default target; GDScript can change it with setGoal().

	lastHandType = HighCard;
	lastBasePoints = 0;
	lastMult = 1;
	lastPlayPoints = 0;

	playNumber = maxPlay;
	discardNumber = maxDiscard;
}

Dealer::~Dealer() {
	//Frees the CardArr containers. The Card nodes are children of this node, so the scene tree frees them.
	if (hand)
		memdelete(hand);
	if (deck)
		memdelete(deck);
	if (play)
		memdelete(play);
	if (discard)
		memdelete(discard);
	if (clearances)
		memdelete(clearances);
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

	deck = memnew(CardArr(DECK_SIZE));
	discard = memnew(CardArr(DECK_SIZE));
	hand = memnew(CardArr(8));

	play = memnew(CardArr(5)); //Default cards per play is 5.
	clearances = memnew(Clearance); //Default joker slots is 5.

	if (deck->isEmpty()) {
		generateDeck();
	}

	/*
	// Debug_debug Purposes

	displayCardInfo("Deck", deck, deck->cap);
	shuffleCard(deck, deck->cap);
	displayCardInfo("Deck", deck, deck->cap);

	if (Debug_debug)
		print_line(hand->cap - hand->size);

	drawCards(8);
	displayCardInfo("Hand", hand, hand->cap);

	for (int i = 0; i < play->cap; i++) {
		pickCard(0); //Placeholder: plays the first 5 cards. takeAt shifts the hand, so index 0 each time.
	}
	displayCardInfo("Play", play, play->cap);

	calculatePoints();

	/*/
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
	if (deck == nullptr || deck->isEmpty()) {
		if (deck != nullptr)
			memdelete(deck);
		deck = memnew(CardArr(DECK_SIZE));
	} else {
		return;
	}

	for (int i = 0; i < EvidenceType::TypeCount; i++) {
		for (int j = 0; j < EvidenceLetter::NameCount; j++) {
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

void Dealer::displayCardInfo(godot::String arrName, CardArr *arr, int cap, bool showNull) {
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
			Card *card = arr->array[i];
			if (evi != nullptr)
				print_line("[", arrName, "] Index ", i, ":  ", card->typeToString(), " ", card->letterToString());
			else
				print_line("[", arrName, "] Index ", i, ": card has no Evidence variable");
		} else if (showNull) {
			print_line("[", arrName, "] Index ", i, ": nullptr");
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

//Moves hand[index] into discard. Bound to GDScript, so every input is checked first.
void Dealer::discardCard(int index) {
	if (Debug_debug && Debug_startEnd)
		print_line("[discardCards(", index, ")] Start");

	if (hand == nullptr || discard == nullptr) {
		print_error("[Dealer::discardCard()] Error: called before hand/discard were created.");
		return;
	}
	if (index < 0 || index >= hand->size) {
		//Checked here because CardArr::takeAt() asserts on a bad index.
		print_error("[Dealer::discardCard()] Error: invalid hand index ", index, " (hand size ", hand->size, ").");
		return;
	}

	discard->push_back(hand->takeAt(index)); //Removes the card from the hand, then adds it to discard.

	if (Debug_debug && Debug_startEnd)
		print_line("[discardCards(", index, ")] End");
}

//Moves hand[index] into play. Bound to GDScript, so every input is checked first.
void Dealer::pickCard(int index) {
	if (Debug_debug && Debug_startEnd)
		print_line("[pickCard(", index, ")] Start");
	if (hand == nullptr || play == nullptr) {
		print_error("[Dealer::pickCard()] Error: called before hand/play were created.");
		return;
	}
	if (index < 0 || index >= hand->size) {
		//Checked here because CardArr::takeAt() asserts on a bad index.
		print_error("[Dealer::pickCard()] Error: invalid hand index ", index, " (hand size ", hand->size, ").");
		return;
	}
	if (play->size >= play->cap) {
		//Checked here because CardArr::push_back() would grow play past 5 instead of refusing.
		print_error("[Dealer::pickCard()] Error: play is full (", play->cap, " cards).");
		return;
	}

	play->push_back(hand->takeAt(index)); //Removes the card from the hand, then adds it to play.

	if (Debug_debug && Debug_startEnd)
		print_line("[pickCard(", index, ")] End");
}

void Dealer::returnAllToDeck() {
	if (deck == nullptr || hand == nullptr || play == nullptr || discard == nullptr) {
		print_error("[Dealer::returnAllToDeck()] Error: called before the piles were created.");
		return;
	}

	while (!hand->isEmpty()) {
		deck->push_back(hand->pop_back());
	}

	while (!play->isEmpty()) {
		deck->push_back(play->pop_back());
	}

	while (!discard->isEmpty()) {
		deck->push_back(discard->pop_back());
	}
}

void Dealer::clearPlayHandToDiscard() {
	if (hand == nullptr || play == nullptr || discard == nullptr) {
		print_error("[Dealer::clearPlayHandToDiscard()] Error: called before the piles were created.");
		return;
	}

	while (!play->isEmpty()) {
		discard->push_back(play->pop_back());
	}
	while (!hand->isEmpty()) {
		discard->push_back(hand->pop_back());
	}
}
// ==================== GDScript Wrappers ====================//
//These only take/return int, void or Card*, so bind_method can register them.

void Dealer::shuffleDeck() {
	if (deck == nullptr || deck->isEmpty()) {
		print_error("[Dealer::shuffleDeck()] Error: called before the deck was created.");
		return;
	}
	shuffleCard(deck, deck->cap);
}

void Dealer::drawToHand(int amt) {
	if (deck == nullptr || hand == nullptr) {
		//Checked here so drawCards()'s assert is never reached from GDScript.
		print_error("[Dealer::drawToHand()] Error: called before deck/hand were created.");
		return;
	}
	drawCards(amt); //amt <= 0 fills the hand.
}

//Helpers for the getters: safe size / safe index into any pile.
static int pileSize(CardArr *arr) {
	return (arr == nullptr) ? 0 : arr->size;
}

static Card *pileCard(CardArr *arr, int index) {
	if (arr == nullptr || index < 0 || index >= arr->size) {
		return nullptr; //GDScript receives null.
	}
	return arr->array[index];
}

int Dealer::getHandSize() {
	return pileSize(hand);
}
int Dealer::getDeckSize() {
	return pileSize(deck);
}
int Dealer::getPlaySize() {
	return pileSize(play);
}
int Dealer::getDiscardSize() {
	return pileSize(discard);
}

Card *Dealer::getHandCard(int index) {
	return pileCard(hand, index);
}
Card *Dealer::getPlayCard(int index) {
	return pileCard(play, index);
}

int Dealer::getLastHandType() {
	return lastHandType;
}

int Dealer::getRoundPoints() {
	return roundPoints;
}
int Dealer::getPoints() {
	return points;
}
int Dealer::getGoal() {
	return goal;
}
void Dealer::setGoal(int newGoal) {
	goal = newGoal;
}
int Dealer::getPlayNumber() {
	return playNumber;
}
int Dealer::getMaxPlay() {
	return maxPlay;
}
int Dealer::getMaxDiscard() {
	return maxDiscard;
}
int Dealer::getLastBasePoints() {
	return lastBasePoints;
}
double Dealer::getLastMult() {
	return lastMult;
}
int Dealer::getLastPlayPoints() {
	return lastPlayPoints;
}

int Dealer::getClearanceCap() {
	return (clearances == nullptr) ? 0 : clearances->cap;
}
int Dealer::getClearance(int slot) {
	if (clearances == nullptr || slot < 0 || slot >= clearances->cap) {
		return Clearances::ClearanceCount;
	}
	return clearances->clearance[slot];
}
bool Dealer::switchClearance(int slotA, int slotB) {
	if (clearances == nullptr) {
		print_error("[Dealer::switchClearance()] Error: called before clearances were created.");
		return false;
	}
	return clearances->switchTo(slotA, slotB);
}
// ==================== GDScript Wrappers ====================//

bool isDivBy(unsigned long long a, unsigned long long b) { //Helper for calculation.
	if (a == 0 || b == 0) //0 is never a valid ID, and % 0 is undefined.
		return false;
	return (a % b == 0);
}

// Evaluate visible cards without moving them or consuming a play.
Dictionary Dealer::previewHand(const PackedInt32Array &indices) const {
	Dictionary result;
	if (!hand || !play || !clearances || indices.is_empty() || indices.size() > play->cap)
		return result;

	std::vector<Card *> visible;
	for (int i = 0; i < indices.size(); ++i) {
		int index = indices[i];
		if (index < 0 || index >= hand->size || indices.find(index) != i)
			return result;
		visible.push_back(hand->array[index]);
	}
	const ScoreFactors factors = evaluateCards(visible.data(), static_cast<int>(visible.size()));
	result["type"] = static_cast<int>(factors.type);
	result["base"] = factors.base;
	result["multiplier"] = factors.multiplier;
	result["doublings"] = factors.doublings;
	return result;
}

double Dealer::getHandMultiplier(int type) const {
	//                      High, Pair, 2Pair, Three, Str,  Flush, Full, Four, Five, SFlush,
	static constexpr double handMult[HandCount] = { 1.0, 1.1, 1.2, 1.3, 1.4, 1.5, 1.6, 1.8, 2.0, 2.5 };
	return type >= 0 && type < HandCount ? handMult[type] : 0.0;
}

Dealer::ScoreFactors Dealer::evaluateCards(Card *const *cards, int count) const {
	int totalPoints = 0;

	double totalMult = 1;
	//One bucket per type / per letter. The constructor zeroes llist, and the destructor frees it at the end of this function.
	Hash EviType(EvidenceType::TypeCount);
	Hash EviLet(EvidenceLetter::NameCount);

	int *type_bucket = EviType.llist; //type_bucket[t] = how many played cards have type t.
	int *lett_bucket = EviLet.llist; //lett_bucket[l] = how many played cards have letter l.

	for (int i = 0; i < count; i++) //Put each played card into its buckets.
	{
		Card *card = cards[i];
		if (card == nullptr || card->getEvi() == nullptr) {
			print_error("[Dealer::calculatePoints()] Error: found an invalid card in play.");
			continue;
		}
		type_bucket = EviType.hash(card->getEvi()->getEviType(), type_bucket);
		lett_bucket = EviLet.hash(card->getEvi()->getEviName(), lett_bucket);
	}

	int *sortedType = EviType.sortDescending(type_bucket);
	int *sortedLett = EviLet.sortDescending(lett_bucket);

	HandType handType = classifyHand(sortedLett, sortedType, count, lett_bucket); //lett_bucket is still unsorted.
	totalMult *= getHandMultiplier(handType);
	for (int i = 0; i < EvidenceLetter::NameCount; i++) {
		totalPoints += lett_bucket[i] * (i + 1);
	}

	for (int i = 0; i < clearances->cap; i++) {
		clearances->applyMultiplier(clearances->clearance[i], &totalPoints, &totalMult, type_bucket, lett_bucket);
	}

	if (playNumber == 1 && clearances->ifHas(LastMinuteObjection)) {
		totalMult += 25;
	}
	const int doublings = playNumber == maxPlay ? clearances->ifHas(StatureOfLimitations) : 0;
	godot::memdelete_arr(sortedType);
	godot::memdelete_arr(sortedLett);
	return { handType, totalPoints, totalMult, doublings };
}

void Dealer::skipRound() {
	if (!hand || !play || !discard)
		return;
	clearPlayHandToDiscard();
	roundPoints = goal;
	finishRound();
}

void Dealer::finishRound() {
	const bool won = roundPoints >= goal;
	const int finishedRoundPoints = roundPoints;
	points += roundPoints;
	roundPoints = 0;
	playNumber = maxPlay;
	discardNumber = maxDiscard;

	bool addition = (rand() % 10);
	goal *= goalMult;
	goalMult *= goalMultIncrease;
	goal += goal * addition / 100;
	emit_signal("round_finished", won, finishedRoundPoints);
}

void Dealer::calculatePoints() {
	if (play == nullptr || play->size <= 0 || clearances == nullptr) {
		return; //Nothing played, or called before _ready().
	}
	const ScoreFactors factors = evaluateCards(play->array, play->size);
	const HandType handType = factors.type;
	lastHandType = handType;
	const int totalPoints = factors.base;
	const double totalMult = factors.multiplier;

	if (Debug_debug) {
		print_line("Total Points: ", totalPoints);
		print_line("Total Multiplier: ", totalMult, "x");
	}

	if (Debug_debug) {
		switch (handType) {
			case 0:
				print_line("High Card");
				break;

			case 1:
				print_line("Pair");
				break;

			case 2:
				print_line("Two Pair");
				break;

			case 3:
				print_line("Three of a Kind");
				break;

			case 4:
				print_line("Straight");
				break;

			case 5:
				print_line("Flush");
				break;
			case 6:
				print_line("Full House");
				break;

			case 7:
				print_line("Four of a Kind");
				break;

			case 8:
				print_line("Five of a Kind");
				break;

			case 9:
				print_line("Straight Flush");
				break;

			default:
				break;
		}
	}

	int calculatedPoints = ceil(totalPoints * totalMult);
	for (int i = 0; i < factors.doublings; i++) {
		calculatedPoints *= 2;
	}

	if (Debug_debug)
		print_line("Calculated Points: ", calculatedPoints);

	roundPoints += calculatedPoints;

	//For the score display (getLastBasePoints / getLastMult / getLastPlayPoints).
	lastBasePoints = totalPoints;
	lastMult = totalMult;
	lastPlayPoints = calculatedPoints;

	clearPlayHandToDiscard();
	playNumber--;

	if (playNumber == 0) {
		finishRound();
	}
	

	/*
	unsigned int totalPoints = 0;
	unsigned long long totalID = 1; //64-bit: a 5-card product can reach ~3.3e12.
	for (int i = 0; i < play->size; i++) {
		Card *card = play->array[i];
		if (card == nullptr || card->getCardId() <= 0) {
			print_error("[Dealer::calculatePoints()] Error: found an invalid card in play.");
			assert(card != nullptr && card->getCardId() > 0); //Stop the Program.
			return 0;
		}
		totalPoints += card->getCardValue();
		totalID *= (unsigned long long)card->getCardId();
	}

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
	double pair_mult = 1.1;
	double three_mult = 1.1;
	double four_mult = 1.1;
	double five_mult = 1.1;
	double straight_mult = 1.1;
	double flush_mult = 1.1;
	double straightFlush_mult = 1.1;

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
			if (fullHouse) {
				totalMultipliers *= three_mult * pair_mult;
			} else {
				totalMultipliers *= three_mult;
			}
		} else if (isDivBy(totalID, a_pair) || isDivBy(totalID, b_pair) || isDivBy(totalID, c_pair) || isDivBy(totalID, d_pair) || isDivBy(totalID, e_pair)) {
			totalMultipliers *= pair_mult;
		} else {
			totalMultipliers *= highCard_mult;
		}
	}
	resultPoints = (unsigned int)ceil(totalPoints * totalMultipliers);
	return (int)resultPoints;
	*/
}
// ==================== Game Loop ==================== //

//L, T = sorted letter / type counts. letters = UNSORTED letter counts (to know which letter is missing).
HandType classifyHand(int *L, int *T, int n, int *letters) {
	bool flush = (n == 5 && T[0] == 5);
	//5 different letters out of 6, so exactly one is missing.
	//It is a straight only if the missing one is at an end: A-E (no F) or B-F (no A).
	bool straight = (n == 5 && L[0] == 1 && (letters[A] == 0 || letters[F] == 0));

	if (straight && flush)
		return StraightFlush;
	if (L[0] == 5)
		return FiveKind;
	if (L[0] == 4)
		return FourKind;
	if (L[0] == 3 && L[1] == 2)
		return FullHouse;
	if (flush)
		return Flush;
	if (straight)
		return Straight;
	if (L[0] == 3)
		return ThreeKind;
	if (L[0] == 2 && L[1] == 2)
		return TwoPair;
	if (L[0] == 2)
		return HandType::Pair;
	return HighCard;
}