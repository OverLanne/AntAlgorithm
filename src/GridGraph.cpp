#include "GridGraph.h"
#include "Config.h"
#include <string>
#include <cstdlib>
#include <cstdio>
#include <cmath>

GridGraph::GridGraph(int w, int h, int s)
    : cities(nullptr)
    , cityCount(w * h)
    , width(w)
    , height(h)
    , step(s)
    , distanceMatrix(nullptr)
    , closenessMatrix(nullptr)
{
    allocateMatrices();
    buildNames();
    buildConnections();
    computeDistances();
}

GridGraph::~GridGraph() {
    for (int i = 0; i < MATR_SIZE; i++) {
        if (cities[i]) {
            delete[] cities[i]->items;
            delete[] const_cast<char*>(cities[i]->name);
            delete cities[i];
        }
    }
    delete[] cities;

    for (int i = 0; i < MATR_SIZE; i++) {
        delete[] distanceMatrix[i];
        delete[] closenessMatrix[i];
    }
    delete[] distanceMatrix;
    delete[] closenessMatrix;
}

void GridGraph::allocateMatrices() {
    cities = new City * [MATR_SIZE];
    for (int i = 0; i < MATR_SIZE; i++) {
        cities[i] = nullptr;
    }

    distanceMatrix = new double* [MATR_SIZE];
    closenessMatrix = new double* [MATR_SIZE];
    for (int i = 0; i < MATR_SIZE; i++) {
        distanceMatrix[i] = new double[MATR_SIZE];
        closenessMatrix[i] = new double[MATR_SIZE];
    }
}

bool GridGraph::isValid(int x, int y) const {
    return x >= 0 && x < width && y >= 0 && y < height;
}

void GridGraph::buildConnections() {
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            int idx = y * width + x;
            int neighborCount = 0;

            if (isValid(x - 1, y)) neighborCount++;
            if (isValid(x + 1, y)) neighborCount++;
            if (isValid(x, y - 1)) neighborCount++;
            if (isValid(x, y + 1)) neighborCount++;

            City** items = new City * [neighborCount];
            int n = 0;
            if (isValid(x - 1, y)) items[n++] = cities[y * width + (x - 1)];
            if (isValid(x + 1, y)) items[n++] = cities[y * width + (x + 1)];
            if (isValid(x, y - 1)) items[n++] = cities[(y - 1) * width + x];
            if (isValid(x, y + 1)) items[n++] = cities[(y + 1) * width + x];

            cities[idx]->items = items;
            cities[idx]->itemsCount = neighborCount;
        }
    }
}

void GridGraph::computeDistances() {
    for (int i = 0; i < MATR_SIZE; i++) {
        for (int j = 0; j < MATR_SIZE; j++) {
            if (i < cityCount && j < cityCount) {
                if (i == j) {
                    distanceMatrix[i][j] = 0.0;
                    closenessMatrix[i][j] = 0.0;
                } else {
                    int xi = i % width;
                    int yi = i / width;
                    int xj = j % width;
                    int yj = j / width;
                    double dist = (std::abs(xi - xj) + std::abs(yi - yj)) * step;
                    distanceMatrix[i][j] = dist;
                    closenessMatrix[i][j] = (dist > 0.0) ? (Q / dist) : 0.0;
                }
            } else {
                distanceMatrix[i][j] = 0.0;
                closenessMatrix[i][j] = 0.0;
            }
        }
    }
}

void GridGraph::buildNames() {
    for (int i = 0; i < MATR_SIZE; i++) {
        City* city = new City;
        city->items = nullptr;
        city->itemsCount = 0;
        city->readability = 0;
        city->itemsIndex = i;
        city->desireToGo = 0.0;

        char* nameBuf = new char[8];
        if (i < cityCount) {
            std::snprintf(nameBuf, 8, "|%d|", i + 1);
        } else {
            std::snprintf(nameBuf, 8, "|XX|");
        }
        city->name = nameBuf;

        cities[i] = city;
    }
}

City** GridGraph::getCities() const { return cities; }
int GridGraph::getCityCount() const { return cityCount; }
int GridGraph::getWidth() const { return width; }
int GridGraph::getHeight() const { return height; }
int GridGraph::getStep() const { return step; }
double GridGraph::getDistance(int from, int to) const { return distanceMatrix[from][to]; }
double GridGraph::getCloseness(int from, int to) const { return closenessMatrix[from][to]; }
