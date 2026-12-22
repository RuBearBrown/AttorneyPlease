//Dealer is going to handle the Card generation, storing of Deck, Shuffling, and Card type checking.
#pragma once
#include "cardClass.h"
#include "godot_cpp/classes/wrapped.hpp"
#include <godot_cpp/classes/node2d.hpp>
#include <godot_cpp/variant/dictionary.hpp>
#include <godot_cpp/variant/packed_int32_array.hpp>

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

HandType classifyHand(int *L, int *T, int n, int *letters);

class Dealer : public Node2D {
	GDCLASS(Dealer, Node2D)

private:
	friend class Shop;
	CardArr *hand;
	CardArr *play;
	CardArr *deck;
	CardArr *discard;
	Clearance *clearances;

	int maxPlay = 4;
	int maxDiscard = 3;
	int lastHandType; //HandType of the last calculatePoints() call, for GDScript.

	//Breakdown of the last calculatePoints() call, for the score display.
	int lastBasePoints; //Card points after Clearance point bonuses.
	double lastMult; //Total multiplier.
	int lastPlayPoints; //Final points that play added to roundPoints.
	Array lastActivations;

	struct ScoreFactors {
		HandType type;
		int base;
		double multiplier;
		int doublings;
	};
	ScoreFactors evaluateCards(Card *const *cards, int count, PackedInt32Array *scoring = nullptr, bool reveal = false, Array *events = nullptr) const;

	void finishRound();
	int baseGoal = 100; //goal at the start of a new game.
	double baseGoalMult = 1.4;
	double goalMult = baseGoalMult;

protected:
	static void _bind_methods();

public:
	int goal;
	int discardNumber;
	int playNumber;
	int points;
	int roundPoints;
	// High, Pair, 2Pair, Three, Str, Flush, Full, Four, Five, SFlush,
			static constexpr double handMult[HandCount] = {
				1.0, /*High*/
				1.1, /*Pair*/
				1.2, /*2Pair*/
				1.3, /*ThreeOfaKind*/
				1.4, /*Straight*/
				1.5, /*Flush*/
				1.6, /*FullHouse*/
				1.8, /*FourOfaKind*/
				2.0, /*FiveOfaKind*/
				2.5 /*StrightFlush*/
			};

	Dealer();
	~Dealer() override;

	void newGame(); //Resets goal and goalMult to their defaults.

	void _process(double delta) override;
	void _ready() override;

	void generateDeck();

	Card **initializeCardArr(int cap, int *size = nullptr);

	//Gameplay Functions//
	void shuffleCard(CardArr *arr, int cap);
	void drawCards(int amt = 0, int *cap = nullptr, CardArr *arr = nullptr, int *arr_size = nullptr);

	void displayCardInfo(godot::String arrName, CardArr *arr, int cap, bool showNull = false);

	void pickCard(int index); //Moves 1 hand[index] into play.
	void discardCard(int index); //Moves 1 hand[index] into discard.

	double getHandMultiplier(int type) const;
	Dictionary previewHand(const PackedInt32Array &indices) const;
	void calculatePoints();
	void skipRound();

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
	void returnAllToDeck();
	void clearPlayHandToDiscard();

	//Score / round getters for GDScript.
	int getRoundPoints();
	int getPoints();
	int getGoal();
	void setGoal(int newGoal);
	int getPlayNumber();
	int getMaxPlay();
	int getMaxDiscard();
	int getLastBasePoints();
	double getLastMult();
	int getLastPlayPoints();
	Array getLastActivations() const;

	//Clearance (joker) access for GDScript.
	int getClearanceCap();
	int getClearance(int slot); //Clearance id, or ClearanceCount if the slot is empty / invalid.
	bool switchClearance(int slotA, int slotB);
};
