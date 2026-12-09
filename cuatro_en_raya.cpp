
#include "raylib.h"
using namespace std;

// clase donde guardamos los datos y funciones del juego
class Juego {
private:

    int v[6][7]; //TABLERO 6 FILAS Y 7 COLUMNAS
    int turno = 1; // indica a quien le toca jugar, 1 rojo y 2 amarillo
    int ganador = 0; // guarda quien gano, 0 ninguno, 1 rojo, 2 amarillo y 3 empate
    int jugadas = 0; // cuenta cuantas fichas se colocaroN
    int rojo = 0; // contador de partidas ganadas por el rojo
    int amarillo = 0; // contador de partidas ganadas por el amarillo

    // cuenta las fichas iguales que estan seguidas 
    // f y c son la fila y columna
                               // df y dc indican hacia donde nos movemos
    int contar(int f, int c, int df, int dc) {
        int total = 0;
        //  se muvemos una posision en la direccion indicada
        f += df; // df filas: 1 abajo, -1 arriba, 0 quieto || dc columnas: 1 derecha, -1 izquierda, 0 quieto
        c += dc; // diagonales df,dc: (1,1) ↘, (-1,-1) ↖, (1,-1) ↙, (-1,1) ↗

        // mientras no salgamos del tablero y la ficha sea del mismo jugador
        while (f >= 0 && f < 6 && c >= 0 && c < 7 && v[f][c] == turno) {

            // aumentamos el contador y seguimos avanzando
            total++;
            f += df;
            c += dc;
        }
         return total;
         // devuelve cuantas fichas encontro

    }

    // comprueva si hay 4 fichas 
    bool gano(int f, int c) {

        // revisa horizontalmente derecha e izquierda
        if (1 + contar(f, c, 0, 1) + contar(f, c, 0, -1) >= 4) return true;
        // revisa verticalmente arriba y abajo
        if (1 + contar(f, c, 1, 0) + contar(f, c, -1, 0) >= 4) return true;
        // revisa la primera diagonal 
        if (1 + contar(f, c, 1, 1) + contar(f, c, -1, -1) >= 4) return true;
        // revisa la segunda diagonal
        if (1 + contar(f, c, 1, -1) + contar(f, c, -1, 1) >= 4) return true;
        // si no encuentra 4 fichas devuelve falso
        return false;
    }

public:
    // constructor
    Juego() {
        reiniciar(); // iniciamos el juego y reinicia en tablarero todo 0
    }
    // limpia el tablero para empesar otra partida
    void reiniciar() {
        // recorre todas las filas y columnas
        for (int f = 0; f < 6; f++) {
            for (int c = 0; c < 7; c++) {
                v[f][c] = 0; // el cero = casilla esta vacia
            }
        }
        turno = 1; // vuelve a comenzar el rojo y se borran los datos de la partida
        ganador = 0;
        jugadas = 0;
        // no borramos rojo y amarillo para conservar el marcador
    }
    // coloca una ficha en la columna que seleccionamos
    void jugar(int c) {
        // no deja jugar fuera del tablero ni despues de terminar
        if(c < 0 || c >= 7 || ganador != 0 ) return;
        // if(turno == 1 && c == 0) return; // bloquea columna 

        // empieza desde abajo para que la ficha caiga
        for (int f = 5; f >= 0; f--) {
            // busca una casilla vacia
            if(v[f][c] == 0) {
                
                v[f][c] = turno; // coloca la ficha del jugador actual
                // aumenta la cantidad de jugadas
                jugadas++;

        
                if(gano(f, c)) { // revisa si el jugador consiguio 4 en raya
                    ganador = turno; 
                    // suma una victoria al jugador que gano
                    if(turno == 1) rojo++;
                    else amarillo++;
                }

                // si se llenaron las 42 casillas es empate
                else if(jugadas == 42) ganador = 3;
                // si nadie gano canbiam al siguiente jugador
                else turno = 3 - turno;
                // termina la funcion para no colocar otra ficha
                return;
            }
        }
    }
    // dibuja todo lo que aparece en la ventana del juego
    void dibujar() {

        // muestra el titulo del juego
        DrawText("CUATRO EN RAYA", 190, 30, 36, DARKBLUE);

        // muestra cuantas partidas gano cada jugador
        DrawText(TextFormat("Rojo: %d     Amarillo: %d", rojo, amarillo), 200, 95, 22, BLACK);
        // muestra si alguien gano, si hubo empate o de quien es el turno
        if (ganador == 1) DrawText("GANO ROJO", 280, 143, 24, RED);
        else if (ganador == 2) DrawText("GANO AMARILLO", 260, 143, 24, ORANGE);
        else if (ganador == 3) DrawText("EMPATE", 300, 143, 24, DARKGRAY);
        else if (turno == 1) DrawText("TURNO: ROJO", 275, 143, 24, RED);
        else DrawText("TURNO: AMARILLO", 245, 143, 24, ORANGE);

        // dibuja el tablero, los numeros indican posicion y tamaño
        DrawRectangle(70, 190, 560, 480, BLUE);

        // recorre la matriz para dibujar cada ficha
        for (int f = 0; f < 6; f++) {
            for (int c = 0; c < 7; c++) {
                // las casillas vacias se dibujan blancas
                Color color = RAYWHITE;
                // segun el numero guardado elegimos el color
                if (v[f][c] == 1) color = RED;
                if (v[f][c] == 2) color = YELLOW;

                // dibuja los circulos, el 32 es el radio de la ficha
                DrawCircle(110 + c * 80, 230 + f * 80, 32, color);
            }
        }
        // dibuja el boton para reiniciar la partida
        DrawRectangle(260, 695, 180, 45, LIGHTGRAY);
        DrawText("REINICIAR", 282, 705, 24, BLACK);
    }
};
int main() {

    // abre una ventana de 700 por 760 pixeles
    InitWindow(700, 760, "Cuatro en raya");
    // intenta mostrar 60 imagenes por segundo
    SetTargetFPS(60);
    // creamos el objeto de nuestra clase juego
    Juego juego;
    // mantiene el juego funcionando hasta cerrar la ventana
    while (!WindowShouldClose()) {
        // detecta cuando presionamos el clic izquierdo del mouse
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            // guardamos la posicion del mouse
            int x = GetMouseX();
            int y = GetMouseY();
            // comprueba si hicimos clic dentro del tablero
            if (x >= 70 && x < 630 && y >= 190 && y < 670) {
                // convierte la posicion del mouse en numero de columna
                juego.jugar((x - 70) / 80);
            }
            // revisa si presionamos el boton reiniciar
            if (x >= 260 && x < 440 && y >= 695 && y < 740) {
                // limpia el tablero para otra partida
                juego.reiniciar();
            }
        }
        if (IsKeyPressed(KEY_R)) {
                juego.reiniciar();
            }
        // inicia el dibujo de la pantalla
        BeginDrawing();
        // limpia el fondo y lo deja blanco
        ClearBackground(RAYWHITE);
        // llama a la funcion que dibuja el juego
        juego.dibujar();
        // termina el dibujo de la pantalla
        EndDrawing();
    }
    // cierra la ventana cuando salimos del juego
    CloseWindow();
    // termina el programa
    return 0;
}
