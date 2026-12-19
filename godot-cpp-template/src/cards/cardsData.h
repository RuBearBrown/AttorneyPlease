//cardData.h
#pragma once
#include <string>
#include <godot_cpp/godot.hpp>
#include <godot_cpp/variant/string.hpp>

using namespace std;

enum EvidenceType : int {
	Testimonial,
	Documentary,
	Physical,
	Forensic,
	Circumstancial,
	TypeCount, //For counting and as "Uninitialized" type.
};

enum EvidenceName : int {
	//Testimonial
	Alibi, // 0
	Bystander_Testimony, // 1
	Confession, // 2
	Deposition, // 3
	Eyewitness, // 4
	//Documentary Evidence
	Affidavit, // 5
	Bank_Statement, // 6
	Contract, // 7
	Deed, // 8
	Email, // 9
	//Physical Evidence
	Ammunition, // 10
	Broken_Lock, // 11
	Clothing, // 12
	Debris, // 13
	Evidence_Bag, // 14
	//Forensic Evidence
	Autopsy_Report, // 15
	Blood_Splatter_Analysis, // 16
	Cause_of_Death, // 17
	DNA_Sample, // 18
	Exhumation_Report, // 19
	//Circumstancial Evidence
	Anonymous_Tip, // 20
	Behavioural_Change, // 21
	Criminal_Record, // 22
	Deleted_Messages, // 23
	Evasive_Behavior, // 24
	////For counting and as "Uninitialized" type.
	NameCount, // 25
};

struct Evidence {
	EvidenceType evidence_type; //Testimonial, Documentary, Physical, Forensic or Circumstancial
	EvidenceName evidence_name; //Actual name, to be determined.
	int evidence_letter; //A B C D or E
	int evidence_id; //Primes for category.

	int A, B, C, D, E, Tes, Doc, Phy, For, Cir;

	Evidence(EvidenceType evi_type, int evi_let /* 0 to 4 */) {
		A = 2;
		B = 3;
		C = 5;
		D = 7;
		E = 11;
		Tes = 13;
		Doc = 17;
		Phy = 19;
		For = 23;
		Cir = 29;

		evidence_id = 0; //0 = invalid, so out-of-range letters never leave garbage here.
		evidence_name = EvidenceName::NameCount;

		evidence_type = evi_type;
		evidence_letter = evi_let;

		switch (evi_type) {
			case EvidenceType::Testimonial:
				evidence_name = EvidenceName{ (5 * 0) + evi_let };
				switch (evi_let) {
					case 0: //Letter A
						evidence_id = A * Tes;
						break;
					case 1: //Letter B
						evidence_id = B * Tes;
						break;
					case 2: //Letter C
						evidence_id = C * Tes;
						break;
					case 3: //Letter D
						evidence_id = D * Tes;
						break;
					case 4: //Letter E
						evidence_id = E * Tes;
						break;
					default:
						break;
				}
				break;

			case EvidenceType::Documentary:
				evidence_name = EvidenceName{ (5 * 1) + evi_let };
				switch (evi_let) {
					case 0: //Letter A
						evidence_id = A * Doc;
						break;
					case 1: //Letter B
						evidence_id = B * Doc;
						break;
					case 2: //Letter C
						evidence_id = C * Doc;
						break;
					case 3: //Letter D
						evidence_id = D * Doc;
						break;
					case 4: //Letter E
						evidence_id = E * Doc;
						break;
					default:
						break;
				}
				break;

			case EvidenceType::Physical:
				evidence_name = EvidenceName{ (5 * 2) + evi_let };
				switch (evi_let) {
					case 0: //Letter A
						evidence_id = A * Phy;
						break;
					case 1: //Letter B
						evidence_id = B * Phy;
						break;
					case 2: //Letter C
						evidence_id = C * Phy;
						break;
					case 3: //Letter D
						evidence_id = D * Phy;
						break;
					case 4: //Letter E
						evidence_id = E * Phy;
						break;
					default:
						break;
				}
				break;

			case EvidenceType::Forensic:
				evidence_name = EvidenceName{ (5 * 3) + evi_let };
				switch (evi_let) {
					case 0: //Letter A
						evidence_id = A * For;
						break;
					case 1: //Letter B
						evidence_id = B * For;
						break;
					case 2: //Letter C
						evidence_id = C * For;
						break;
					case 3: //Letter D
						evidence_id = D * For;
						break;
					case 4: //Letter E
						evidence_id = E * For;
						break;
					default:
						break;
				}
				break;

			case EvidenceType::Circumstancial:
				evidence_name = EvidenceName{ (5 * 4) + evi_let };
				switch (evi_let) {
					case 0: //Letter A
						evidence_id = A * Cir;
						break;
					case 1: //Letter B
						evidence_id = B * Cir;
						break;
					case 2: //Letter C
						evidence_id = C * Cir;
						break;
					case 3: //Letter D
						evidence_id = D * Cir;
						break;
					case 4: //Letter E
						evidence_id = E * Cir;
						break;
					default:
						break;
				}
				break;

			default:
				evidence_id = 0;
				break;
		}
	}
	
	EvidenceType getEviType() {
		return evidence_type;
	}
	EvidenceName getEviName() {
		return evidence_name;
	}
	
	int getEviId() {
		return evidence_id;
	}
};
