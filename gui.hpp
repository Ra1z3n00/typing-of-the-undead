#ifndef GUI_HPP
#define GUI_HPP

#include "classifica.hpp"
#include "gioco.hpp"
#include "utility.hpp"

#include "raylib.h"
#include <string>
#include <vector>

enum class Schermata {
    MENU,
    CARICAMENTO,
    GIOCO,
    CLASSIFICA,
    GAME_OVER
};

struct Particella {
    Vector2 pos{};
    Vector2 vel{};
    float vita = 0.0f;
    float vitaMax = 1.0f;
    float raggio = 3.0f;
    Color colore = WHITE;
};

struct TestoFluttuante {
    Vector2 pos{};
    Vector2 vel{};
    float vita = 0.0f;
    float vitaMax = 1.0f;
    float fontSize = 20.0f;
    std::string testo;
    Color colore = WHITE;
};

struct RaggioSparo {
    Vector2 da{};
    Vector2 a{};
    float vita = 0.0f;
    float vitaMax = 0.14f;
    Color colore = WHITE;
};

struct RisorseGUI {
    Font fontTitle{};
    Font fontUI{};
    Font fontMono{};
    bool customUI = false;
    bool customMono = false;
    bool customTitle = false;

    // Suoni (opzionali: se il file manca, non suona e non crasha)
    Sound sndSparo{};
    Sound sndErrore{};
    Sound sndMorso{};
    Sound sndPerfetta{};
    Sound sndPowerup{};
    bool hasSndSparo = false;
    bool hasSndErrore = false;
    bool hasSndMorso = false;
    bool hasSndPerfetta = false;
    bool hasSndPowerup = false;
};

struct StatoUI {
    Schermata schermata = Schermata::MENU;
    bool chiudiApp = false;

    ConfigPartita config;
    bool estremo = false;
    int menuPos = 0;

    // Caricamento
    float caricaElapsed = 0.0f;
    float caricaDurata = 3.5f;
    std::string consiglioCorrente;

    // Gioco + effetti visivi
    StatoGioco gioco;
    std::vector<Particella> particelle;
    std::vector<TestoFluttuante> testiFluttuanti;
    std::vector<RaggioSparo> raggi;
    float shakeTimer = 0.0f;
    float shakeIntensita = 0.0f;
    float flashTimer = 0.0f;
    Color flashColore = RED;
    float recoilPlayer = 0.0f;
    float hitZombie = 0.0f;

    // Classifica
    std::vector<RecordClassifica> classificaCache;

    // Game Over
    GameStats ultimeStats;
    bool eRecord = false;
    bool recordSalvato = false;
    int posizioneSalvata = 0;
    std::string nomeInput;

    // Tempo globale animazioni UI
    float tempoGlobale = 0.0f;

    bool audioAttivo = true;
};

RisorseGUI caricaRisorseGUI();
void rilasciaRisorseGUI(RisorseGUI& r);

void avviaCaricamento(StatoUI& ui);
void aggiornaGUI(StatoUI& ui, const RisorseGUI& r, float dt);
void disegnaGUI(const StatoUI& ui, const RisorseGUI& r);

#endif // GUI_HPP