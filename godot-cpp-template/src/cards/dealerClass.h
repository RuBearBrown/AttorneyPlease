//Dealer is going to handle the Card generation, storing of Deck, Shuffling, and Card type checking.
#pragma once
#include "cardClass.h"
#include "godot_cpp/classes/wrapped.hpp"
#include <godot_cpp/classes/node2d.hpp>

using namespace godot;

class Dealer : public Node2D {
	GDCLASS(Dealer, Node2D)

private:
	Card **discard; //Array of Card pointers.
	int discardSize;
	int discardCap;
	Card **hand;
	int handSize;
	int handCap;
	Card **deck;
	int deckSize;
	int deckCap;

protected:
	static void _bind_methods();

public:
	Dealer();
	~Dealer() override = default;

	void _process(double delta) override;
	void _ready() override;

	void generateDeck();
	void clearCard(int *size = nullptr);

	Card **initializeCardArr(int max, int *size = nullptr);

	//Gameplay Functions//
	Card **shuffleCards(int max, Card **arr);
	Card **drawCards(int cap, int *size = nullptr, Card **arr = nullptr, int *arr_size = nullptr);
	void displayCardInfo(int max, Card **arr);
};
