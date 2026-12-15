//Dealer is going to handle the Card generation, storing of Deck, Shuffling, and Card type checking.
#pragma once
#include "cardClass.h"
#include "godot_cpp/classes/wrapped.hpp"
#include <godot_cpp/classes/node2d.hpp>

using namespace godot;	

class Dealer: public Node2D {
	GDCLASS(Dealer, Node2D)

private:
    Card **discard; //Array of Card pointers.
	int discardSize;
    Card **hand; 
	int handSize;
    Card **deck;
	int deckSize;


protected:
	static void _bind_methods();

public:
	Dealer();
	~Dealer() override = default;

	void _process(double delta) override;
	void _ready() override;

	void generateCard();
	void clearCard();

	Card ** initializeCardArr(int max);

	Card ** shuffleCards(int max, Card ** arr);
	void displayCardInfo(int max, Card** arr);
};