// Proyecto1_Cplusplus_ProgAvan.cpp : Este archivo contiene la función "main". La ejecución del programa comienza y termina ahí.
//

#include <iostream>
#include <windows.h>
#include "MapManager.h"

int main()
{
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    MapManager* manager = manager->getInstance();
    Map submap = Map();
    int none;

    manager->start(120, 28);

    while (true) {
        manager->update();
        manager->getRandomCell();
        std::cout << manager->toString();
        Cell* cellA;
        Cell* cellB;

        manager->getCellByIndex(0, 0, &cellA);
        manager->getCellByIndex(20, 10, &cellB);
        if (manager->getSubMap(cellA, cellB, &submap, 2)) {
            std::cout << "\n\n";
            std::cout << submap.toString();
        }
        else {
            std::cout << "\nsubmap Error\n";
        }

        std::cin >> none;
    }
}