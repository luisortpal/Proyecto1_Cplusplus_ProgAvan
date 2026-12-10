// Proyecto1_Cplusplus_ProgAvan.cpp : Este archivo contiene la función "main". La ejecución del programa comienza y termina ahí.
//

#include <iostream>
#include <windows.h>
#include "GameManager.h"
#include "MenuManager.h"
#include "ConfigVars.h"

int main()
{
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    MenuManager menu;
    Player* winner = nullptr;
    
    GameManager* manager = manager->getInstance();
    
    while (menu.StartMenu()) {
        manager->UpdatePlayerPathVisibility(ConfigVars::shouldShowPaths);
        manager->start();
        winner = manager->handleGame();
        if (winner != nullptr) {
            menu.EndMenu(winner);
        }
    }
}