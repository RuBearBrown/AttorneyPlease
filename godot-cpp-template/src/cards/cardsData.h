//cardData.h
#pragma once

using namespace std;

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
	////For counting and as "Uninitialized" type.
	NameCount, // 5
};

struct Evidence {
	EvidenceType evidence_type; //Testimonial, Documentary, Physical, Forensic or Circumstancial
	EvidenceLetter evidence_letter;

	Evidence(EvidenceType evi_type, int evi_let /* 0 to 4 */) {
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
