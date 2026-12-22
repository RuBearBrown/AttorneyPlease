//card.cpp
#include "cardClass.h"
#include <assert.h>
#include <climits> //For INT_MIN.
#include <limits>

void Card::_bind_methods() {
	ClassDB::bind_method(D_METHOD("getEvidenceType"), &Card::getCardType);
	ClassDB::bind_method(D_METHOD("getCardValue"), &Card::getCardValue);
	ClassDB::bind_method(D_METHOD("getCardId"), &Card::getCardId);
	ClassDB::bind_method(D_METHOD("getCardType"), &Card::getCardType);
	ClassDB::bind_method(D_METHOD("getCardLetter"), &Card::getCardLetter);
}

// ==================== Game Initialize ====================//
CardArr::CardArr(int amt) {
	array = memnew_arr(Card *, amt);
	for (int i = 0; i < amt; i++) {
		array[i] = nullptr;
	}
	size = 0;
	cap = amt;
}

CardArr::~CardArr() {
	//Frees only the pointer block. The Card nodes are owned by the scene tree.
	if (array != nullptr) {
		memdelete_arr(array);
		array = nullptr;
	}
}

Card::Card() {
	evi = nullptr;
}

Card::~Card() {
	if (evi != nullptr) {
		memdelete(evi);
		evi = nullptr;
	}
}

void Card::_ready() {
}

// ==================== Game Initialize ====================//

// ==================== Game Loop ====================//
void Card::_process(double delta) {
}
// ==================== Game Loop ====================//

// ==================== Card ====================//

void Card::setEvi(int evi_type /*0 to 4*/, int evi_let /*0 to 5*/) { //For iterations.
	switch (evi_type) {
		case 0:
			setEvi(EvidenceType::Testimonial, evi_let);
			break;
		case 1:
			setEvi(EvidenceType::Documentary, evi_let);
			break;
		case 2:
			setEvi(EvidenceType::Physical, evi_let);
			break;
		case 3:
			setEvi(EvidenceType::Forensic, evi_let);
			break;
		case 4:
			setEvi(EvidenceType::Circumstancial, evi_let);
			break;

		default:

			break;
	}
}

void Card::setEvi(EvidenceType evi_type, int evi_let) {
	if (evi != nullptr) {
		memdelete(evi); //Don't leak the previous evidence.
	}
	evi = memnew(Evidence(evi_type, evi_let));
}

void Card::setEvi(EvidenceType evi_type) { //For quick Initialization
	if (evi != nullptr) {
		memdelete(evi); //Don't leak the previous evidence.
	}
	evi = memnew(Evidence(evi_type, EvidenceLetter::NameCount));
}

Evidence *Card::getEvi() {
	return evi;
}

int64_t Card::getCardId() {
	return get_instance_id();
}

int Card::getCardValue() {
	return getCardLetter() + 1;
}

int Card::getCardType() {
	return evi ? evi->evidence_type : -1;
}

int Card::getCardLetter() {
	return evi ? evi->evidence_letter : -1;
}

godot::String Card::typeToString() {
	int type = evi->getEviType();

	switch (type) {
		case 0:
			return "Testimonial";
			break;
		case 1:
			return "Documentary";
			break;
		case 2:
			return "Physical";
			break;
		case 3:
			return "Forensic";
			break;
		case 4:
			return "Circumstancial";
			break;
		case 5:
			return "TypeCount";
			break;
		default:
			break;
	}
	return "Unknown"; //Every path must return a value.
}
godot::String Card::letterToString() {
	int letter = evi->getEviName(); //The letter, not the type.

	switch (letter) {
		case 0:
			return "A";
			break;
		case 1:
			return "B";
			break;
		case 2:
			return "C";
			break;
		case 3:
			return "D";
			break;
		case 4:
			return "E";
			break;
		case 5:
			return "F";
			break;
		case 6:
			return "NameCount";
			break;
		default:
			break;
	}
	return "Unknown"; //Every path must return a value.
}
// ==================== Card ====================//

// ==================== CardArr ====================//

void CardArr::adjustCap() {
	if (size >= cap) {
		Card **tempArr = memnew_arr(Card *, (cap * 2));
		cap *= 2;

		for (int i = 0; i < cap; i++) {
			if (i < size)
				tempArr[i] = array[i];
			else
				tempArr[i] = nullptr;
		}

		memdelete_arr(array);
		array = tempArr;
	}
}

Card *CardArr::pop_front() { //Returns first item;
	Card *res = nullptr;
	if (size > 0) {
		res = array[0];
		for (int i = 0; i < size - 1; i++) { //Stop at size-1: array[size] may be out of bounds.
			array[i] = array[i + 1];
		}
		array[size - 1] = nullptr; //Clear the vacated slot (isEmpty() relies on it).
		size--;
	} else {
		print_error("[CardArr::pop_front()] Error: insufficient size.");
		assert(size > 0); //Stop the Program.
	}
	return res;
}

void CardArr::push_front(Card *card) { //Returns first item;
	adjustCap();

	for (int i = size; i > 0; i--) {
		array[i] = array[i - 1];
	}
	array[0] = card;
	size++;
}

Card *CardArr::pop_back() { //Returns first item;
	Card *res = nullptr;
	if (size > 0) {
		res = array[size - 1];
		array[size - 1] = nullptr; //Clear the vacated slot (isEmpty() relies on it).
		size--;
	} else {
		print_error("[CardArr::pop_back()] Error: insufficient size.");
		assert(size > 0); //Stop the Program.
	}
	return res;
}

void CardArr::push_back(Card *card) { //Returns first item;
	adjustCap();
	array[size++] = card;
}

Card *CardArr::takeAt(int index) { //0th start;
	Card *cursor = nullptr;

	if (index >= 0 && index < size) {
		cursor = array[index];
		for (int i = index; i < size - 1; i++) { //Stop at size-1: array[size] may be out of bounds.
			array[i] = array[i + 1];
		}
		array[size - 1] = nullptr; //Clear the vacated slot (isEmpty() relies on it).
		size--;
	} else {
		print_error("[CardArr::takeAt()] Error: insufficient size / invalid index.");
		assert(index >= 0 && index < size); //Stop the Program.
	}
	return cursor;
}

bool CardArr::isEmpty() {
	if (array == nullptr) {
		return true;
	} else {
		for (int i = 0; i < cap; i++) {
			if (array[i] != nullptr) {
				return false;
			}
		}
	}
	return true;
}
// ==================== CardArr ====================//