#pragma once
#include "MapManager.h"
#include "Astar.h"
#include "Player.h"
#include "Object.h"
#include "CombatManager.h"

class GameManager
{
private:
    GameManager();
    static GameManager* instance;

    CombatManager* combatManager;
    MapManager* mapManager;
    Astar* pathing;

    std::vector<Player*> players;
    std::vector<Object*> objects;

    void clearMemory();

    void startObjects(int totalObjects);

    void startPlayers(int totalPlayers, int playerInventorySize, int playerBuffSize);

    bool placePlayersonMap();

    bool placeObjectsonMap();

    bool handlePlayerTurn(Player* player);

    std::vector<Cell*> shortCellsByAttractiveness(std::vector<Cell*> cells);


public:
    GameManager(const GameManager&) = delete;
    GameManager& operator=(const GameManager&) = delete;

    static GameManager* getInstance();

    bool start(int ammountPlayers, int ammountObjects, int playerInventorySize, int playerBuffSize, int mapWidth, int mapHeight);

    bool MovePlayerToCell(Cell* startCell, Cell* targetCell);

    

    /*
     * Cleans and initialises the cells, then generates noise to them
     *
     * @param width The width of the map to generate.
     * @param height The height of the map to generate.
     * @return true by default, false in case of error (memory management or otherwise).
     */

    bool update();

    void UpdatePlayerPathVisibility(bool shouldShowPaths);

    void showMap();
    void handleGame();
};

