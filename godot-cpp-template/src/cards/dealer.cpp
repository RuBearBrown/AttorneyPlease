//card.cpp
#include "dealerClass.h"
#include "debug.h" //For all the if(debug) lines.
#include <random>

void Dealer::_bind_methods() {
	ClassDB::bind_method(D_METHOD("generateDeck"), &Dealer::generateDeck);
}

// ==================== Game Initialize ====================//
Dealer::Dealer() {
}

void Dealer::_ready() {
	/*
	On Ready:
	Initialize variables.

	Generate the Cards.
	Put each new card into the Array as they get generated.
	Shuffle cards.
	*/
	setAllTo(true); //To show if(debug) lines.

	deckCap = 25;
	deckSize = 0;
	deck = initializeCardArr(deckCap);

	discardSize = deckCap;
	discardSize = 0;
	discard = initializeCardArr(discardCap);

	handCap = 7;
	handSize = 0;
	hand = initializeCardArr(handCap);

	generateDeck();

	displayCardInfo(deckCap, deck);
	deck = shuffleCards(deckCap, deck);
	displayCardInfo(deckCap, deck);

	if (debug)
		print_line(handCap - handSize);
        
	hand = drawCards(handCap - handSize);

	displayCardInfo(handCap, hand);
}
// ==================== Game Initialize ====================//

// ==================== Game Loop ====================//
void Dealer::_process(double delta) {
}
// ==================== Game Loop ====================//

void Dealer::generateDeck() {
	int index = 0;

	for (int i = 0; i < EvidenceType::TypeCount; i++) {
		for (int j = 0; j < 5; j++) {
			Card *blankCard = memnew(Card);
			blankCard->setEvi(i, j);
			add_child(blankCard);
			deck[index++] = blankCard;
			if (debug)
				print_line("Added Card ", i, " ", j);
		}
	}
	deckSize = 25;
}

void Dealer::clearCard(int *size) {
}

Card **Dealer::shuffleCards(int max, Card **arr) {
	Card **tempDeck = initializeCardArr(max);
	for (int i = 0; i < max; i++) {
		int randNum = (rand() % max); //Picks a random number
		if (debug)
			print_line("[shuffleCards] randnum: ", randNum);
		Card *current = tempDeck[randNum];
		while (current != nullptr) { //If the tempDeck index is not empty
			randNum = ((randNum + 1) % max); //Linear Probing
			current = tempDeck[randNum];
		}
		if (debug)
			print_line("[shuffleCards] tempdeck[", i, "] = arr[", randNum, "]");

		tempDeck[randNum] = arr[i];
	}
	memdelete_arr(arr);
	return tempDeck;
}

void Dealer::displayCardInfo(int max, Card **arr) {
	for (int i = 0; i < max; i++) {
		print_line("Index ", i, " ", arr[i]->getEvi()->getEviName());
	}
}

Card **Dealer::initializeCardArr(int max, int *size) {
	Card **res = memnew_arr(Card *, max);
	for (int i = 0; i < max; i++) {
		Card *tempCard = nullptr;
		res[i] = tempCard;
	}

	if (size != nullptr) {
		*size = 0;
	}

	return res;
}

Card **Dealer::drawCards(int cap = 7, int *size, Card **arr, int *arr_size) {
	setThisTo(&drawCardDebug, true);

	if (debug && drawCardDebug)
		print_line("[drawCards(", cap, ")] Started");
	if (arr == nullptr) {
		if (arr_size == nullptr) {
			arr_size = &deckSize;
		}
		arr = deck;
	}

	if (debug && drawCardDebug)
		print_line("[drawCards()] Finished setting arr and arr_size.");

	if (size == nullptr) {
		size = &handSize;
	}

	if (debug && drawCardDebug)
		print_line("[drawCards()] Finished setting size.");

	Card **tempCard = initializeCardArr(cap);
	if (debug && drawCardDebug)
		print_line("[drawCards()] Initialized tempCard. (Cap = ", cap, ")");

	for (int i = 0; i < cap; i++) {
		if (debug && drawCardDebug)
			print_line("[drawCards()] tempcard[", i, "] = arr[", i, "]");

		tempCard[i] = arr[i];
		size++;

		if (debug && drawCardDebug)
			print_line("[drawCards()] arr[", i, "] = arr[", i + 1, "]");
		arr[i] = arr[i + 1];
		*arr_size--;
	}

	if (debug && drawCardDebug)
		print_line("[drawCards()] Returning tempCard.");
	return tempCard;
}