// Motor 2D creado con la teoría de las matrices por Huguini79 desde cero

#include <windows.h>
#include <stdio.h>
#include <stdbool.h>

struct Jugador {
    int x;
    int y;
};

struct JugadorSalvado {
    int x;
    int y;
};

struct Jugador jugador;
struct JugadorSalvado jugador_salvado;

bool movimiento_activo = false; // Pongo false para que no haya basura ahí en la variable

int matriz_bidimensional[20][20] = {
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, 
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}
};

void SalvarCoordenadasJugador() {
    jugador_salvado.x = jugador.x;
    jugador_salvado.y = jugador.y;
}

void ImprimirMatriz() {
    for (int i = 0; i < 20; i++) {
        for (int j = 0; j < 20; j++) {
            printf("%i", matriz_bidimensional[i][j]);
        }
        printf("\n");
    }
}

void EscribirJugador() {
    // Sobreescribir con un 0 la anterior posición
    matriz_bidimensional[jugador_salvado.y][jugador_salvado.x] = 0;

    // Sobreescribir con un 1 la nueva posición
    matriz_bidimensional[jugador.y][jugador.x] = 1;
}

void MoverCursorArriba() {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    COORD pos = {0, 0};
    SetConsoleCursorPosition(hConsole, pos);
}

void OcultarCursor() {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO info;
    info.dwSize = 1;
    info.bVisible = FALSE;
    SetConsoleCursorInfo(hConsole, &info);
}

void EfectoRellenar() {
    for (int i = 0; i < 20; i++) {
        for (int j = 0; j < 20; j++) {
            matriz_bidimensional[i][j] = 1;
            MoverCursorArriba();
            ImprimirMatriz();
        }
    }
}

void EfectoVaciar() {
    for (int i = 19; i > 0; i--) {
        for (int j = 19; j > 0; j--) {
            matriz_bidimensional[i][j] = 0;
            MoverCursorArriba();
            ImprimirMatriz();
        }
    }
}

void RellenarMatrizConCeros() {
    for (int i = 0; i < 20; i++) {
        for (int j = 0; j < 20; j++) {
            matriz_bidimensional[i][j] = 0;
        }
    }
}

void ComprobarTeclas() {
    // ESTAMOS MANIPULANDO COORDENADAS
    if (GetKeyState(VK_LEFT) & 0x8000) {
        SalvarCoordenadasJugador();
        movimiento_activo = true;
        
        // Comprobar límites
        if (jugador.x == 0) {
            // No hacer nada

        } else if (jugador.x > 0) {
            jugador.x -= 1;
            EscribirJugador();
        }

    }

    if (GetKeyState(VK_RIGHT) & 0x8000) {
        SalvarCoordenadasJugador();
        movimiento_activo = true;
        
        // Comprobar límites
        if (jugador.x == 19) {
            // No hacer nada

        } else if(jugador.x < 19) {
            jugador.x += 1;
            EscribirJugador();
        }
    }

    if (GetKeyState(VK_UP) & 0x8000) {
        SalvarCoordenadasJugador();
        movimiento_activo = true;

        // Comprobar límites
        if (jugador.y == 0) {
            // No hacer nada


        } else if (jugador.y > 0) {
            jugador.y -= 1;
            EscribirJugador();
        }
    }

    if (GetKeyState(VK_DOWN) & 0x8000) {
        SalvarCoordenadasJugador();
        movimiento_activo = true;

        // Comprobar límites
        if (jugador.y == 19) {
            // No hacer nada

        } else if (jugador.y < 19) {
            jugador.y += 1;
            EscribirJugador();
        }
    }
}

void bucle() {
    OcultarCursor();
    RellenarMatrizConCeros();
    while (1) {
        MoverCursorArriba();
        ComprobarTeclas();
        ImprimirMatriz();
        Sleep(16);
    }

}

int main() {
    system("cls");
    EfectoRellenar();
    MoverCursorArriba();
    EfectoVaciar();
    MoverCursorArriba();
    Sleep(2);
    system("cls");
    // Bucle con la lógica principal del juego
    bucle();
}