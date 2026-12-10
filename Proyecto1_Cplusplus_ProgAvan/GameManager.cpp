#include "GameManager.h"
#include <cstdlib>
#include <omp.h>
#include <iostream>
#include <conio.h>
#include "Barbarian.h"
#include "Thief.h"
#include "ConfigVars.h"

GameManager* GameManager::instance = nullptr;

GameManager::GameManager()
{
    pathing = new Astar();
    mapManager = MapManager::getInstance();
    combatManager = new CombatManager();
}

/* Singleton reference */
GameManager* GameManager::getInstance()
{
    if (instance == nullptr)
        instance = new GameManager();
    return instance;
}

void GameManager::clearMemory() 
{
    if (objects.size() > 0) {
        for (Object* object : objects)
        {
            //FIXME: No memory leak, but players will delete their own equipped objects, should we keep track of them in this vector?
            if (object->getOwner() == nullptr) {
                delete object;
            }
        }
        objects.clear();
    }
    if (players.size() > 0) {
        for (Player* player : players)
        {
            delete player;
        }
        players.clear();
    }
    
}

void GameManager::startObjects(int totalObjects) 
{
    int objectLife = 0;
    int objectArmor = 0;
    int objectStrength = 0;
    int objectSpeed = 0;
    int objectRangeVision = 0;
    Stats objectRandomStats(0, 0, 0, 0, 0);
    Object* generatedObject;

    for (int i = 0; i < totalObjects; i++) {
        if (rand() % 2 == 0) {
            objectLife = rand() % 20;
            objectArmor = rand() % 3;
            objectStrength = rand() % 5;
            objectSpeed = rand() % 20;
            objectRangeVision = rand() % 10;
            objectRandomStats = Stats(objectLife, objectArmor, objectStrength, objectSpeed, objectRangeVision);
            generatedObject = new EquippableObject(objectRandomStats);

        }
        else {
            objectLife = rand() % 60;
            objectArmor = rand() % 9;
            objectStrength = rand() % 15;
            objectSpeed = rand() % 40;
            objectRangeVision = rand() % 30;
            objectRandomStats = Stats(objectLife, objectArmor, objectStrength, objectSpeed, objectRangeVision);
            //FIXME: shouldn't initialise uncontroled memory like this, very dangerous
            Buff consumableObjectBuff = Buff(objectRandomStats, rand() % 3 + 1);
            generatedObject = new ConsumableObject(consumableObjectBuff);
        }

        objects.push_back(generatedObject);
    }
}

void GameManager::startPlayers(int totalPlayers, int totalBarbarians, int totalThiefs, int playerInventorySize, int playerBuffSize)
{
    int playerLife = 0;
    int playerArmor = 0;
    int playerStrength = 0;
    int playerSpeed = 0;
    int playerRangeVision = 0;
    Stats playerRandomStats(0, 0, 0, 0, 0);

    for(int i = 0; i < totalBarbarians; i++){
        playerLife = rand() % 40 + 10;
        playerArmor = rand() % 5;
        playerStrength = rand() % 10 + 4;
        playerSpeed = rand() % 20 + 5;
        playerRangeVision = rand() % 5 + 10;
        playerRandomStats = Stats(playerLife, playerArmor, playerStrength, playerSpeed, playerRangeVision);
        Buff barbarianBuff = Buff(Stats(10,1,5,5,0), rand() % 3 + 1);
        players.push_back(new Barbarian(i, "barbarian", playerLife, playerRandomStats, playerBuffSize, playerInventorySize, barbarianBuff));
    }

    for(int i = 0; i < totalThiefs; i++){
        playerLife = rand() % 20 + 10;
        playerArmor = rand() % 10;
        playerStrength = rand() % 5 + 2;
        playerSpeed = rand() % 40 + 10;
        playerRangeVision = rand() % 5 + 20;
        playerRandomStats = Stats(playerLife, playerArmor, playerStrength, playerSpeed, playerRangeVision);
        players.push_back(new Thief(i, "thief", playerLife, playerRandomStats, playerBuffSize, playerInventorySize));
    }

    for (int i = 0; i < totalPlayers - (totalBarbarians + totalThiefs); i++) {
        playerLife = rand() % 30 + 10;
        playerArmor = rand() % 8;
        playerStrength = rand() % 7 + 2;
        playerSpeed = rand() % 30 + 10;
        playerRangeVision = rand() % 10 + 20;
        playerRandomStats = Stats(playerLife, playerArmor, playerStrength, playerSpeed, playerRangeVision);
        players.push_back(new Player(i, "basePlayer", playerLife, playerRandomStats, playerBuffSize, playerInventorySize));
    }
}

