//card.cpp
#include "dealerClass.h"
#include "debug.h"
#include <random>

void Dealer::_bind_methods() {
	ClassDB::bind_method(D_METHOD("generateCard"), &Dealer::generateCard);
}

// ==================== Game Initialize ====================//
Dealer::Dealer() {
}

void Dealer::_ready() {
	/*

	On Ready:
	Initialize variables.

	Allocate Space for the Deck for cards to be added into.
	Generate the Cards.
	Put each new card into the Array as they get generated.
	*/
	setDebugTo(true); //To show debug lines.

	deckSize = 25;
	deck = initializeCardArr(deckSize);
	discardSize = deckSize;
	discard = initializeCardArr(discardSize);
	handSize = 7;
	hand = initializeCardArr(handSize);

	deck = memnew_arr(Card *, 25); //Make 25 empty Card pointer containers.
	generateCard();

	displayCardInfo(deckSize, deck);

	deck = shuffleCards(deckSize, deck);
    
	displayCardInfo(deckSize, deck);
}
// ==================== Game Initialize ====================//

// ==================== Game Loop ====================//
void Dealer::_process(double delta) {
}
// ==================== Game Loop ====================//

void Dealer::generateCard() {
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
}

void Dealer::clearCard() {
}

Card** Dealer::shuffleCards(int max, Card **arr) {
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

Card **Dealer::initializeCardArr(int max) {
	Card **res = memnew_arr(Card *, max);
	for (int i = 0; i < max; i++) {
		Card *tempCard = nullptr;
		res[i] = tempCard;
	}
	return res;
}