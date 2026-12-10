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
    Player* testp = new Player();
    
    GameManager* manager = manager->getInstance();
    
    while (menu.StartMenu()) {
        manager->UpdatePlayerPathVisibility(ConfigVars::shouldShowPaths);
        manager->start(50, 150, 3, 3, 120, 28);
        manager->handleGame();
        menu.EndMenu(testp);
    }

    delete testp;
}