//FIXME: add check for mapManager state (is it started?)
bool GameManager::placePlayersonMap() {
    bool returnValue = false;
    Cell* randomCell = nullptr;
    int retries = 0;

    for (Player* player : players)
    {
        retries = 0;
        do {
            randomCell = mapManager->getRandomCell();
        } while (randomCell != nullptr && randomCell->getPlayer() != nullptr && retries++ < 5);
        if (randomCell != nullptr && retries < 5) {
            returnValue = true;
            randomCell->setPlayer(player);
        }
    }

    return returnValue;
}

//FIXME: add check for mapManager state (is it started?)
bool GameManager::placeObjectsonMap() {
    bool returnValue = false;
    Cell* randomCell = nullptr;
    int retries = 0;

    for (Object* object : objects)
    {
        do {
            randomCell = mapManager->getRandomCell();
        } while (randomCell != nullptr && randomCell->getObject() != nullptr && retries++ < 5);
        if (randomCell != nullptr && retries < 5) {
            returnValue = true;
            if (randomCell->getPlayer() != nullptr) {
                randomCell->getPlayer()->addObject(object);
            }
            else {
                randomCell->setObject(object);
            }
        }
    }

    return returnValue;
}

/* We initialise the ammount of players and objects, afterwards we initialise the map and place the players and objects randomly on it. If an object where to be placed randomly on a player's space then we attempt to give the player the object. This function will remove all previous data*/
bool GameManager::start()
{
    bool returnValue = false;
    int mapWidth = ConfigVars::map_width;
    int mapHeight = ConfigVars::map_height;
    if (ConfigVars::num_players > 1 && ConfigVars::num_objects > 1 && ConfigVars::max_equipment_size > 0 && ConfigVars::max_buff_size > 0 && ConfigVars::map_width > 0 && ConfigVars::map_height > 0) {
        this->clearMemory();

        this->startPlayers(ConfigVars::num_players, ConfigVars::num_barbarians, ConfigVars::num_thiefs, ConfigVars::max_equipment_size, ConfigVars::max_buff_size);

        this->startObjects(ConfigVars::num_objects);

        mapManager->start(mapWidth, mapHeight);

        returnValue = this->placePlayersonMap() && this->placeObjectsonMap();
    }
    return returnValue;
}

//Returns true whenever a combat should be initialised, false otherwise, regardless of wether the movement was done or not
bool GameManager::MovePlayerToCell(Cell* startCell, Cell* targetCell) {
    bool returnValue = false;
    if (startCell != nullptr && targetCell != nullptr && startCell != targetCell) {
        Player* player = startCell->getPlayer();
        if (player != nullptr) {
            if (targetCell->getPlayer() != nullptr) {
                returnValue = true;
                Cell* nearTarget = mapManager->getPlayerFreeCellNearby(targetCell);
                if (nearTarget) {
                    startCell->setPlayer(nullptr);
                    nearTarget->setPlayer(player);
                    if (nearTarget->getObject() != nullptr) {
                        player->addObject(nearTarget->getObject());
                        nearTarget->setObject(nullptr);
                    }
                }
            }
            else {
                startCell->setPlayer(nullptr);
                targetCell->setPlayer(player);
                if (targetCell->getObject() != nullptr) {
                    player->addObject(targetCell->getObject());
                    targetCell->setObject(nullptr);
                }
            }
        }
    }

    return returnValue;
}

//Shorts the cells of a vector by the stats of the objects inside of them
std::vector<Cell*> GameManager::shortCellsByAttractiveness(std::vector<Cell*> cells) {

    std::vector<Cell*> attractiveCells = cells;

    std::sort(attractiveCells.begin(), attractiveCells.end(),
        [](Cell* a, Cell* b) {
            ConsumableObject* isAConsumable = dynamic_cast<ConsumableObject*>(a->getObject());
            EquippableObject* isAEquipable = dynamic_cast<EquippableObject*>(a->getObject());
            ConsumableObject* isBConsumable = dynamic_cast<ConsumableObject*>(b->getObject());
            EquippableObject* isBEquipable = dynamic_cast<EquippableObject*>(b->getObject());
            Stats cellAstats = Stats(0, 0, 0, 0, 0);
            float cellAstatTotal = 0;
            Stats cellBstats = Stats(0, 0, 0, 0, 0);
            float cellBstatTotal = 0;
            int isAPlayer = 1;
            int isBPlayer = 1;
            if (isAConsumable) {
                cellAstats = isAConsumable->getBuff().modifier;
                cellAstatTotal = -30;
            }
            else if (isAEquipable) {
                cellAstats = isAEquipable->getPassiveBuffs();
            }
            else {
                if (a->getPlayer() != nullptr) {
                    isAPlayer = -1;
                    cellAstats = a->getPlayer()->getCurrentStats();
                }
            }
            if (isBConsumable) {
                cellBstats = isBConsumable->getBuff().modifier;
                cellBstatTotal = -30;
            }
            else if (isBEquipable) {
                cellBstats = isBEquipable->getPassiveBuffs();
            }
            else {
                if (b->getPlayer() != nullptr) {
                    isBPlayer = -1;
                    cellBstats = b->getPlayer()->getCurrentStats();
                }
            }
            if (a->getOutside()) {
                cellAstatTotal -= 30;
            }
            if (b->getOutside()) {
                cellBstatTotal -= 30;
            }
            cellAstatTotal += (cellAstats.life + cellAstats.armor + cellAstats.strength + cellAstats.speed + cellAstats.range_vision) * isAPlayer;
            cellBstatTotal += (cellBstats.life + cellBstats.armor + cellBstats.strength + cellBstats.speed + cellBstats.range_vision) * isBPlayer;
            return cellAstatTotal > cellBstatTotal;
        });

    return attractiveCells;
    
}

