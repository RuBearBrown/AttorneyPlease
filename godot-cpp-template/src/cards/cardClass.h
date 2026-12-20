//cardClass.h
#pragma once

#include "cardsData.h"
#include "godot_cpp/classes/wrapped.hpp"
#include <godot_cpp/classes/sprite2d.hpp>
#include <godot_cpp/classes/resource_loader.hpp>

using namespace godot;

class Card : public Sprite2D {
	GDCLASS(Card, Sprite2D)

private:
	Evidence *evi;
	double time_passed;
	double speed;

protected:
	static void _bind_methods();

public:
	Card();
	~Card() override;

	void _process(double delta) override;
	void _ready() override;

	void setEvi(EvidenceType evi_type, int evi_let);
	void setEvi(EvidenceType evi_type); //For quick Initialization
	void setEvi(int evi_type, int evi_let);
	Evidence* getEvi();
	int getEvidenceType() const;
	int getCardId();
	int getCardValue();
};

struct CardArr { //List ADT
	Card **array;
	int size;
	int cap;

	CardArr(int amt);
	~CardArr();

	void adjustCap();

	Card * pop_front();
	void push_front(Card* card);
	Card * pop_back();
	void push_back(Card* card);
	Card * takeAt(int index); //0th start.

	bool isEmpty(); //generateDeck() helper.
};

struct ListNode
{
	ListNode *prev;
	ListNode *next;
	Card *card;

	ListNode() {
		next = prev = nullptr;
		card = nullptr;
	}
};

struct LinkedList { //For hash, doubly linked list ADT;
	ListNode * head;
	ListNode * tail;
	int size;

	LinkedList();
	~LinkedList();

	void push_back(ListNode *node);
	void pop_back();
	
	void push_front(ListNode *node);
	void pop_front();
};
