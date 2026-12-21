//cardData.h
#pragma once
#include <godot_cpp/core/memory.hpp> //memnew_arr / memdelete_arr.
#include <godot_cpp/core/print_string.hpp> //print_error.

using namespace std;
using namespace godot; //memnew_arr expands to memnew_arr_template, which lives in namespace godot.

enum EvidenceType : int {
	Testimonial, //0
	Documentary, //1
	Physical, //2
	Forensic, //3
	Circumstancial, //4
	TypeCount, // 5, For counting and as "Uninitialized" type.
};

enum EvidenceLetter : int {
	A, // 0
	B, // 1
	C, // 2
	D, // 3
	E, // 4
	F, // 5
	////For counting and as "Uninitialized" type.
	NameCount, // 6
};

//One card per type and letter pair, two copies each: 5 * 6 * 2 = 60.
//Follows the enums, so adding a type or letter updates it automatically.
const int DECK_SIZE = EvidenceType::TypeCount * EvidenceLetter::NameCount * 2;

struct Evidence {
	EvidenceType evidence_type; //Testimonial, Documentary, Physical, Forensic or Circumstancial
	EvidenceLetter evidence_letter;

	Evidence(EvidenceType evi_type, int evi_let /* 0 to 5 */) {
		evidence_type = evi_type;
		evidence_letter = static_cast<EvidenceLetter>(evi_let);
	}

	EvidenceType getEviType() {
		return evidence_type;
	}

	EvidenceLetter getEviName() {
		return evidence_letter;
	}
};

enum Clearances : int {
	PaperTrail, //PaperTrail evidence * 2pts
	ForensicDoctrine, //Forensic + 30pts
	EyewitnessStandard, //Testimonial + 20pts
	Undeniable, //Mult * 1.5x
	CircumstancialWeb, //Circumstancial + 4x
	StatureOfLimitations, //First Presentation * 2 calculatedScore
	LastMinuteObjection, //Final Presenation + 25 mult
	ClearanceCount
};

struct Clearance {
	Clearances *clearance;
	int cap; //Number of slots.
	int size;

	//Default of 5 slots, so memnew(Clearance) works. Empty slots hold ClearanceCount.
	Clearance(int amt = 5) {
		cap = amt;
		size = 0; //Filled slots are clearance[0 .. size-1].
		clearance = memnew_arr(Clearances, amt);
		for (int i = 0; i < amt; i++) {
			clearance[i] = Clearances::ClearanceCount;
		}
	}

	~Clearance() {
		godot::memdelete_arr(clearance); //memnew_arr pairs with memdelete_arr.
	}

	Clearance(const Clearance &) = delete; //Copying would make two Clearances free the same array.
	Clearance &operator=(const Clearance &) = delete;

	//Adds to the end. Returns false (and adds nothing) if every slot is full or joker is invalid.
	bool push_back(Clearances joker) {
		if (size >= cap || joker < 0 || joker >= Clearances::ClearanceCount) {
			print_error("[Clearance::push_back()] Error: full or invalid Clearance.");
			return false;
		}
		clearance[size] = joker;
		size++;
		return true;
	}

	//Adds to the front, shifting the others one slot right. Same rules as push_back.
	bool push_front(Clearances joker) {
		if (size >= cap || joker < 0 || joker >= Clearances::ClearanceCount) {
			print_error("[Clearance::push_front()] Error: full or invalid Clearance.");
			return false;
		}
		for (int i = size; i > 0; i--) {
			clearance[i] = clearance[i - 1];
		}
		clearance[0] = joker;
		size++;
		return true;
	}

	//Removes and returns the last one. Returns ClearanceCount if empty.
	Clearances pop_back() {
		if (size <= 0) {
			print_error("[Clearance::pop_back()] Error: insufficient size.");
			return Clearances::ClearanceCount;
		}
		size--;
		Clearances removed = clearance[size];
		clearance[size] = Clearances::ClearanceCount; //Mark the slot empty again.
		return removed;
	}

	//Swaps the contents of two slots, empty (ClearanceCount) or not, so the player can reorder.
	//Returns false (and changes nothing) if either index is outside 0 .. cap-1.
	bool switchTo(int indexA, int indexB) {
		if (indexA < 0 || indexA >= cap || indexB < 0 || indexB >= cap) {
			print_error("[Clearance::switchTo()] Error: invalid index.");
			return false;
		}
		Clearances temp = clearance[indexA];
		clearance[indexA] = clearance[indexB];
		clearance[indexB] = temp;
		return true;
	}

	//Removes and returns the first one, shifting the others one slot left. Returns ClearanceCount if empty.
	Clearances pop_front() {
		if (size <= 0) {
			print_error("[Clearance::pop_front()] Error: insufficient size.");
			return Clearances::ClearanceCount;
		}
		Clearances removed = clearance[0];
		for (int i = 0; i < size - 1; i++) {
			clearance[i] = clearance[i + 1];
		}
		size--;
		clearance[size] = Clearances::ClearanceCount; //Mark the freed slot empty.
		return removed;
	}

	//How many slots hold this id (0 if none). Checks every slot, so gaps left by switchTo() are fine.
	int ifHas(Clearances id) {
		int count = 0;
		for (int i = 0; i < cap; i++) {
			if (clearance[i] == id) {
				count++;
			}
		}
		return count;
	}

	//Applies ONE slot's effect. Call it once per slot, in slot order; empty slots (ClearanceCount) do nothing.
	//n = how many extra times PaperTrail re-adds the card points (1 = their value is doubled).
	void applyMultiplier(Clearances id, int *totalPoints, double *totalMult, int *type_bucket, int *lett_bucket, int n = 1) {
		if (id != Clearances::ClearanceCount) { //If not invalid.
			switch (id) {
				case PaperTrail: //Adds the letter points again, n times: each card is worth (n + 1) times its value.
					for (int i = 0; i < EvidenceLetter::NameCount; i++) {
						*totalPoints += lett_bucket[i] * (i + 1) * n;
					}
					break;

				case ForensicDoctrine: //+30 points per Forensic card.
					*totalPoints += type_bucket[EvidenceType::Forensic] * 30;
					break;

				case EyewitnessStandard: //+20 points per Testimonial card.
					*totalPoints += type_bucket[EvidenceType::Testimonial] * 20;
					break;

				case Undeniable: //Multiplier x1.5.
					*totalMult *= 1.5;
					break;

				case CircumstancialWeb: //+4 multiplier per Circumstancial card.
					*totalMult += 4 * type_bucket[EvidenceType::Circumstancial];
					break;

				//StatureOfLimitations is not handled here: Dealer::calculatePoints() checks it with ifHas()
				//after calculatedPoints is known.

				default:
					break;
			}
		}
	}
};
/*
	PaperTrail, //PaperTrail evidence * 2pts
	ForensicDoctrine, //Forensic + 30pts
	EyewitnessStandard, //Testimonial + 20pts
	Undeniable, //Mult * 1.5x
	CircumstancialWeb, //Circumstancial + 4x
	StatureOfLimitations, //First Presentation * 2 calculatedScore
	LastMinuteObjection, //Final Presenation + 25 mult
	ClearanceCount
*/