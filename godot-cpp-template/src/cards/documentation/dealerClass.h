//dealerClass.h  (DOCUMENTATION COPY: logic stripped, not compiled)
//Dealer owns the rules: deck creation, shuffling, drawing, playing/discarding, scoring, round goals and jokers.
//GDScript only calls the bound functions below and displays what the getters return.

class Dealer : public Node2D { //Registered with Godot (GDCLASS).
private:
	friend class Shop; //Shop edits points and clearances directly when buying/selling.

	CardArr *hand; //8 cards.
	CardArr *play; //Up to 5 cards picked for the current play.
	CardArr *deck; //60 cards at the start.
	CardArr *discard; //Used and discarded cards.
	Clearance *clearances; //The player's 5 joker slots.

	int maxPlay = 4; //Plays per round.
	int maxDiscard = 3; //Discards per round (counted in GDScript).
	int lastHandType; //Results of the last calculatePoints(), for the score display:
	int lastBasePoints;
	double lastMult;
	int lastPlayPoints;

	struct ScoreFactors { //What evaluateCards() returns.
		HandType type;
		int base; //Points after joker point bonuses.
		double multiplier; //Hand multiplier after joker mult bonuses.
		int doublings; //How many times to double (StatureOfLimitations on the first play).
	};
	ScoreFactors evaluateCards(Card *const *cards, int count, PackedInt32Array *scoring = nullptr, bool reveal = false) const;

	void finishRound(); //Ends the round, grows the goal, emits round_finished.

	int baseGoal = 80; //Goal at the start of a new game.
	double baseGoalMult = 1.35; //Goal growth per round.
	double goalMult = baseGoalMult;

protected:
	static void _bind_methods();

public:
	int goal; //Points needed this round.
	int discardNumber;
	int playNumber; //Plays left this round.
	int points; //Total points = shop money.
	int roundPoints; //Points scored this round.

	//Multiplier per HandType: High 1.0, Pair 1.1, 2Pair 1.2, Three 1.3, Straight 1.4,
	//Flush 1.5, FullHouse 1.6, Four 1.8, Five 2.0, StraightFlush 2.5.
	static constexpr double handMult[HandCount];

	Dealer();
	~Dealer() override;

	void newGame(); //Resets goal and goalMult.

	void _process(double delta) override;
	void _ready() override; //Creates the piles and jokers, generates the deck.

	void generateDeck();
	Card **initializeCardArr(int cap, int *size = nullptr);

	//Gameplay
	void shuffleCard(CardArr *arr, int cap);
	void drawCards(int amt = 0, int *cap = nullptr, CardArr *arr = nullptr, int *arr_size = nullptr);
	void displayCardInfo(godot::String arrName, CardArr *arr, int cap, bool showNull = false); //Debug print.
	void pickCard(int index); //hand[index] -> play.
	void discardCard(int index); //hand[index] -> discard.

	double getHandMultiplier(int type) const;
	Dictionary previewHand(const PackedInt32Array &indices) const;
	void calculatePoints();
	void skipRound();

	//GDScript wrappers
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

	//Score / round getters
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

	//Joker access
	int getClearanceCap();
	int getClearance(int slot);
	bool switchClearance(int slotA, int slotB);
};
