#ifndef ANTCOLONY_H
#define ANTCOLONY_H

#include "AntUnit.h"
#include "PheromoneMatrix.h"
#include "GridGraph.h"
#include "FileLogger.h"

class AntColony {
public:
    static AntUnit* optimize(int start, int finish, const GridGraph& graph,
                             PheromoneMatrix& pheromones,
                             const int* counteraction, int counteractionCount,
                             FileLogger& logger);

private:
    static bool definitionOfReEntry(int to, const AntUnit* ant, int from);
    static bool computeProbabilities(const AntUnit* ant,
                                     const PheromoneMatrix& pheromones,
                                     const GridGraph& graph,
                                     int cityCount);
    static int selectNextCity(const AntUnit* ant, int cityCount);
};

#endif
