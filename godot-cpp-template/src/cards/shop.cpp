#include "dealerClass.h"
#include "shopClass.h"
#include <cmath>
#include <godot_cpp/variant/utility_functions.hpp> //randi_range, print.

void Shop::_bind_methods() {
	ClassDB::bind_method(D_METHOD("newGame"), &Shop::newGame);
	ClassDB::bind_method(D_METHOD("beginVisit"), &Shop::beginVisit);
	ClassDB::bind_method(D_METHOD("getRefund", "id"), &Shop::getRefund);
	ClassDB::bind_method(D_METHOD("sellJoker", "slot", "dealer"), &Shop::sellJoker);
	ClassDB::bind_method(D_METHOD("generateContent"), &Shop::generateContent);
	ClassDB::bind_method(D_METHOD("pickJoker", "index", "dealer"), &Shop::pickJoker);
	ClassDB::bind_method(D_METHOD("clearContent"), &Shop::clearContent);
	ClassDB::bind_method(D_METHOD("getContentSize"), &Shop::getContentSize);
	ClassDB::bind_method(D_METHOD("getContent", "index"), &Shop::getContent);
	ClassDB::bind_method(D_METHOD("getCost", "id"), &Shop::getCost);
}

Shop::Shop() {
	newGame(); //Fills cost[] from baseCost[].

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
	//cost is a plain array member (not memnew_arr), so it is not freed here.
}

//Start of a new game: prices and how fast they grow go back to their defaults.
//hasVisited is reset too, so the new game's first shop visit uses the base prices.
void Shop::newGame() {
	for (int i = 0; i < Clearances::ClearanceCount; i++) {
		cost[i] = baseCost[i];
	}
	costMult = baseCostMult;
	hasVisited = false;
}

// Only the gameplay-to-shop transition starts a visit. Refreshing offers is free.
void Shop::beginVisit() {
	if (!hasVisited) {
		hasVisited = true;
		return;
	}
	for (int i = 0; i < ClearanceCount; i++) {
		cost[i] = static_cast<int>(std::lround(cost[i] * costMult));
	}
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
	paid[picked] = price;
	alreadyBought[picked] = picked;
	canBeBought[picked] = Clearances::ClearanceCount;

	clearContent();
	UtilityFunctions::print("[Shop::pickJoker()] Picked Clearance ", (int)picked);
	return true;
}

int Shop::getRefund(int id) const {
	if (id < 0 || id >= ClearanceCount || alreadyBought[id] != id)
		return -1;
	return static_cast<int>(static_cast<int64_t>(paid[id]) * 85 / 100);
}

bool Shop::sellJoker(int slot, Dealer *dealer) {
	if (!dealer || !dealer->clearances || dealer->clearances->size <= 0)
		return false;
	const int id = dealer->getClearance(slot);
	const int refund = getRefund(id);
	if (refund < 0)
		return false;

	// Leave every other slot in place because effect order changes scoring.
	dealer->clearances->clearance[slot] = ClearanceCount;
	dealer->clearances->size--;
	dealer->points += refund;
	paid[id] = 0;
	alreadyBought[id] = ClearanceCount;
	canBeBought[id] = static_cast<Clearances>(id);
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

// Display and purchase both use the price fixed at the start of this visit.
int Shop::getCost(int id) {
	if (id < 0 || id >= Clearances::ClearanceCount) {
		print_error("[Shop::getCost()] Error: invalid Clearance id.");
		return -1;
	}
	return cost[id];
}
