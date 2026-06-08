#ifndef ANTUNIT_H
#define ANTUNIT_H

#include "City.h"

class AntUnit {
public:
    City* curItem;
    City** finalPath;
    double distancePath;
    int antCC;

    AntUnit(City* start, int maxCities);
    ~AntUnit();

    void reset(City* start);
};

#endif
