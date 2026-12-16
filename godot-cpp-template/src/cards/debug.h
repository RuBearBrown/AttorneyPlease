bool debug = false;
bool drawCardDebug = false;

void setAllTo(bool stat) {
    debug = drawCardDebug = stat;
}

void setThisTo(bool *debugStat, bool stat) {
    *debugStat = stat;
}