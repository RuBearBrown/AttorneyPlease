//card.cpp  (DOCUMENTATION COPY: logic stripped, not compiled)
#include "cardClass.h"

void Card::_bind_methods() {
	//ClassDB::bind_method for getCardType, getCardLetter, typeToString, letterToString.
}

// ==================== Game Initialize ====================//
CardArr::CardArr(int amt) {
	//memnew_arr(Card*, amt), every slot nullptr, size = 0, cap = amt.
}

CardArr::~CardArr() {
	//memdelete_arr(array) only. The Card nodes are children of the Dealer, so Godot frees them.
}

Card::Card() {
	//evi = nullptr.
}

Card::~Card() {
	//memdelete(evi) if set.
}

void Card::_ready() {} //Empty.

// ==================== Game Loop ====================//
void Card::_process(double delta) {} //Empty.

// ==================== Card ====================//
void Card::setEvi(int evi_type, int evi_let) {
	//switch on 0..4 -> calls setEvi(EvidenceType, evi_let). Used by Dealer::generateDeck() loops.
}

void Card::setEvi(EvidenceType evi_type, int evi_let) {
	//memdelete the old evi (no leak), then evi = memnew(Evidence(evi_type, evi_let)).
}

void Card::setEvi(EvidenceType evi_type) {
	//Same as above with the letter set to NameCount.
}

Evidence *Card::getEvi() {
	//Returns evi.
}

int Card::getCardType() {
	//Returns evi->evidence_type as int.
}

int Card::getCardLetter() {
	//Returns evi->evidence_letter as int.
}

godot::String Card::typeToString() {
	//switch on evi->getEviType(): "Testimonial", "Documentary", "Physical", "Forensic", "Circumstancial" ("Unknown" otherwise).
}

godot::String Card::letterToString() {
	//switch on evi->getEviName(): "A" to "F" ("Unknown" otherwise).
}

// ==================== CardArr ====================//
void CardArr::adjustCap() {
	//If size >= cap: memnew_arr a 2x array, copy the cards over, memdelete_arr the old one.
}

Card *CardArr::pop_front() {
	//Returns array[0], shifts the rest left, nulls the freed slot, size--.
	//Empty -> print_error + assert.
}

void CardArr::push_front(Card *card) {
	//adjustCap(), shift everything right, array[0] = card, size++.
}

Card *CardArr::pop_back() {
	//Returns array[size-1], nulls it, size--. Empty -> print_error + assert.
}

void CardArr::push_back(Card *card) {
	//adjustCap(), array[size++] = card.
}

Card *CardArr::takeAt(int index) {
	//Returns array[index], shifts the cards after it left, nulls the freed slot, size--.
	//Bad index -> print_error + assert (Dealer checks the index before calling).
}

bool CardArr::isEmpty() {
	//True if array is null or every slot is nullptr.
}
