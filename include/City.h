#ifndef CITY_H
#define CITY_H

struct City {
    City** items;
    int itemsCount;
    int readability;
    int itemsIndex;
    double desireToGo;
    const char* name;
};

#endif
