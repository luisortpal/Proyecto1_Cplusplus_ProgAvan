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

    void startPlayers(int totalPlayers, int totalBarbarians, int totalThiefs, int playerInventorySize, int playerBuffSize);

    bool placePlayersonMap();

    bool placeObjectsonMap();

    bool handlePlayerTurn(Player* player);

    std::vector<Cell*> shortCellsByAttractiveness(std::vector<Cell*> cells);

    bool MovePlayerToCell(Cell* startCell, Cell* targetCell);

    /*
     * Cleans and initialises the cells, then generates noise to them
     *
     * @param width The width of the map to generate.
     * @param height The height of the map to generate.
     * @return true by default, false in case of error (memory management or otherwise).
     */

    Player * update();


public:
    GameManager(const GameManager&) = delete;
    GameManager& operator=(const GameManager&) = delete;

    static GameManager* getInstance();

    bool start();

    void UpdatePlayerPathVisibility(bool shouldShowPaths);

    void showMap();
    Player * handleGame();
};

