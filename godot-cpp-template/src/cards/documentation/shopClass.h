//shopClass.h  (DOCUMENTATION COPY: logic stripped, not compiled)
//Shop sells Clearances (jokers) between rounds, paid for with Dealer::points.

const int SHOP_SLOTS = 5; //Most jokers offered per visit.

class Shop : public Node2D { //Registered with Godot (GDCLASS).
private:
	Clearances *alreadyBought; //Indexed by joker id; ClearanceCount = not owned.
	Clearances *canBeBought; //Indexed by joker id; ClearanceCount = not for sale (owned).

	//Starting prices: PaperTrail 210, ForensicDoctrine 300, EyewitnessStandard 130, Undeniable 125,
	//CircumstancialWeb 525, StatureOfLimitations 80, LastMinuteObjection 280.
	const int baseCost[ClearanceCount];
	int cost[ClearanceCount]; //Current prices (grow each visit).
	int paid[ClearanceCount]; //What was paid per joker (for refunds).

	double baseCostMult = 1.35; //Price growth per visit.
	double costMult = baseCostMult;
	bool hasVisited = false; //First visit keeps base prices.

	Clearances *content; //Current offers.
	int contentSize;

protected:
	static void _bind_methods();

public:
	Shop();
	~Shop() override;

	void newGame(); //Resets prices, costMult and hasVisited.

	void beginVisit(); //Raises prices (except on the first visit).
	void generateContent(); //Rolls up to 5 random offers.
	bool pickJoker(int index, Dealer *dealer); //Buys offer `index` into the dealer's joker slots.
	int getRefund(int id) const; //85% of what was paid, -1 if not owned.
	bool sellJoker(int slot, Dealer *dealer); //Sells the joker in that slot for the refund.
	void clearContent(); //Empties the offers.

	//Display getters for GDScript
	int getContentSize();
	int getContent(int index); //Joker id of an offer, ClearanceCount if invalid.
	int getCost(int id); //Current price, -1 if invalid.
};
