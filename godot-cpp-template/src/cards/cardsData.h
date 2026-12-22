//cardData.h
#pragma once
#include <godot_cpp/core/memory.hpp> //memnew_arr / memdelete_arr.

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

enum Clearances: int {
PaperTrail,
ForensicDoctrine,
EyewitnessStandard,
Undeniable,
CircumstancialWeb,
StatureOfLimitations,
LastMinuteObjection,
ClearanceCount
};

struct Clearance {
	Clearances *clearance;
	int cap; //Number of slots.

	//Default of 5 slots, so memnew(Clearance) works. Empty slots hold ClearanceCount.
	Clearance(int amt = 5) {
		cap = amt;
		clearance = memnew_arr(Clearances, amt);
		for(int i = 0; i < amt; i++) {
			clearance[i] = Clearances::ClearanceCount;
		}
	}

	~Clearance() {
		memdelete_arr(clearance); //memnew_arr pairs with memdelete_arr.
	}

	Clearance(const Clearance &) = delete; //Copying would make two Clearances free the same array.
	Clearance &operator=(const Clearance &) = delete;

    void addToArray(Clearances* joker);
};

