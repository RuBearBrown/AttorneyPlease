//Dealer is going to handle the Card generation, storing of Deck, Shuffling, and Card type checking.
#pragma once
#include "cardClass.h"
#include <godot_cpp/variant/dictionary.hpp>
#include <godot_cpp/variant/packed_int32_array.hpp>
#include "godot_cpp/classes/wrapped.hpp"
#include <godot_cpp/classes/node2d.hpp>

using namespace godot;



class Dealer : public Node2D {
	GDCLASS(Dealer, Node2D)

private:
	CardArr * hand;
	CardArr * play;
	CardArr * deck;
	CardArr * discard;
	CardArr * joker;
	CardArr * tarot;

protected:
	static void _bind_methods();

public:
	Dealer();
	~Dealer() override;

	void _process(double delta) override;
	void _ready() override;

	void generateDeck();
	int getHandSize() const;
	Card *getHandCard(int index) const;
	int getDeckSize() const;

	void clearCard(int *size = nullptr);

	Card **initializeCardArr(int cap, int *size = nullptr);

	//Gameplay Functions//
	void shuffleCard(CardArr *arr, int cap);
	void drawCards(int amt = 0, int *cap = nullptr, CardArr* arr = nullptr, int *arr_size = nullptr);
	void displayCardInfo(CardArr *arr, int cap, bool showNull = false);
	
	Dictionary pickCard(PackedInt32Array indices, bool isDiscard);
	int calculatePoints(Dictionary *details = nullptr);
};
