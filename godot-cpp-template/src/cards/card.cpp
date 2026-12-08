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
	auto texture = ResourceLoader::get_singleton()->load(evi->textureDir);
    set_texture(texture);
}

Card::Card() {
	testValue = 10;
	time_passed = 0.0;
	speed = 1.0;
}