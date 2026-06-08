#include <iostream>
#include <cstdlib>
#include <ctime>

#include "Config.h"
#include "GridGraph.h"
#include "PheromoneMatrix.h"
#include "AntColony.h"
#include "Visualizer.h"
#include "FileLogger.h"

int main() {
    std::srand(static_cast<unsigned>(std::time(nullptr)));

    FileLogger logger("Proj.txt");

    int widthGrid = 0, heightGrid = 0, stepGrid = 0;
    int startCity = 0, endCity = 0;
    int countCounteraction = 0;

    // Print default parameters
    logger.logLine("\n\t\tDefault Parameters:");
    logger.log("Total Ants (M)\t\t\t"); logger.logLine(M);
    logger.log("Alpha (pheromone weight)\t"); logger.logLine(ALPHA);
    logger.log("Beta (heuristic weight)\t\t"); logger.logLine(BETTA);
    logger.log("Colony Lifetime (T_MAX)\t\t"); logger.logLine(T_MAX);
    logger.log("Evaporation Rate (RHO)\t\t"); logger.logLine(RHO);
    logger.log("Negative Pheromone (VNP)\t"); logger.logLine(VNP);
    logger.logLine("");

    // Input grid dimensions
    while (widthGrid < CC_MIN || widthGrid > CC_MAX) {
        std::cout << "\n\tEnter Grid Width [" << CC_MIN << ", " << CC_MAX << "] : ";
        std::cin >> widthGrid;
    }
    while (heightGrid < CC_MIN || heightGrid > CC_MAX) {
        std::cout << "\n\tEnter Grid Height [" << CC_MIN << ", " << CC_MAX << "] : ";
        std::cin >> heightGrid;
    }
    while (stepGrid < 1) {
        std::cout << "\n\tEnter Grid Step : ";
        std::cin >> stepGrid;
    }

    logger.log("\n\tGrid Width: "); logger.logLine(widthGrid);
    logger.log("\tGrid Height: "); logger.logLine(heightGrid);
    logger.log("\tGrid Step: "); logger.logLine(stepGrid);

    int countCity = heightGrid * widthGrid;

    // Input start and finish cities
    while (startCity < 1 || startCity > countCity) {
        std::cout << "\n\tEnter start city from 1 to " << countCity << " : ";
        std::cin >> startCity;
    }
    while (endCity < 1 || endCity > countCity || endCity == startCity) {
        std::cout << "\tEnter finish city from 1 to " << countCity
                  << ", excluding " << startCity << " : ";
        std::cin >> endCity;
    }

    logger.log("\tStart City: "); logger.logLine(startCity);
    logger.log("\tFinish City: "); logger.logLine(endCity);

    int maxCounteraction = (widthGrid - 2) * (heightGrid - 2);
    while (countCounteraction < 1 || countCounteraction > maxCounteraction) {
        std::cout << "\tEnter number of counteraction cities from 1 to " << maxCounteraction << " : ";
        std::cin >> countCounteraction;
    }
    logger.log("\tCounteraction cities count: "); logger.logLine(countCounteraction);

    int* matrCountCounteraction = new int[countCounteraction];
    for (int i = 0; i < countCounteraction; i++) {
        matrCountCounteraction[i] = -1;
    }

    std::cout << "\tEnter NUMBERS of < " << countCounteraction
              << " > counteraction cities, excluding START and FINISH city :" << std::endl;
    logger.log("\tEnter counteraction city numbers:");

    for (int i = 0; i < countCounteraction; i++) {
        while (true) {
            std::cout << "\t #" << i + 1 << "  = ";
            std::cin >> matrCountCounteraction[i];
            logger.log("\t #"); logger.log(i + 1); logger.log(" = "); logger.logLine(matrCountCounteraction[i]);

            if (matrCountCounteraction[i] > 0 && matrCountCounteraction[i] <= countCity &&
                matrCountCounteraction[i] != startCity && matrCountCounteraction[i] != endCity) {
                break;
            }
            std::cout << "\tInvalid input. Try again.\n";
        }
    }

    // Convert to 0-based indices
    startCity--;
    endCity--;

    // Build the grid graph
    GridGraph graph(widthGrid, heightGrid, stepGrid);

    // Draw initial grid
    Visualizer::drawGrid(graph.getCities(), widthGrid, heightGrid, startCity, endCity, stepGrid);

    // Initialize pheromone matrix (negative starts at -VNP, will be overridden for counteraction)
    PheromoneMatrix pheromones(MATR_SIZE, START_PHEROMONE, -VNP);

    // Run ACO
    AntUnit* result = AntColony::optimize(startCity, endCity, graph, pheromones,
                                          matrCountCounteraction, countCounteraction, logger);

    // Print and visualize result
    Visualizer::printResult(result, logger);
    Visualizer::drawPath(graph.getCities(), widthGrid, heightGrid, result,
                          startCity, endCity, stepGrid, logger);

    // Cleanup
    delete result;
    delete[] matrCountCounteraction;

    logger.logLine("\nFile is saved in the same directory as this project, named 'Proj.txt'");

    std::cout << "\nPress Enter to exit...";
    std::cin.get();
    std::cin.get();

    return 0;
}
