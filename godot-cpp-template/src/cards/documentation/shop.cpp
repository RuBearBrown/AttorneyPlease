//shop.cpp  (DOCUMENTATION COPY: logic stripped, not compiled)
#include "dealerClass.h"
#include "shopClass.h"

void Shop::_bind_methods() {
	//ClassDB::bind_method for newGame, beginVisit, getRefund, sellJoker(slot, dealer), generateContent,
	//pickJoker(index, dealer), clearContent, getContentSize, getContent, getCost.
}

Shop::Shop() {
	//newGame() for prices; memnew_arr canBeBought (every joker for sale) and alreadyBought (none owned);
	//memnew_arr content (SHOP_SLOTS) and clearContent().
}

Shop::~Shop() {
	//memdelete_arr canBeBought, alreadyBought, content. (cost is a plain member array, not freed.)
}

void Shop::newGame() {
	//cost[] = baseCost[], costMult = baseCostMult, hasVisited = false.
}

void Shop::beginVisit() {
	//First visit: just marks hasVisited. Later visits: cost[i] = lround(cost[i] * costMult).
	//Called once per gameplay -> shop transition, so re-rolling offers doesn't raise prices.
}

void Shop::generateContent() {
	//clearContent(), collect every joker still in canBeBought,
	//then partial Fisher-Yates with UtilityFunctions::randi_range to pick up to SHOP_SLOTS with no repeats.
}

bool Shop::pickJoker(int index, Dealer *dealer) {
	//Checks: valid dealer/index, joker still for sale and not owned, a free slot, and dealer->getPoints() >= price.
	//Puts it in a free slot with clearances->push_back() (using switchTo() if slots were reordered),
	//then dealer->points -= price, records paid[], marks it owned / not for sale, clearContent().
	//Returns false (nothing changes) if any check fails.
}

int Shop::getRefund(int id) const {
	//85% of paid[id], or -1 if the joker isn't owned.
}

bool Shop::sellJoker(int slot, Dealer *dealer) {
	//dealer->getClearance(slot) -> getRefund(id). If valid: empty that slot only (other slots keep their order,
	//since order affects scoring), size--, dealer->points += refund, put the joker back on sale.
}

void Shop::clearContent() {
	//All offers = ClearanceCount, contentSize = 0.
}

int Shop::getContentSize(); //contentSize
int Shop::getContent(int index); //content[index], ClearanceCount if invalid.
int Shop::getCost(int id); //cost[id], -1 (print_error) if invalid.
