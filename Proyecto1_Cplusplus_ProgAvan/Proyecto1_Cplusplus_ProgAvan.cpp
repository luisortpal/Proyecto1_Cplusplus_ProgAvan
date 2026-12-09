// Proyecto1_Cplusplus_ProgAvan.cpp : Este archivo contiene la función "main". La ejecución del programa comienza y termina ahí.
//

#include <iostream>
#include <windows.h>
#include "MapManager.h"
#include "Astar.h"
#include "Player.h"
#include "Barbarian.h"
#include "Thief.h"
#include "CombatManager.h"
#include "MenuManager.h"

void MenuTest() {
    MenuManager test;
    Player* winner = new Player();

    while (test.StartMenu()) {
        while (test.EndMenu(winner)) {

            delete winner;
            winner = new Player(rand()%10, "another one", 10, Stats(), ConfigVars::max_buff_size, ConfigVars::max_equipment_size);
        }
    }

    delete winner;
}

int main()
{
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    MapManager* manager = manager->getInstance();
    Map submap = Map();
    Astar astar = Astar();

    
    MenuTest();

    /*
    int none;

    manager->start(120, 28);

    while (true) {
        manager->update();
        manager->getRandomCell();
        std::cout << manager->toString();
        Cell* cellA;
        Cell* cellB;

        cellA = manager->getCellByIndex(0, 0);
        cellB = manager->getCellByIndex(20, 10);
        if (manager->getSubMap(cellA, cellB, &submap, 2)) {
            std::cout << "Cost from A to B: " << astar.calculateCostfromAtoB(&submap, cellA, cellB) << "\n";
            astar.traversefromAtoB(&submap, cellA, cellB, 20);
            std::cout << "\n\n";
            std::cout << submap.toString();
        }
        else {
            std::cout << "\nsubmap Error\n";
        }

        std::cin >> none;
    }*/
}