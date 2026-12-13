# Proyecto1_C-_ProgAvan

Este proyecto es un simulador de battle royale basado en C++
Hecho por Luis Ortega Palacios y Óscar Baltasar Jiménez Casas

## Como funciona

Al inicio del programa el jugador puede configurar los parametros de juego: tamaño de mapa, cantidad de objectos y jugadores, máximo de items y buffs de jugadores, y si se quiere mostrar los caminos y el combat log de los jugadores.  
Una vez configurado el juego puede ser inicializado, tras lo cual el jugador deberá avanzar los turnos pulsando la tecla Enter o cancelar el juego pulsando la tecla Escape.  
Una vez el juego termine se le notificará al jugador cual ha sido el ganador y se le devolverá al menu principal, para cambiar las variables de juego, empezar uno nuevo o salir del programa.

## Como compilar
Usando Visual Studio, se puede importar el projecto y compilar usando las funciones normales de este.

## Como generar la documentación
Usando Doxygen, se ejecuta el siguiente comando en la carpeta root del repositorio:
```bash
doxygen .\Proyecto1_Cplusplus_doxyfile
```
Tras el cual se nos generarán las carpetas html y latex, y podemos acceder a html/index.html para ver lo generado

## Estructura del código

La funcion main se encuentra en el fichero Proyecto1_Cplusplus_ProgAvan.cpp, la cual llama a nuestros objectos MenuManager y GameManager

MenuManager maneja la configuración, el inicio de juego y la salida del programa, mientras que GameManager maneja lo que es el inicio de los objetos, personajes y mapa de juego. ConfigVars define el namespace que comparten las variables de configuración de MenuManager con el resto del juego (especificamente con GameManager)

GameManager se encarga de manejar tambien la logica de jugadores en cada turno, buscando los puntos de interes alrededor suya y usando la clase Astar para ir a por los más interesantes.

Las clases Barbarian y Thief heredan de Player, mientras que las clases EquippableObject y ConsumableObject heredan de Object. Estas clases, junto a los structs Buff y Stats definen los objetos y jugadores del juego, sus stats (vida, stats actuales, buffos...) y sus métodos.

CombatManager se encarga de manejar el combate entre dos jugadores, dando diferentes comportamientos dependiendo de la situación de cada jugador.

Las clases Cell y Map definen la base del manejado de mapa, mientras que la clase MapManager se especifica en el manejado de un mapa global de juego y de llamar a la generacion de terreno de MapNoise. Todas tienen sus métodos update para actualizar en cada turno de juego.

Y Astar se encarga del manejado de movimiento de los jugadores en el mapa. Se espera que se llame con submaps calculados por MapManager para reducir costes de calculos de pathing
