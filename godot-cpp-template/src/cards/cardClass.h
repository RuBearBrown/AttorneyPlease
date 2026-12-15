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
	Texture2D *texture;
	double time_passed;
	double speed;
	int testValue;

protected:
	static void _bind_methods();

public:
	Card();
	~Card() override = default;

	void _process(double delta) override;
	void _ready() override;

	void testMethod();
	void setEvi(EvidenceType evi_type, int evi_let);
	void setEvi(EvidenceType evi_type); //For quick Initialization
	void setEvi(int evi_type, int evi_let);
	Evidence* getEvi();
};
