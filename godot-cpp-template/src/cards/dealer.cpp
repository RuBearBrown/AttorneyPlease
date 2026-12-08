//card.cpp
#include "dealerClass.h"

void Dealer::_bind_methods() {
	ClassDB::bind_method(D_METHOD("testAddCard"), &Dealer::testAddCard);
}

// ==================== Game Initialize ====================//
Dealer::Dealer() {

}

void Dealer::_ready() {
    Card *testCard = memnew(Card);
    testCard->setEvi(EvidenceType:: Testimonial, 2);
    
    testAddCard(testCard);
}
// ==================== Game Initialize ====================//

// ==================== Game Loop ====================//
void Dealer::_process(double delta) {
}
// ==================== Game Loop ====================//

void Dealer::testAddCard(Card *testCard) {
    print_line("Adding Child");
    add_child(testCard);
}