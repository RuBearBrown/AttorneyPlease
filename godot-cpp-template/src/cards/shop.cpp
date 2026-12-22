#include "dealerClass.h"
#include "shopClass.h"
#include <godot_cpp/variant/utility_functions.hpp> //randi_range, print.

void Shop::_bind_methods() {
	ClassDB::bind_method(D_METHOD("generateContent"), &Shop::generateContent);
	ClassDB::bind_method(D_METHOD("pickJoker", "index", "dealer"), &Shop::pickJoker);
	ClassDB::bind_method(D_METHOD("clearContent"), &Shop::clearContent);
	ClassDB::bind_method(D_METHOD("getContentSize"), &Shop::getContentSize);
	ClassDB::bind_method(D_METHOD("getContent", "index"), &Shop::getContent);
	ClassDB::bind_method(D_METHOD("getCost", "id"), &Shop::getCost);
}

Shop::Shop() {
	cost = { memnew_arr(int, Clearances::ClearanceCount) };
	costMult = 1.3;
	cost[0] = 100;
	cost[1] = 100;
	cost[2] = 100;
	cost[3] = 100;
	cost[4] = 100;
	cost[5] = 100;
	cost[6] = 100; //cost has ClearanceCount (7) slots: 0 to 6.

	canBeBought = memnew_arr(Clearances, Clearances::ClearanceCount);
	alreadyBought = memnew_arr(Clearances, Clearances::ClearanceCount);

	for (int i = 0; i < Clearances::ClearanceCount; i++) { //Initialize the Shop
		alreadyBought[i] = Clearances::ClearanceCount;
		canBeBought[i] = static_cast<Clearances>(i);
	}

	content = memnew_arr(Clearances, SHOP_SLOTS);
	contentSize = 0;
	clearContent();
}

Shop::~Shop() {
	memdelete_arr(canBeBought);
	memdelete_arr(alreadyBought);
	memdelete_arr(content);
	memdelete_arr(cost);
}

//Offers up to SHOP_SLOTS different Clearances, picked at random from the ones still for sale.
void Shop::generateContent() {
	clearContent();

	//Collect every Clearance that is still for sale.
	Clearances pool[Clearances::ClearanceCount];
	int poolSize = 0;
	for (int i = 0; i < Clearances::ClearanceCount; i++) {
		if (canBeBought[i] != Clearances::ClearanceCount) {
			pool[poolSize] = canBeBought[i];
			poolSize++;
		}
	}

	int amt = (poolSize < SHOP_SLOTS) ? poolSize : SHOP_SLOTS; //Fewer than 5 left: offer them all.

	//Partial Fisher-Yates: swap a random not-yet-picked entry into slot i, so nothing repeats.
	for (int i = 0; i < amt; i++) {
		int r = (int)UtilityFunctions::randi_range(i, poolSize - 1);
		Clearances temp = pool[i];
		pool[i] = pool[r];
		pool[r] = temp;

		content[i] = pool[i];
	}
	contentSize = amt;
}

bool Shop::pickJoker(int index, Dealer *dealer) {
	if (!dealer || !dealer->clearances || index < 0 || index >= contentSize)
		return false;

	const Clearances picked = content[index];
	Clearance *slots = dealer->clearances;
	if (picked < 0 || picked >= ClearanceCount || canBeBought[picked] != picked ||
			alreadyBought[picked] != ClearanceCount || slots->ifHas(picked) || slots->size >= slots->cap)
		return false;

	const int price = getCost(picked);
	if (price < 0 || dealer->getPoints() < price)
		return false;

	// A previous swap may have moved an owned Clearance into push_back's destination.
	const int next = slots->size;
	int empty = next;
	if (slots->clearance[next] != ClearanceCount) {
		empty = 0;
		while (empty < slots->cap && slots->clearance[empty] != ClearanceCount)
			empty++;
		if (empty == slots->cap || !slots->switchTo(empty, next))
			return false;
	}
	const bool added = slots->push_back(picked);
	if (empty != next)
		slots->switchTo(empty, next);
	if (!added)
		return false;

	dealer->points -= price;
	alreadyBought[picked] = picked;
	canBeBought[picked] = Clearances::ClearanceCount;
    
	for (int i = 0; i < ClearanceCount; i++) {
		cost[i] *= costMult;
	} //Increases base cost value;

	clearContent();
	UtilityFunctions::print("[Shop::pickJoker()] Picked Clearance ", (int)picked);
	return true;
}

void Shop::clearContent() {
	for (int i = 0; i < SHOP_SLOTS; i++) {
		content[i] = Clearances::ClearanceCount;
	}
	contentSize = 0;
}

int Shop::getContentSize() {
	return contentSize;
}

int Shop::getContent(int index) {
	if (index < 0 || index >= contentSize) {
		return Clearances::ClearanceCount;
	}
	return content[index];
}

//Price of a Clearance id (from getContent()), after costMult. -1 if the id is invalid.
int Shop::getCost(int id) {
	if (id < 0 || id >= Clearances::ClearanceCount) {
		print_error("[Shop::getCost()] Error: invalid Clearance id.");
		return -1;
	}
	return cost[id] * costMult;
}
