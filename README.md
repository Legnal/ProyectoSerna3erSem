# 8-Puzzle (Estructuras de Datos II)

Juego 8-puzzle en C++ con SFML 3 y busqueda A* (heuristica Distancia Manhattan).

## Requisitos
- g++ con soporte C++17 (WinLibs), SFML 3.1.0 (modulos graphics, window, system y **audio**).
- Si compilas con sonido, junto al .exe deben estar los DLL de SFML (incluido `openal32.dll`).

## Compilar (ejemplo)
```
g++ -std=c++17 main.cpp Board.cpp BoardRenderer.cpp AStarSolver.cpp ScoreManager.cpp SoundManager.cpp ManualModeScreen.cpp IntelligentModeScreen.cpp MainMenuScreen.cpp ScoresScreen.cpp -o puzzle.exe -I C:\SFML-3.1.0\include -L C:\SFML-3.1.0\lib -lsfml-graphics -lsfml-window -lsfml-audio -lsfml-system
```

## Ejecutar
Coloca la carpeta `assets/` **junto al .exe** (con `DejaVuSans.ttf` o `arial.ttf`, `move.wav` y `win.wav`).
El juego tambien busca `../assets/` y la fuente `C:/Windows/Fonts/arial.ttf`.
`scores.txt` se crea en la carpeta desde donde se ejecuta.

## Uso
- Menu: alias (clic y escribir, Enter), nivel 1/2, modo manual, modo inteligente, puntuaciones, sonido, salir.
- Manual: clic en una pieza junto al espacio; "Sugerir movimiento (A*)"; "Nuevo juego aleatorio".
- Inteligente: inicio aleatorio; "Editar inicio/meta" (clic en dos casillas para intercambiarlas);
  "Resolver con A*"; paso a paso o auto-reproduccion.
- Puntuaciones: reporte de mayor a menor (rueda del raton o flechas para desplazar).

## Integrantes
Angel Leonardo Ramirez Torres
Diana Regina Rodriguez Gil
