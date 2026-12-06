#include <iostream>
using namespace std;

enum class EvidenceType {
	Testimonial,
	Documentary,
	Physical,
	Forensic,
	Circumstancial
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
    Count, // 25
};

struct Evidence {
	EvidenceType evidence_type;
	EvidenceName evidence_name;
	int evidence_id;

	Evidence(EvidenceType evi_type, int evi_id) {
		evidence_type = evi_type;

		switch (evi_type) {
			case EvidenceType::Testimonial:
				evidence_name = EvidenceName{ (5 * 0) + evi_id };
				break;

			case EvidenceType::Documentary:
				evidence_name = EvidenceName{ (5 * 1) + evi_id };
				break;

			case EvidenceType::Physical:
				evidence_name = EvidenceName{ (5 * 2) + evi_id };
				break;

			case EvidenceType::Forensic:
				evidence_name = EvidenceName{ (5 * 3) + evi_id };
				break;

			case EvidenceType::Circumstancial:
				evidence_name = EvidenceName{ (5 * 4) + evi_id };
				break;

			default:
				break;
		}
	}
};
