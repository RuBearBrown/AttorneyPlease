//cardClass.h  (DOCUMENTATION COPY: logic stripped, not compiled)
//Card = one Godot node per card. CardArr = the growable list used for every pile (deck, hand, play, discard).

class Card : public Sprite2D { //Registered with Godot (GDCLASS), so GDScript can read it.
private:
	Evidence *evi; //This card's type + letter (owned, freed in ~Card).

protected:
	static void _bind_methods(); //Exposes getCardType, getCardLetter, typeToString, letterToString.

public:
	Card(); //evi = nullptr.
	~Card() override; //memdelete(evi).

	void _process(double delta) override; //Empty.
	void _ready() override; //Empty.

	void setEvi(EvidenceType evi_type, int evi_let); //Replaces evi with a new Evidence.
	void setEvi(EvidenceType evi_type); //Same, letter left as NameCount (uninitialized).
	void setEvi(int evi_type, int evi_let); //int version for loops: maps 0..4 to the EvidenceType.
	Evidence *getEvi();

	godot::String typeToString(); //"Testimonial" ... "Circumstancial", for labels.
	godot::String letterToString(); //"A" ... "F", for labels.

	int getCardType(); //Type as int (for GDScript).
	int getCardLetter(); //Letter as int (for GDScript).
};

struct CardArr { //List ADT backed by a Card* array.
	Card **array;
	int size; //Cards in use: array[0 .. size-1].
	int cap; //Allocated slots.

	CardArr(int amt); //memnew_arr `amt` null slots.
	~CardArr(); //Frees only the pointer array; the Card nodes belong to the scene tree.

	void adjustCap(); //Doubles cap when full.

	Card *pop_front(); //Removes + returns the first card.
	void push_front(Card *card); //Inserts at the front.
	Card *pop_back(); //Removes + returns the last card.
	void push_back(Card *card); //Appends.
	Card *takeAt(int index); //Removes + returns the card at index (0-based).

	bool isEmpty(); //True if every slot is null.
};
