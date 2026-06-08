#include "AntColony.h"
#include "Config.h"
#include <iostream>
#include <cmath>
#include <cfloat>
#include <cstdlib>

bool AntColony::definitionOfReEntry(int to, const AntUnit* ant, int from) {
    if (from == to) return true;
    for (int i = 0; i < ant->antCC; i++) {
        if (ant->finalPath[i]->itemsIndex == to) {
            return true;
        }
    }
    return false;
}

bool AntColony::computeProbabilities(const AntUnit* ant,
                                     const PheromoneMatrix& pheromones,
                                     const GridGraph& graph,
                                     int cityCount) {
    int from = ant->curItem->itemsIndex;
    City** outGoCity = ant->curItem->items;
    int itemsCount = ant->curItem->itemsCount;

    // Reset desireToGo for all cities that are neighbors of this one
    for (int i = 0; i < itemsCount; i++) {
        outGoCity[i]->desireToGo = 0.0;
    }

    double sum = 0.0;

    // First pass: compute contribution for each reachable neighbor
    for (int i = 0; i < itemsCount; i++) {
        int toIdx = outGoCity[i]->itemsIndex;
        if (definitionOfReEntry(toIdx, ant, from)) continue;

        double effective = pheromones.getEffective(from, toIdx);
        double closeness = graph.getCloseness(from, toIdx);

        double contrib = std::pow(effective, ALPHA) * std::pow(closeness, BETTA);
        if (std::isnan(contrib) || std::isinf(contrib)) contrib = 0.0;

        sum += contrib;
    }

    // If no reachable neighbors (dead end)
    if (sum < 1e-12) return true;

    // Second pass: compute probabilities
    for (int i = 0; i < itemsCount; i++) {
        int toIdx = outGoCity[i]->itemsIndex;
        if (definitionOfReEntry(toIdx, ant, from)) continue;

        double effective = pheromones.getEffective(from, toIdx);
        double closeness = graph.getCloseness(from, toIdx);

        double prob = std::pow(effective, ALPHA) * std::pow(closeness, BETTA) / sum;
        outGoCity[i]->desireToGo = prob;
    }

    return false; // success
}

int AntColony::selectNextCity(const AntUnit* ant, int cityCount) {
    int from = ant->curItem->itemsIndex;
    City** outGoCity = ant->curItem->items;
    int itemsCount = ant->curItem->itemsCount;

    // Collect all valid candidates with their cumulative probabilities
    struct Candidate {
        int index;
        double prob;
    };
    Candidate candidates[MATR_SIZE];
    int candidateCount = 0;
    double cumulative = 0.0;

    for (int i = 0; i < itemsCount; i++) {
        int toIdx = outGoCity[i]->itemsIndex;
        if (definitionOfReEntry(toIdx, ant, from)) continue;
        if (outGoCity[i]->desireToGo > 1e-12) {
            cumulative += outGoCity[i]->desireToGo;
            candidates[candidateCount].index = toIdx;
            candidates[candidateCount].prob = cumulative;
            candidateCount++;
        }
    }

    if (candidateCount == 0) return -1; // dead end

    double r = (double)std::rand() / (double)RAND_MAX * cumulative;
    for (int i = 0; i < candidateCount; i++) {
        if (r <= candidates[i].prob) {
            return candidates[i].index;
        }
    }

    return candidates[candidateCount - 1].index;
}

