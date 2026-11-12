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
    int none;

    while (true) {
        manager->start(120, 28);
        std::cout << manager->toString();
        std::cin >> none;
    }
}