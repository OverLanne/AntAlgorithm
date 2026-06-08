#ifndef GRIDGRAPH_H
#define GRIDGRAPH_H

#include "City.h"

class GridGraph {
private:
    City** cities;
    int cityCount;
    int width;
    int height;
    int step;
    double** distanceMatrix;
    double** closenessMatrix;

    void allocateMatrices();
    void buildConnections();
    void computeDistances();
    void buildNames();
    bool isValid(int x, int y) const;

public:
    GridGraph(int w, int h, int s);
    ~GridGraph();

    City** getCities() const;
    int getCityCount() const;
    int getWidth() const;
    int getHeight() const;
    int getStep() const;
    double getDistance(int from, int to) const;
    double getCloseness(int from, int to) const;
};

#endif
