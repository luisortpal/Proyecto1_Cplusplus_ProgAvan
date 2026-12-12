# Proyecto1_C-_ProgAvan

Este proyecto es un simulador de battle royale basado en C++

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