#include "Visualizer.h"
#include <iostream>

void Visualizer::drawGrid(City** cities, int width, int height, int start, int finish, int step) {
    int imtirrat = 0;
    int cityCount = width * height;
    for (int i = 0; i < height * 4; i++) {
        std::cout << "\n\t";
        if (i % 4 == 0) {
            for (int j = 0; j < width; j++) {
                if (imtirrat == start) {
                    std::cout << "<S>";
                } else if (imtirrat == finish) {
                    std::cout << "<F>";
                } else {
                    std::cout << cities[imtirrat]->name;
                }
                imtirrat++;
                if (j + 1 != width) {
                    std::cout << "  --" << step << "--  ";
                }
            }
        } else if (i % 4 == 2) {
            if (i + 3 < height * 4) {
                for (int j = 0; j < width; j++) {
                    std::cout << " " << step << " ";
                    for (int im = 0; im < 9; im++) std::cout << " ";
                }
            }
        } else {
            if (i + 3 < height * 4) {
                for (int j = 0; j < width; j++) {
                    std::cout << " | ";
                    for (int im = 0; im < 9; im++) std::cout << " ";
                }
            }
        }
    }
    std::cout << std::endl;
}

void Visualizer::drawPath(City** cities, int width, int height, AntUnit* ant,
                           int start, int finish, int step, FileLogger& logger) {
    int imtirrat = 0;
    int cityCount = width * height;
    bool uuu = false;

    for (int i = 0; i < height * 4; i++) {
        std::cout << "\n\t";
        if (i % 4 == 0) {
            for (int j = 0; j < width; j++) {
                if (imtirrat == start) {
                    std::cout << "<S>";
                } else if (imtirrat == finish) {
                    std::cout << "<F>";
                } else {
                    std::cout << cities[imtirrat]->name;
                }
                if (j + 1 != width) {
                    uuu = false;
                    for (int rrr = 0; rrr < ant->antCC - 1; rrr++) {
                        if (imtirrat == ant->finalPath[rrr]->itemsIndex &&
                            (imtirrat + 1) == ant->finalPath[rrr + 1]->itemsIndex) {
                            uuu = true;
                            break;
                        }
                        if ((imtirrat + 1) == ant->finalPath[rrr]->itemsIndex &&
                            imtirrat == ant->finalPath[rrr + 1]->itemsIndex) {
                            uuu = true;
                            break;
                        }
                    }
                    if (uuu) {
                        std::cout << " * * * * ";
                    } else {
                        std::cout << "  --" << step << "--  ";
                    }
                }
                imtirrat++;
            }
        } else if (i + 3 < height * 4) {
            for (int j = width; j > 0; --j) {
                uuu = false;
                for (int rrr = 0; rrr < ant->antCC - 1; rrr++) {
                    int idx = imtirrat - j;
                    int below = idx + width;
                    if (idx >= 0 && idx < cityCount && below >= 0 && below < cityCount) {
                        if (idx == ant->finalPath[rrr]->itemsIndex &&
                            below == ant->finalPath[rrr + 1]->itemsIndex) {
                            uuu = true;
                            break;
                        }
                        if (below == ant->finalPath[rrr]->itemsIndex &&
                            idx == ant->finalPath[rrr + 1]->itemsIndex) {
                            uuu = true;
                            break;
                        }
                    }
                }
                if (uuu) {
                    std::cout << " * ";
                } else {
                    if (i % 4 == 2) {
                        std::cout << " " << step << " ";
                    } else {
                        std::cout << " | ";
                    }
                }
                std::cout << "         ";
            }
        }
    }
    std::cout << std::endl;
}

void Visualizer::printResult(AntUnit* ant, FileLogger& logger) {
    logger.logLine("\n|||||||||||||||||||| RESULT ||||||||||||||||||||");
    logger.log("\n\tPath length : ");
    logger.logLine(ant->distancePath);
    logger.log("\n\tPath: \t");
    logger.log(ant->finalPath[0]->name);

    std::cout << "\n\tPath: \t" << ant->finalPath[0]->name;

    for (int i = 1; i < ant->antCC; ++i) {
        std::cout << "  ->  " << ant->finalPath[i]->name;
        logger.log("  ->  ");
        logger.log(ant->finalPath[i]->name);
    }
    std::cout << std::endl;
}
