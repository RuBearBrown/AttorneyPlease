#include "shopClass.h"
#include <godot_cpp/variant/utility_functions.hpp> //randi_range, print.

void Shop::_bind_methods() {
    ClassDB::bind_method(D_METHOD("generateContent"), &Shop::generateContent);
    ClassDB::bind_method(D_METHOD("pickJoker", "index"), &Shop::pickJoker);
    ClassDB::bind_method(D_METHOD("clearContent"), &Shop::clearContent);
    ClassDB::bind_method(D_METHOD("getContentSize"), &Shop::getContentSize);
    ClassDB::bind_method(D_METHOD("getContent", "index"), &Shop::getContent);
}

Shop::Shop() {
    canBeBought = memnew_arr(Clearances, Clearances::ClearanceCount);
    alreadyBought = memnew_arr(Clearances, Clearances::ClearanceCount);

    for(int i = 0; i < Clearances::ClearanceCount; i++) { //Initialize the Shop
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

//Placeholder: GDScript will pass the index of the offer the player picked.
void Shop::pickJoker(int index) {
    if (index < 0 || index >= contentSize) {
        print_error("[Shop::pickJoker()] Error: invalid index.");
        return;
    }

    Clearances picked = content[index];

    //TODO: add `picked` to Dealer::clearances, then mark it as bought:
    //  alreadyBought[picked] = picked;
    //  canBeBought[picked] = Clearances::ClearanceCount;
    UtilityFunctions::print("[Shop::pickJoker()] Picked Clearance ", (int)picked);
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
