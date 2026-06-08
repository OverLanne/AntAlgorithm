#include "AntUnit.h"

AntUnit::AntUnit(City* start, int maxCities)
    : curItem(start)
    , distancePath(0.0)
    , antCC(1)
{
    finalPath = new City * [maxCities];
    finalPath[0] = start;
}

AntUnit::~AntUnit() {
    delete[] finalPath;
}

void AntUnit::reset(City* start) {
    curItem = start;
    distancePath = 0.0;
    antCC = 1;
    finalPath[0] = start;
}
