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
    MenuManager test;
    Player* testp = new Player();

    while (test.StartMenu()) {
        
        GameManager* manager = manager->getInstance();
        manager->start(50, 150, 3, 3, 120, 28);
        manager->UpdatePlayerPathVisibility(true);
        manager->showMap();
        manager->update();
        manager->showMap();
        manager->UpdatePlayerPathVisibility(false);
        manager->update();
        manager->showMap();
        
        test.EndMenu(testp);
    }
}