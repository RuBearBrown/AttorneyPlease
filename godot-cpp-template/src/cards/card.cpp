#include "cardClass.h"
#include <godot_cpp/classes/resource_loader.hpp>

void Card::_bind_methods() {
	ClassDB::bind_method(D_METHOD("testMethod"), &Card::testMethod);
}


Card::Card() {
    testValue = 10;
    time_passed = 0.0;
    speed = 1.0;
}

void Card::_process(double delta) {
    Vector2 new_position = Vector2 (
        testValue + (testValue * sin(time_passed * 2.0)),
        testValue + (testValue * cos(time_passed * 1.5))
    );

    set_position(new_position);
}

void Card::testMethod() {
    print_line("This is a test method");
}

Evidence Card::setEvi(EvidenceType evi_type, int evi_let) {
    ResourceLoader*rs_ldr = new ResourceLoader();

    evi = new Evidence(evi_type, evi_let);
    auto texture = rs_ldr->load(evi->textureDir);
}