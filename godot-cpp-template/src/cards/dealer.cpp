//card.cpp
#include "dealerClass.h"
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
	deckSize = 25;
	deck = memnew_arr(Card *, deckSize);
	discardSize = deckSize;
	discard = memnew_arr(Card *, discardSize);
	handSize = 7;
	hand = memnew_arr(Card *, handSize);

	for (int i = 0; i < deckSize; i++) { //Initialize Deck and Discard
		Card *tempCard = memnew(Card);
		tempCard->setEvi(EvidenceType::TypeCount, EvidenceName::NameCount);
		deck[i] = tempCard;
		discard[i] = tempCard;
		if (i < handSize) {
			hand[i] = tempCard;
		}
	}

	deck = memnew_arr(Card *, 25); //Make 25 empty Card pointer containers.
	generateCard();

	displayCardInfo(deckSize, deck);
	shuffleCards(deckSize, deck);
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
			print_line("Added Card ", i, " ", j);
		}
	}
}

void Dealer::clearCard() {
}

void Dealer::shuffleCards(int max, Card **arr) {
	Card **tempDeck = memnew_arr(Card *, max);
	for (int i = 0; i < max; i++) {
		int randNum = (rand() % max); //Picks a random number

		print_line("Randnum1: ", randNum);

		Card *current = tempDeck[randNum];
		bool test = (current->getEvi()->getEviType() != EvidenceType::TypeCount);
		print_line("Bool ", test);
		print_line("Randnum2: ", randNum);

		while (current->getEvi()->getEviType() != EvidenceType::TypeCount) { //If the tempDeck index is not empty
			print_line("Randnum3: ", randNum);
			randNum = ((randNum + 1) % max); //Linear Probing
		}
		print_line("Randnum4: ", randNum);
		tempDeck[randNum] = arr[i];
	}
	arr = tempDeck;
}

void Dealer::displayCardInfo(int max, Card **arr) {
	for (int i = 0; i < max; i++) {
		print_line("Index ", i, " ", arr[i]->getEvi()->getEviName());
	}
}