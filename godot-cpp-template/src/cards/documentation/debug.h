//debug.h  (DOCUMENTATION COPY: logic stripped, not compiled)
//Global flags that turn the if(Debug_...) print_line blocks in dealer.cpp on or off.

bool Debug_debug = false; //General debug prints.
bool Debug_drawCard = false; //drawCards() prints.
bool Debug_startEnd = false; //"[function] Start / End" prints.

void setAllTo(bool stat); //Sets all three flags to stat.
void setThisTo(bool debugStat, bool stat); //Meant to set one flag; takes it by value, so it currently changes nothing.
