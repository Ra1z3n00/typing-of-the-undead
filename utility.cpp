#include "utility.hpp"

#include <algorithm>
#include <chrono>
#include <cstdio>
#include <random>

namespace {
    std::mt19937 g_rng;
    bool g_rng_inizializzato = false;
}

std::string nomeDifficolta(DifficoltaParola d) {
    switch (d) {
        case DifficoltaParola::FACILE:    return "FACILE";
        case DifficoltaParola::MEDIO:     return "MEDIO";
        case DifficoltaParola::DIFFICILE: return "DIFFICILE";
        case DifficoltaParola::ESTREMO:   return "ESTREMO";
    }
    return "FACILE";
}

std::string nomeModalita(ModalitaGioco m) {
    switch (m) {
        case ModalitaGioco::ARCADE:      return "ARCADE";
        case ModalitaGioco::SOPRAVVENZA: return "SOPRAVVENZA";
        case ModalitaGioco::PERFETTA:    return "PERFETTA";
    }
    return "ARCADE";
}

std::string descrizioneModalita(ModalitaGioco m) {
    switch (m) {
        case ModalitaGioco::ARCADE:
            return "5 vite, 120s iniziali, obiettivo livello 99";
        case ModalitaGioco::SOPRAVVENZA:
            return "3 vite, 90s iniziali, senza limite di livello";
        case ModalitaGioco::PERFETTA:
            return "1 vita, 120s iniziali, un solo errore termina la partita";
    }
    return "";
}

std::string formattaTempo(int secondi) {
    if (secondi < 0) secondi = 0;
    int hh = secondi / 3600;
    int mm = (secondi % 3600) / 60;
    int ss = secondi % 60;
    char buf[32];
    std::snprintf(buf, sizeof(buf), "%02d:%02d:%02d", hh, mm, ss);
    return std::string(buf);
}

std::string trim(const std::string& s) {
    size_t start = 0;
    while (start < s.size() && (s[start] == ' ' || s[start] == '\t' || s[start] == '\r' || s[start] == '\n')) {
        start++;
    }
    size_t end = s.size();
    while (end > start && (s[end - 1] == ' ' || s[end - 1] == '\t' || s[end - 1] == '\r' || s[end - 1] == '\n')) {
        end--;
    }
    return s.substr(start, end - start);
}

void random_init() {
    std::random_device rd;
    auto now = static_cast<unsigned int>(
        std::chrono::steady_clock::now().time_since_epoch().count()
    );
    std::seed_seq seed{rd(), now, rd()};
    g_rng.seed(seed);
    g_rng_inizializzato = true;
}

int randomGen(int n_min, int n_max) {
    if (!g_rng_inizializzato) {
        random_init();
    }
    if (n_min > n_max) std::swap(n_min, n_max);
    std::uniform_int_distribution<int> dist(n_min, n_max);
    return dist(g_rng);
}

std::string generaParole(int lunghezza) {
    static const std::string alfabeto =
        "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
    std::string res;
    res.reserve(static_cast<size_t>(lunghezza));
    for (int i = 0; i < lunghezza; ++i) {
        res.push_back(alfabeto[static_cast<size_t>(randomGen(0, static_cast<int>(alfabeto.size()) - 1))]);
    }
    return res;
}