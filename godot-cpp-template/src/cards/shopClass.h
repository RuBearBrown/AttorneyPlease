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
	int *cost;
    int costMult;

	Clearances *content; //What generateContent() is offering right now.
	int contentSize;

protected:
	static void _bind_methods();

public:
	Shop();
	~Shop() override;

	void generateContent();
	bool pickJoker(int index, Dealer *dealer);
	void clearContent();

	//Display getters for GDScript.
	int getContentSize();
	int getContent(int index); //Clearance id, or ClearanceCount if index is invalid.
	int getCost(int id); //Price of Clearance id (cost[id] * costMult), or -1 if id is invalid.
};
