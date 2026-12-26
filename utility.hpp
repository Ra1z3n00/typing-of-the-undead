#ifndef UTILITY_HPP
#define UTILITY_HPP

#include <string>
#include "local.hpp"

enum class DifficoltaParola {
    FACILE = 0,
    MEDIO = 1,
    DIFFICILE = 2,
    ESTREMO = 3
};

enum class ModalitaGioco {
    ARCADE = 0,
    SOPRAVVENZA = 1,
    PERFETTA = 2
};

struct ConfigPartita {
    DifficoltaParola difficoltaIniziale = DifficoltaParola::FACILE;
    ModalitaGioco modalita = ModalitaGioco::ARCADE;
    LinguaTesto lingua = LinguaTesto::ITALIANO;
};

struct GameStats {
    int punteggio_finale = 0;
    int combo_massima = 0;
    int secondi_sopravvissuti = 0;
    int parole_completate = 0;
    int livello_raggiunto = 1;
    int tasti_corretti = 0;
    int tasti_errati = 0;
    double precisione = 0.0;
    double wpm = 0.0;
    bool vittoria = false;
    std::string motivo_fine;
    std::string modalita;
    std::string difficolta;
};

std::string nomeDifficolta(DifficoltaParola d);
std::string nomeModalita(ModalitaGioco m);
std::string descrizioneModalita(ModalitaGioco m);

std::string formattaTempo(int secondi);
std::string trim(const std::string& s);

void random_init();
int randomGen(int n_min, int n_max);
std::string generaParole(int length);

#endif // UTILITY_HPP
