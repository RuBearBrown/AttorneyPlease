#pragma once
#include "cardClass.h"
#include "cardsData.h"
#include <godot_cpp/classes/node2d.hpp>

using namespace godot;

const int SHOP_SLOTS = 5; //Most Clearances shown per shop visit.

class Shop : public Node2D {
	GDCLASS(Shop, Node2D)

private:
	Clearances *alreadyBought; //Indexed by Clearance id; ClearanceCount = not bought.
	Clearances *canBeBought; //Indexed by Clearance id; ClearanceCount = no longer for sale.
	//Prices at the start of a new game. cost[] is reset from these by newGame().
	const int baseCost[Clearances::ClearanceCount] = {
		210, /*PaperTrail*/
		300, /*ForensicDoctrine*/
		130, /*EyewitnessStandard*/
		125, /*Undeniable*/
		525, /*CircumstancialWeb*/
		80, /*StructureOfLimitations*/
		280 /*LastMinuteObjection*/
	};
	int cost[Clearances::ClearanceCount]; //Current prices; grow each visit in beginVisit().

	int paid[Clearances::ClearanceCount] = {};
	double baseCostMult = 1.35;
	double costMult = baseCostMult;
	bool hasVisited = false;

	Clearances *content; //What generateContent() is offering right now.
	int contentSize;

protected:
	static void _bind_methods();

public:
	Shop();
	~Shop() override;

	void newGame(); //Resets cost, costMult (and the first-visit flag) to their defaults.

	void beginVisit();
	void generateContent();
	bool pickJoker(int index, Dealer *dealer);
	int getRefund(int id) const;
	bool sellJoker(int slot, Dealer *dealer);
	void clearContent();

	//Display getters for GDScript.
	int getContentSize();
	int getContent(int index); //Clearance id, or ClearanceCount if index is invalid.
	int getCost(int id); //Current whole-coin price, or -1 if id is invalid.
};