bool GameManager::handlePlayerTurn(Player* player) {
    std::vector<Cell*> POIneraby;

    Cell* playerPosition = mapManager->findCellbyPlayer(player);

    if (playerPosition == nullptr) {
        return false;
    }

    POIneraby = mapManager->getPOIinRadius(playerPosition, player->getCurrentStats().range_vision);

    std::vector<Cell*> mostAttractivePOI = shortCellsByAttractiveness(POIneraby);

    std::vector<Map *> subMaps;
    Cell* closestPOI = nullptr;
    Map* closestPOIMap = nullptr;
    float lowestCost = 999999999;
    for (int i = 0; i < std::min(3, (int)mostAttractivePOI.size()); i++) {
        subMaps.push_back(new Map());
        mapManager->getSubMap(playerPosition, mostAttractivePOI[i], subMaps[i], 3);
        float currentCost = pathing->calculateCostfromAtoB(subMaps[i], playerPosition, mostAttractivePOI[i]);
        if (currentCost < lowestCost) {
            lowestCost = currentCost;
            closestPOI = mostAttractivePOI[i];
            closestPOIMap = subMaps[i];
        }
    }

    if (closestPOI != nullptr) {
        Cell* playerTarget = pathing->traversefromAtoB(closestPOIMap, playerPosition, closestPOI, player->getCurrentStats().speed);
        if (playerTarget) {
            bool shouldCombatStart = MovePlayerToCell(playerPosition, playerTarget);
            if (shouldCombatStart) {
                combatManager->RunCombat(player, playerTarget->getPlayer());
            }
        }
    } else {
        Map toCenterSubMap = Map();
        mapManager->getSubMap(playerPosition, mapManager->getMapCenter(), &toCenterSubMap, 3);
        Cell* playerTarget = pathing->traversefromAtoB(&toCenterSubMap, playerPosition, mapManager->getMapCenter(), player->getCurrentStats().speed);
        if (playerTarget) {
            bool shouldCombatStart = MovePlayerToCell(playerPosition, playerTarget);
            //Start combat? (shouldn't be reachable)
            if (shouldCombatStart) {
                combatManager->RunCombat(player, playerTarget->getPlayer());
            }
        }
    }

    for (Map* map : subMaps) {
        delete map;
    }

    player->manageBuffs();

    return true;
}

/* Handle player logic on the map. Update map as the last step*/
Player * GameManager::update()
{
    Player * returnValue = nullptr;
    mapManager->update();

    std::random_device rd;
    std::mt19937 gen(rd());
    
    //shuffle players for random turn order
    std::shuffle(players.begin(), players.end(), gen);

    int playersAlive = 0;
    for (Player* player : players)
    {
        if (handlePlayerTurn(player)) {
            returnValue = player;
            Cell* playerCell = mapManager->findCellbyPlayer(player);
            playersAlive++;
            if (playerCell->getOutside()) {
                player->damagePlayer(2);
            }
            if (player->isDead()) {
                playerCell->setPlayer(nullptr);
            }
        }
    }
    
    std::cout << "Current Players alive: " << playersAlive << "\n";
    if (playersAlive > 1) {
        returnValue = nullptr;
    }

    return returnValue;
}

void GameManager::UpdatePlayerPathVisibility(bool shouldShowPaths)
{
    pathing->setPaint(shouldShowPaths);
}

void GameManager::showMap()
{
    std::cout << mapManager->toString();
}

Player * GameManager::handleGame() {
    Player* returnValue = nullptr;
    std::cout << "Game Started!\n";
    this->showMap();
    while (true)
    {
        char key = _getch();

        if (key == 27) //ESC
        {
            std::cout << "Game canceled, returning to menu...\n";
            break;
        }
        else if (key == 13) // ENTER
        {
            returnValue = this->update();
            this->showMap();

            if (returnValue != nullptr) {
                std::cout << "Game Finished!\n";
                break;
            }
        }
    }

    return returnValue;
}