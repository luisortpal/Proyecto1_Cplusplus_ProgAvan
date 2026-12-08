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

void TestPlayer() {
    int count = 0;
    int max_buff_array_size;
    int max_equipment_array_size;

    std::cout << "Insert Max inventory size for all players:" << std::endl;
    std::cin >> max_equipment_array_size;
    std::cout << "Insert Max num buffers that players are allowed to have at the saame time:" << std::endl;
    std::cin >> max_buff_array_size;

    Stats stest (0, 1, 5, 3, 2);
    Stats stest2 (1, 1, 10, 3, 2);
    Buff* btest = new Buff(stest2, 1);
    Buff* btest2 = new Buff(stest2, 1);
    EquippableObject* etest = new EquippableObject(stest);
    ConsumableObject* ctest = new ConsumableObject(btest);

    Player* p1 = new Player(1, "basePlayer", 10, stest, max_buff_array_size, max_equipment_array_size);
    Player* p2 = new Player(2, *p1);

    std::cout << "ID" << std::endl;
    std::cout << "P1 ID: " << p1->getId() << std::endl;
    std::cout << "P2 ID: " << p2->getId() << std::endl << std::endl;
    if (p1->getId() != p2->getId())
        count++;

    if (p2->addObject(ctest) && p1->addObject(etest))
        count++;

    std::cout << "MAX LIFE" << std::endl;
    std::cout << "P1 BASE: " << p1->getBaseMaxLife() << " BUFFED: " << p1->getMaxLife() << std::endl;
    std::cout << "P2 BASE: " << p2->getBaseMaxLife() << " BUFFED: " << p2->getMaxLife() << std::endl << std::endl;
    if (p1->getBaseMaxLife() == p2->getBaseMaxLife())
        count++;

    std::cout << "STATS" << std::endl;
    std::cout << "P1 BASE: " << p1->getBaseStats() << " BUFFED: " << p1->getCurrentStats() << std::endl;
    std::cout << "P2 BASE: " << p2->getBaseStats() << " BUFFED: " << p2->getCurrentStats() << std::endl << std::endl;
    if (p1->getBaseStats() == p2->getBaseStats())
        count++;

    if (p1->getCurrentStats() != p2->getCurrentStats())
        count++;

    vector<Object*> e1 = p1->getEquipment();
    vector<Object*> e2 = p2->getEquipment();

    if (p1->removeObject(e1[0]))
        count++;
    if (p2->addBuffFromConsumableObject(e2[0]))
        count++;

    std::cout << "STATS 2" << std::endl;
    std::cout << "P1 BASE: " << p1->getBaseStats() << " BUFFED: " << p1->getCurrentStats() << std::endl;
    std::cout << "P2 BASE: " << p2->getBaseStats() << " BUFFED: " << p2->getCurrentStats() << std::endl << std::endl;
    if (p1->getBaseStats() == p2->getBaseStats())
        count++;

    if (p1->getCurrentStats() != p2->getCurrentStats())
        count++;

    int v21 = p2->getCurrentLife();
    int v11 = p1->getCurrentLife();

    p1->manageBuffs();
    p2->manageBuffs();

    int v12 = p1->getCurrentLife();
    int v22 = p2->getCurrentLife();

    std::cout << "BUFF MANAGEMENT" << std::endl;
    std::cout << "P1 PRE: " << v11 << " POST: " << v12 << std::endl;
    std::cout << "P2 PRE: " << v21 << " POST: " << v22 << std::endl << std::endl;
    if (v11 == v12 && v21 != v22)
        count++;

    p1->damagePlayer(p2->getCurrentStats().strength);

    v21 = p2->getCurrentLife();
    v11 = p1->getCurrentLife();

    p1->healPlayer(5);
    p2->damagePlayer(10);

    v12 = p1->getCurrentLife();
    v22 = p2->getCurrentLife();
    std::cout << "DAMAGE" << std::endl;
    std::cout << "P1 DAMAGED: " << v11 << " HEALED: " << v12 << std::endl;
    std::cout << "P2 BASE: " << v21 << " KILLED: " << v22 << std::endl << std::endl;
    if (p2->isDead())
        count++;

    

    for (int i = 0; i < max_buff_array_size;i++) {
        p2->addBuff(*btest2);
    }

    if (!p2->addBuff(*btest2)) {
        count++;
        std::cout << "MAX BUFF GOOD" << std::endl << std::endl;
    }

    for (int i = 0; i < max_equipment_array_size;i++) {
        p1->addObject(new ConsumableObject());
    }

    if (!p1->addObject(new ConsumableObject())) {
        count++;
        std::cout << "MAX EQUIPMENT GOOD" << std::endl << std::endl;
    }
    
    std::cout << "COUNT: " << count << " of 13" << std::endl;

    delete btest2;
    delete p1;
    delete p2;
}

int main()
{
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    MapManager* manager = manager->getInstance();
    Map submap = Map();
    Astar astar = Astar();

    int none;

    TestPlayer();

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
    }
}