bool Debug_debug = false;
bool Debug_drawCard = false;
bool Debug_startEnd = false;

void setAllTo(bool stat) {
    Debug_debug = Debug_drawCard = Debug_startEnd = stat;
}

void setThisTo(bool debugStat, bool stat) {
    debugStat = stat;
}