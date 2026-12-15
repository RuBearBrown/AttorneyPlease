//card.cpp
#include "cardClass.h"

void Card::_bind_methods() {
	ClassDB::bind_method(D_METHOD("testMethod"), &Card::testMethod);
}

// ==================== Game Initialize ====================//
void Card::_ready() {
}
// ==================== Game Initialize ====================//

// ==================== Game Loop ====================//
void Card::_process(double delta) {
	Vector2 new_position = Vector2(
			testValue + (testValue * sin(time_passed * 2.0)),
			testValue + (testValue * cos(time_passed * 1.5)));

	set_position(new_position);
}

void Card::testMethod() {
	print_line("This is a test method");
}

// ==================== Game Loop ====================//

void Card::setEvi(EvidenceType evi_type, int evi_let) {
	evi = memnew(Evidence(evi_type, evi_let));

	godot::String tempPath;
	if (evi->textureDir != "") {
		tempPath = evi->textureDir;
	} else {
		tempPath = "res://icon.svg";
	}
	auto texture = ResourceLoader::get_singleton()->load(tempPath);
	set_texture(texture);
}

void Card::setEvi(EvidenceType evi_type) { //For quick Initialization
	evi = memnew(Evidence(evi_type, EvidenceName::NameCount));

	godot::String tempPath;
	tempPath = "res://icon.svg";

	auto texture = ResourceLoader::get_singleton()->load(tempPath);
	set_texture(texture);
}

void Card::setEvi(int evi_type /*0 to 4*/, int evi_let /*0 to 4*/) {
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

Evidence *Card::getEvi() {
	return evi;
}

Card::Card() {
	testValue = 10;
	time_passed = 0.0;
	speed = 1.0;

	evi = memnew(Evidence(EvidenceType::TypeCount, EvidenceName::NameCount));
}