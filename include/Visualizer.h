#ifndef VISUALIZER_H
#define VISUALIZER_H

#include "City.h"
#include "AntUnit.h"
#include "FileLogger.h"

class Visualizer {
public:
    static void drawGrid(City** cities, int width, int height, int start, int finish, int step);
    static void drawPath(City** cities, int width, int height, AntUnit* ant, int start, int finish, int step, FileLogger& logger);
    static void printResult(AntUnit* ant, FileLogger& logger);
};

#endif
