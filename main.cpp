#include "gui.hpp"
#include "listaparole.hpp"
#include "utility.hpp"
#include "raylib.h"

/*
 * Compilazione (Windows MSYS2 UCRT64):
 *   pacman -S mingw-w64-ucrt-x86_64-raylib
 *   g++ -std=c++17 -O2 main.cpp gui.cpp gioco.cpp listaparole.cpp classifica.cpp local.cpp utility.cpp -o typing_game.exe -mwindows -lraylib -lopengl32 -lgdi32 -lwinmm
 * 
 * Compilazione (Linux):
 *   g++ -std=c++17 -O2 main.cpp gui.cpp gioco.cpp listaparole.cpp classifica.cpp local.cpp utility.cpp -o typing_game -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
 */

int main() {
    random_init();
    caricaDatabaseTesti("parole.csv", "frasi.csv");

    SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_MSAA_4X_HINT | FLAG_VSYNC_HINT);
    InitWindow(1280, 720, "Typing of the undead");
    InitAudioDevice();
    SetWindowMinSize(960, 600);
    SetTargetFPS(60);
    SetExitKey(KEY_NULL); // ESC gestito manualmente (termina partita / torna al menu)

    RisorseGUI risorse = caricaRisorseGUI();
    StatoUI ui;

    while (!WindowShouldClose() && !ui.chiudiApp) {
        float dt = GetFrameTime();
        if (dt > 0.25f) dt = 0.25f;

        aggiornaGUI(ui, risorse, dt);
        disegnaGUI(ui, risorse);
    }

    rilasciaRisorseGUI(risorse);
    CloseAudioDevice();
    CloseWindow();
    return 0;
}
