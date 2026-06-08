#include "PheromoneMatrix.h"
#include <cmath>
#include <iostream>
#include <cfloat>

PheromoneMatrix::PheromoneMatrix(int n, double initPositive, double initNegative)
    : size(n)
{
    positive = new double* [size];
    negative = new double* [size];
    for (int i = 0; i < size; i++) {
        positive[i] = new double[size];
        negative[i] = new double[size];
        for (int j = 0; j < size; j++) {
            if (i == j) {
                positive[i][j] = 0.0;
                negative[i][j] = 0.0;
            } else {
                positive[i][j] = initPositive;
                negative[i][j] = initNegative;
            }
        }
    }
}

PheromoneMatrix::~PheromoneMatrix() {
    for (int i = 0; i < size; i++) {
        delete[] positive[i];
        delete[] negative[i];
    }
    delete[] positive;
    delete[] negative;
}

int PheromoneMatrix::getSize() const { return size; }

double PheromoneMatrix::getPositive(int i, int j) const { return positive[i][j]; }
double PheromoneMatrix::getNegative(int i, int j) const { return negative[i][j]; }

double PheromoneMatrix::getEffective(int i, int j) const {
    double val = positive[i][j] - negative[i][j];
    return (val > 0.0) ? val : 0.0;
}

void PheromoneMatrix::setPositive(int i, int j, double val) { positive[i][j] = val; }
void PheromoneMatrix::setNegative(int i, int j, double val) { negative[i][j] = val; }
void PheromoneMatrix::addPositive(int i, int j, double val) { positive[i][j] += val; }
void PheromoneMatrix::addNegative(int i, int j, double val) { negative[i][j] += val; }
void PheromoneMatrix::setSymmetricPositive(int i, int j, double val) { positive[i][j] = positive[j][i] = val; }
void PheromoneMatrix::setSymmetricNegative(int i, int j, double val) { negative[i][j] = negative[j][i] = val; }
void PheromoneMatrix::addSymetricPositive(int i, int j, double val) { positive[i][j] += val; positive[j][i] = positive[i][j]; }
void PheromoneMatrix::addSymetricNegative(int i, int j, double val) { negative[i][j] += val; negative[j][i] = negative[i][j]; }

void PheromoneMatrix::evaporatePositive(double rho) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            if (i != j) {
                positive[i][j] *= (1.0 - rho);
            }
        }
    }
}

void PheromoneMatrix::evaporateNegative(double rho) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            if (i != j) {
                negative[i][j] *= (1.0 - rho);
            }
        }
    }
}

void PheromoneMatrix::reduceAllNegative(double vnp, int cityCount) {
    for (int i = 0; i < cityCount; i++) {
        for (int j = 0; j < cityCount; j++) {
            if (i != j && negative[i][j] < 0.0) {
                negative[i][j] -= vnp;
                negative[j][i] = negative[i][j];
            }
        }
    }
}

void PheromoneMatrix::initCounteraction(const int* counteraction, int count, int cityCount, double vnp) {
    for (int c = 0; c < count; c++) {
        int cityIdx = counteraction[c] - 1;
        if (cityIdx < 0 || cityIdx >= cityCount) continue;
        for (int j = 0; j < cityCount; j++) {
            if (j != cityIdx) {
                setSymmetricNegative(cityIdx, j, vnp);
            }
        }
    }
}

void PheromoneMatrix::printPositive(int count) const {
    std::cout << "\n\t\tPositive Pheromone Values:" << std::endl;
    for (int i = 0; i < count; i++) {
        std::cout << std::endl;
        for (int j = 0; j < count; j++) {
            std::cout << "  " << positive[i][j];
        }
    }
    std::cout << "\n\n";
}

void PheromoneMatrix::printNegative(int count) const {
    std::cout << "\n\t\tNegative Pheromone Values:" << std::endl;
    for (int i = 0; i < count; i++) {
        std::cout << std::endl;
        for (int j = 0; j < count; j++) {
            std::cout << "  " << negative[i][j];
        }
    }
    std::cout << "\n";
}
