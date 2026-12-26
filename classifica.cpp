#include "classifica.hpp"
#include "utility.hpp"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <ctime>
#include <fstream>
#include <sstream>

namespace {
    void ordinaETaglia(std::vector<RecordClassifica>& lista) {
        std::sort(lista.begin(), lista.end(), [](const RecordClassifica& a, const RecordClassifica& b) {
            if (a.punteggio != b.punteggio) return a.punteggio > b.punteggio;
            if (a.wpm != b.wpm) return a.wpm > b.wpm;
            return a.precisione > b.precisione;
        });
        if (lista.size() > MAX_RECORD_CLASSIFICA) {
            lista.resize(MAX_RECORD_CLASSIFICA);
        }
    }

    std::string sanitizzaNome(const std::string& nome) {
        std::string pulito;
        for (char c : nome) {
            if (c != ';' && c != ',' && c != '\r' && c != '\n') {
                pulito += c;
            }
        }
        pulito = trim(pulito);
        return pulito.empty() ? "Anonimo" : pulito;
    }

    bool salvaClassifica(const std::vector<RecordClassifica>& lista, const std::string& percorso) {
        std::ofstream file(percorso, std::ios::trunc);
        if (!file.is_open()) return false;

        file << "nome;punteggio;wpm;precisione;livello;modalita;data\n";
        for (const auto& r : lista) {
            file << sanitizzaNome(r.nome) << ";"
                 << r.punteggio << ";"
                 << r.wpm << ";"
                 << r.precisione << ";"
                 << r.livello << ";"
                 << r.modalita << ";"
                 << r.data << "\n";
        }
        return true;
    }
}

std::string dataOggi() {
    std::time_t t = std::time(nullptr);
    std::tm tmBuf{};
#ifdef _WIN32
    localtime_s(&tmBuf, &t);
#else
    localtime_r(&t, &tmBuf);
#endif
    char buf[64];
    std::snprintf(buf, sizeof(buf), "%04d-%02d-%02d", tmBuf.tm_year + 1900, tmBuf.tm_mon + 1, tmBuf.tm_mday);
    return std::string(buf);
}

std::vector<RecordClassifica> caricaClassifica(const std::string& percorso) {
    std::vector<RecordClassifica> lista;
    std::ifstream file(percorso);
    if (!file.is_open()) return lista;

    std::string linea;
    bool prima = true;
    while (std::getline(file, linea)) {
        linea = trim(linea);
        if (linea.empty()) continue;
        if (prima && linea.rfind("nome;", 0) == 0) {
            prima = false;
            continue;
        }
        prima = false;

        std::stringstream ss(linea);
        std::string campo;
        std::vector<std::string> parti;
        while (std::getline(ss, campo, ';')) {
            parti.push_back(campo);
        }
        if (parti.size() < 7) continue;

        try {
            RecordClassifica r;
            r.nome = sanitizzaNome(parti[0]);
            r.punteggio = std::stoi(parti[1]);
            r.wpm = std::stod(parti[2]);
            r.precisione = std::stod(parti[3]);
            r.livello = std::stoi(parti[4]);
            r.modalita = parti[5];
            r.data = parti[6];
            lista.push_back(r);
        } catch (...) {
            // Ignora righe eventualmente corrotte
        }
    }

    ordinaETaglia(lista);
    return lista;
}

bool eDaRecord(int punteggio, const std::string& percorso) {
    if (punteggio <= 0) return false;
    auto lista = caricaClassifica(percorso);
    if (lista.size() < MAX_RECORD_CLASSIFICA) return true;
    return punteggio > lista.back().punteggio;
}

int aggiungiRecord(const RecordClassifica& nuovo, const std::string& percorso) {
    if (nuovo.punteggio <= 0) return 0;

    auto lista = caricaClassifica(percorso);
    RecordClassifica entry = nuovo;
    entry.nome = sanitizzaNome(entry.nome);
    if (entry.data.empty()) entry.data = dataOggi();

    lista.push_back(entry);
    ordinaETaglia(lista);
    salvaClassifica(lista, percorso);

    for (size_t i = 0; i < lista.size(); ++i) {
        if (lista[i].nome == entry.nome &&
            lista[i].punteggio == entry.punteggio &&
            lista[i].livello == entry.livello &&
            lista[i].data == entry.data && std::abs(lista[i].wpm - entry.wpm) < 1e-6) {
            return static_cast<int>(i) + 1;
        }
    }
    return 0;
}
