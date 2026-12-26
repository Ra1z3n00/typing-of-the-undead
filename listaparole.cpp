#include "listaparole.hpp"

#include <algorithm>
#include <cctype>
#include <fstream>
#include <vector>

namespace {
    struct VoceBilingue {
        std::string ita;
        std::string eng;
        std::string tipo; // "parola" o "frase"
    };

    std::vector<VoceBilingue> g_parole;
    std::vector<VoceBilingue> g_frasi;
    bool g_caricato = false;

    std::string pulisciRigaCSV(std::string riga) {
        // Rimuove eventuale BOM UTF-8 (EF BB BF) presente all'inizio del file
        if (riga.size() >= 3 &&
            static_cast<unsigned char>(riga[0]) == 0xEF &&
            static_cast<unsigned char>(riga[1]) == 0xBB &&
            static_cast<unsigned char>(riga[2]) == 0xBF) {
            riga.erase(0, 3);
        }
        if (!riga.empty() && riga.back() == '\r') {
            riga.pop_back();
        }
        return trim(riga);
    }

    // Divide una riga CSV in 2 colonne: italiana e inglese
    // Supporta sia ';' sia ',' come separatore
    bool dividiDueColonne(const std::string& riga, std::string& outIta, std::string& outEng) {
        std::string r = pulisciRigaCSV(riga);
        if (r.empty()) return false;

        size_t sep = r.find(';');
        if (sep == std::string::npos) {
            sep = r.find(',');
        }

        if (sep == std::string::npos) {
            // Se c'e' una sola colonna, la usiamo per entrambe le lingue
            outIta = trim(r);
            outEng = outIta;
            return !outIta.empty();
        }

        outIta = trim(r.substr(0, sep));
        outEng = trim(r.substr(sep + 1));

        // Se una delle due colonne e' vuota, ripiega sull'altra
        if (outIta.empty() && !outEng.empty()) outIta = outEng;
        if (outEng.empty() && !outIta.empty()) outEng = outIta;

        return !outIta.empty();
    }

    bool eIntestazione(const std::string& c1, const std::string& c2) {
        auto toLower = [](std::string s) {
            std::transform(s.begin(), s.end(), s.begin(),
                           [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
            return s;
        };
        std::string l1 = toLower(c1);
        std::string l2 = toLower(c2);
        return (l1 == "it" || l1 == "ita" || l1 == "italiano" || l1 == "parola" || l1 == "frase" || l1 == "testo_ita" || l1 == "testo_eng") &&
               (l2 == "en" || l2 == "eng" || l2 == "inglese"  || l2 == "word"   || l2 == "sentence" || l2 == "testo_eng" || l2 == "testo_ita");
    }

    bool caricaFileSingolo(const std::string& percorso,
                           const std::string& tipo,
                           std::vector<VoceBilingue>& dest) {
        std::ifstream file(percorso);
        if (!file.is_open()) return false;

        std::string riga;
        bool primaRiga = true;
        while (std::getline(file, riga)) {
            std::string ita, eng;
            if (!dividiDueColonne(riga, ita, eng)) continue;

            if (primaRiga) {
                primaRiga = false;
                if (eIntestazione(ita, eng)) continue;
            }

            dest.push_back({ ita, eng, tipo });
        }
        return !dest.empty();
    }

    void assicuraCaricamento() {
        if (!g_caricato) {
            caricaDatabaseTesti("parole.csv", "frasi.csv");
        }
    }

    const std::string& testoPerLingua(const VoceBilingue& v, LinguaTesto lingua) {
        return (lingua == LinguaTesto::INGLESE) ? v.eng : v.ita;
    }
}

bool caricaDatabaseTesti(const std::string& fileParole, const std::string& fileFrasi) {
    g_parole.clear();
    g_frasi.clear();

    bool okParole = caricaFileSingolo(fileParole, "parola", g_parole);
    bool okFrasi  = caricaFileSingolo(fileFrasi,  "frase",  g_frasi);

    g_caricato = true;
    return okParole || okFrasi;
}

ParolaInfo pescaParola(size_t minLen,
                       size_t maxLen,
                       std::unordered_set<std::string>& usate,
                       const std::string& tipoFiltro,
                       LinguaTesto lingua) {
    assicuraCaricamento();

    const std::vector<VoceBilingue>* pool = (tipoFiltro == "frase") ? &g_frasi : &g_parole;
    if (pool->empty()) pool = (tipoFiltro == "frase") ? &g_parole : &g_frasi;
    if (pool->empty()) return { (lingua == LinguaTesto::INGLESE) ? "zombie" : "zombi", "custom", "parola" };

    // 1. Filtra per lunghezza e non usata
    std::vector<const VoceBilingue*> candidati;
    for (const auto& item : *pool) {
        const std::string& t = testoPerLingua(item, lingua);
        size_t len = t.size();
        if (len >= minLen && len <= maxLen && usate.find(t) == usate.end()) {
            candidati.push_back(&item);
        }
    }

    // 2. Fallback: ignora 'usate'
    if (candidati.empty()) {
        for (const auto& item : *pool) {
            size_t len = testoPerLingua(item, lingua).size();
            if (len >= minLen && len <= maxLen) {
                candidati.push_back(&item);
            }
        }
    }

    // 3. Fallback: tutto il pool
    if (candidati.empty()) {
        for (const auto& item : *pool) {
            candidati.push_back(&item);
        }
    }

    int idx = randomGen(0, static_cast<int>(candidati.size()) - 1);
    const VoceBilingue& scelta = *candidati[static_cast<size_t>(idx)];
    const std::string& testoScelto = testoPerLingua(scelta, lingua);

    usate.insert(testoScelto);
    return { testoScelto, "custom", scelta.tipo };
}