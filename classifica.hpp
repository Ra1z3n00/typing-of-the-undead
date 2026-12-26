#ifndef CLASSIFICA_HPP
#define CLASSIFICA_HPP

#include <cstddef>
#include <string>
#include <vector>

constexpr size_t MAX_RECORD_CLASSIFICA = 10;

struct RecordClassifica {
    std::string nome;
    int punteggio = 0;
    double wpm = 0.0;
    double precisione = 0.0;
    int livello = 1;
    std::string modalita;
    std::string data;
};

std::string dataOggi();
std::vector<RecordClassifica> caricaClassifica(const std::string& percorso = "classifica.csv");
bool eDaRecord(int punteggio, const std::string& percorso = "classifica.csv");
int aggiungiRecord(const RecordClassifica& nuovo, const std::string& percorso = "classifica.csv");

#endif // CLASSIFICA_HPP