AntUnit* AntColony::optimize(int start, int finish, const GridGraph& graph,
                             PheromoneMatrix& pheromones,
                             const int* counteraction, int counteractionCount,
                             FileLogger& logger) {
    int cityCount = graph.getCityCount();

    // Create M independent ants
    AntUnit** Ants = new AntUnit * [M];
    for (int i = 0; i < M; i++) {
        Ants[i] = new AntUnit(graph.getCities()[start], cityCount);
    }

    // Initialize winner
    AntUnit* winnerAnt = new AntUnit(graph.getCities()[start], cityCount);
    winnerAnt->distancePath = DBL_MAX;

    // Initialize negative pheromone for counteraction cities
    pheromones.initCounteraction(counteraction, counteractionCount, cityCount, VNP);

    // Print initial pheromone values
    pheromones.printPositive(cityCount);
    pheromones.printNegative(cityCount);

    // Main ACO loop
    for (int t = 0; t < T_MAX; t++) {
        for (int k = 0; k < M; k++) {
            AntUnit* ant = Ants[k];
            ant->reset(graph.getCities()[start]);

            bool deadEnd = false;

            // Reset readability
            for (int i = 0; i < cityCount; i++) {
                graph.getCities()[i]->readability = 0;
            }
            graph.getCities()[start]->readability = 1;

            // Path finding loop
            while (ant->curItem->itemsIndex != finish) {
                // Compute transition probabilities
                if (computeProbabilities(ant, pheromones, graph, cityCount)) {
                    deadEnd = true;
                    break;
                }

                // Select next city
                int nextCity = selectNextCity(ant, cityCount);
                if (nextCity < 0) {
                    deadEnd = true;
                    break;
                }

                // Move to next city
                ant->distancePath += graph.getDistance(ant->curItem->itemsIndex, nextCity);
                graph.getCities()[nextCity]->readability = 1;

                if (ant->antCC >= cityCount) {
                    deadEnd = true;
                    break;
                }

                ant->finalPath[ant->antCC] = ant->curItem = graph.getCities()[nextCity];
                ant->antCC++;
            }

            if (deadEnd) continue;

            // Print intermediate path
            logger.logLine(" |--------------------------------------------| ");
            logger.log("Iteration < t > ");
            logger.log(t);
            logger.log(" \tAnt < k > ");
            logger.logLine(k);
            logger.log("\t|current path|\n\t");

            for (int tot = 0; tot < ant->antCC; tot++) {
                logger.log(ant->finalPath[tot]->name);
                if (tot != ant->antCC - 1) {
                    logger.log("  ->  ");
                }
            }
            logger.logLine("");
            logger.log("|current path length| ");
            logger.logLine(ant->distancePath);
            logger.logLine(" |--------------------------------------------| ");

            // Deposit positive pheromone along the path (no wrap-around)
            double deposit = Q / ant->distancePath;
            for (int i = 0; i < ant->antCC - 1; i++) {
                int f = ant->finalPath[i]->itemsIndex;
                int tCity = ant->finalPath[i + 1]->itemsIndex;
                pheromones.addSymetricPositive(f, tCity, deposit);
            }

            // Add negative pheromone along path
            for (int i = 0; i < ant->antCC - 1; i++) {
                int f = ant->finalPath[i]->itemsIndex;
                int tCity = ant->finalPath[i + 1]->itemsIndex;
                pheromones.addSymetricNegative(f, tCity, VNP);
            }

            // Reduce negative pheromone for all edges (if negative)
            pheromones.reduceAllNegative(VNP, cityCount);

            // Check for best solution
            if (ant->distancePath < winnerAnt->distancePath) {
                winnerAnt->antCC = ant->antCC;
                winnerAnt->distancePath = ant->distancePath;

                logger.log("|updating best path| ");
                logger.logLine(winnerAnt->antCC);
                logger.log("|updating best path| ");
                logger.logLine(winnerAnt->distancePath);

                for (int i = 0; i < winnerAnt->antCC; i++) {
                    winnerAnt->finalPath[i] = ant->finalPath[i];
                    logger.log("|updating best path| ");
                    logger.logLine(winnerAnt->finalPath[i]->name);
                }
            }

            // Print current best path
            for (int i = 0; i < winnerAnt->antCC; i++) {
                std::cout << winnerAnt->finalPath[i]->name;
                if (i != winnerAnt->antCC - 1) {
                    std::cout << "  ->  ";
                }
            }
            std::cout << std::endl;
        }

        // Evaporate pheromones (both positive AND negative)
        pheromones.evaporatePositive(RHO);
        pheromones.evaporateNegative(RHO);
    }

    // Print final pheromone values
    pheromones.printPositive(cityCount);
    pheromones.printNegative(cityCount);

    // Cleanup ants (but not winnerAnt - it's returned)
    for (int i = 0; i < M; i++) {
        delete Ants[i];
    }
    delete[] Ants;

    return winnerAnt;
}
