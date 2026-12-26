#ifndef GIOCO_HPP
#define GIOCO_HPP

#include "listaparole.hpp"
#include "utility.hpp"

#include <cstddef>
#include <string>
#include <unordered_set>
#include <vector>

enum class TipoParola {
    NORMALE,
    CONGELA,
    CURA,
    ORO
};

enum class FeedbackTipo {
    NESSUNO,
    INFO,
    SUCCESSO,
    ERRORE,
    FREEZE,
    CURA,
    ORO
};

enum class EventoVisivoTipo {
    COLPO_CORRETTO,
    ERRORE,
    MORSO,
    PAROLA_PERFETTA,
    PAROLA_ERRATA,
    FREEZE,
    CURA,
    ORO
};

struct EventoVisivo {
    EventoVisivoTipo tipo = EventoVisivoTipo::COLPO_CORRETTO;
    std::string testo; // es. "+24 pt" o "-3 pt"
};

struct StatoGioco {
    ConfigPartita config;
    bool estremo = false;

    int lv = 1;
    int score = 0;
    int errorCount = 0;
    int comboLv = 0;
    int maxCombo = 0;
    bool combo = false;
    int paroleCompletate = 0;
    int parolePerfette = 0;
    int tastiCorretti = 0;
    int tastiErrati = 0;

    int viteMax = 5;
    int vite = 5;
    double timeLeft = 120.0;
    double freezeLeft = 0.0;
    double elapsedSec = 0.0;

    DifficoltaParola diffEffettiva = DifficoltaParola::FACILE;
    ParolaInfo infoParola;
    bool usaRandom = false;
    TipoParola tipoParola = TipoParola::NORMALE;

    double zombieMaxTime = 10.0;
    double zombieTimer = 10.0;
    double zombieVisualRatio = 1.0; // interpolata per animazione fluida

    std::vector<int> statoChar; // 0 = non digitato, 1 = corretto, 2 = errato
    size_t idx = 0;
    int erroriParola = 0;

    bool terminata = false;
    bool vittoria = false;
    std::string motivoFine;

    std::string ultimoFeedback;
    FeedbackTipo feedbackTipo = FeedbackTipo::NESSUNO;
    double feedbackTimer = 0.0;

    double animTime = 0.0;

    std::unordered_set<std::string> paroleUsate;
    std::vector<EventoVisivo> eventi; // svuotato dalla GUI ogni frame
};

constexpr int LIVELLO_MAX_ARCADE_NORMALE = 90;
constexpr int LIVELLO_MAX_ARCADE_ESTREMO = 99;
constexpr int LIVELLO_MAX_ARCADE = LIVELLO_MAX_ARCADE_ESTREMO;
constexpr double DURATA_CONGELAMENTO = 5.0;

void iniziaPartita(StatoGioco& s, const ConfigPartita& config, bool estremo = false);
void aggiornaPartita(StatoGioco& s, double dt);
void gestisciCaratterePartita(StatoGioco& s, char ch);
void gestisciBackspacePartita(StatoGioco& s);
void interrompiPartita(StatoGioco& s);
GameStats costruisciStats(const StatoGioco& s);

#endif // GIOCO_HPP