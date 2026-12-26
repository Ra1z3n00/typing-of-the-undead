#ifndef LISTAPAROLE_HPP
#define LISTAPAROLE_HPP

#include "utility.hpp"
#include <cstddef>
#include <string>
#include <unordered_set>

struct ParolaInfo {
    std::string testo;      // il testo effettivo da digitare nella lingua scelta
    std::string difficolta; // mantenuto per compatibilita
    std::string tipo;       // "parola" o "frase"
};

// Carica i due file CSV (colonna 1: italiano, colonna 2: inglese)
bool caricaDatabaseTesti(const std::string& fileParole = "parole.csv",
                         const std::string& fileFrasi  = "frasi.csv");

// Pesca una parola o frase nella lingua scelta
ParolaInfo pescaParola(size_t minLen,
                       size_t maxLen,
                       std::unordered_set<std::string>& usate,
                       const std::string& tipoFiltro = "parola",
                       LinguaTesto lingua = LinguaTesto::ITALIANO);

#endif // LISTAPAROLE_HPP