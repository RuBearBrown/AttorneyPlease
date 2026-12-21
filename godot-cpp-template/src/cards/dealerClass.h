//Dealer is going to handle the Card generation, storing of Deck, Shuffling, and Card type checking.
#pragma once
#include "cardClass.h"
#include "godot_cpp/classes/wrapped.hpp"
#include <godot_cpp/classes/node2d.hpp>

using namespace godot;

enum HandType : int {
	HighCard,
	Pair,
	TwoPair,
	ThreeKind,
	Straight,
	Flush,
	FullHouse,
	FourKind,
	FiveKind,
	StraightFlush,
	HandCount, // For counting, like TypeCount.
};

HandType classifyHand(int *L, int *T, int n);

class Dealer : public Node2D {
	GDCLASS(Dealer, Node2D)

private:
	CardArr *hand;
	CardArr *play;
	CardArr *deck;
	CardArr *discard;
	CardArr *joker;
	CardArr *tarot;

	int lastHandType; //HandType of the last calculatePoints() call, for GDScript.

protected:
	static void _bind_methods();

public:
	Dealer();
	~Dealer() override;

	void _process(double delta) override;
	void _ready() override;

	void generateDeck();

	void clearCard(int *size = nullptr);

	Card **initializeCardArr(int cap, int *size = nullptr);

	//Gameplay Functions//
	void shuffleCard(CardArr *arr, int cap);
	void drawCards(int amt = 0, int *cap = nullptr, CardArr *arr = nullptr, int *arr_size = nullptr);
	void displayCardInfo(godot::String arrName, CardArr *arr, int cap, bool showNull = false);

	void pickCard(int index); //Moves hand[index] into play.
	int calculatePoints();

	//GDScript-facing wrappers (only int / void / Card* cross into Godot)//
	void shuffleDeck();
	void drawToHand(int amt = 0);

	int getHandSize();
	int getDeckSize();
	int getPlaySize();
	int getDiscardSize();

	Card *getHandCard(int index);
	Card *getPlayCard(int index);

	int getLastHandType();
};
