#include "gioco.hpp"
#include "local.hpp"

#include <algorithm>
#include <cmath>
#include <cstdio>

namespace {
    constexpr double TEMPO_INIZIALE_ARCADE      = 120.0;
    constexpr double TEMPO_INIZIALE_SOPRAVVENZA = 90.0;
    constexpr double TEMPO_INIZIALE_PERFETTA    = 120.0;

    constexpr int VITE_ARCADE      = 5;
    constexpr int VITE_SOPRAVVENZA = 3;
    constexpr int VITE_PERFETTA    = 1;

    int livelloMaxArcade(const StatoGioco& s) {
        return s.estremo ? LIVELLO_MAX_ARCADE_ESTREMO : LIVELLO_MAX_ARCADE_NORMALE;
    }

    DifficoltaParola calcolaDifficoltaEffettiva(int lv, DifficoltaParola iniziale, bool estremo) {
        DifficoltaParola naturale;
        if (lv <= 29)                 naturale = DifficoltaParola::FACILE;
        else if (lv <= 59)            naturale = DifficoltaParola::MEDIO;
        else if (!estremo || lv < 90) naturale = DifficoltaParola::DIFFICILE;
        else                          naturale = DifficoltaParola::ESTREMO;

        return static_cast<DifficoltaParola>(
            std::max(static_cast<int>(iniziale), static_cast<int>(naturale))
        );
    }

    double calcolaTempoZombie(size_t len, DifficoltaParola diff, int lv, ModalitaGioco mod) {
        double secPerChar = 1.65;
        double minimo = 6.0;
        switch (diff) {
            case DifficoltaParola::FACILE:    secPerChar = 1.65; minimo = 6.5; break;
            case DifficoltaParola::MEDIO:     secPerChar = 1.30; minimo = 5.5; break;
            case DifficoltaParola::DIFFICILE: secPerChar = 1.05; minimo = 6.0; break;
            case DifficoltaParola::ESTREMO:   secPerChar = 0.95; minimo = 8.0; break;
        }
        if (mod == ModalitaGioco::SOPRAVVENZA) {
            secPerChar *= 0.90;
        }
        double scalaLivello = std::max(0.55, 1.0 - (lv - 1) * 0.008);
        return std::max(minimo, static_cast<double>(len) * secPerChar * scalaLivello);
    }

    int penalitaErrore(DifficoltaParola diff, double& penalitaTempo) {
        switch (diff) {
            case DifficoltaParola::FACILE:    penalitaTempo = 2.0; return 3;
            case DifficoltaParola::MEDIO:     penalitaTempo = 4.0; return 6;
            case DifficoltaParola::DIFFICILE: penalitaTempo = 6.0; return 9;
            case DifficoltaParola::ESTREMO:   penalitaTempo = 8.0; return 15;
        }
        penalitaTempo = 2.0;
        return 3;
    }

    void preparaProssimaParola(StatoGioco& s) {
        s.diffEffettiva = calcolaDifficoltaEffettiva(s.lv, s.config.difficoltaIniziale, s.estremo);

        size_t minLen = 3, maxLen = 6;
        s.usaRandom = false;
        std::string tipoFiltro = "parola";
        int rollTipo = randomGen(1, 100);

        switch (s.diffEffettiva) {
            case DifficoltaParola::FACILE:
                if (rollTipo <= 20) {
                    minLen = 10; maxLen = 25;
                    tipoFiltro = "frase";
                } else {
                    minLen = 3; maxLen = 7;
                    tipoFiltro = "parola";
                }
                break;
            case DifficoltaParola::MEDIO:
                if (rollTipo <= 40) {
                    minLen = 15; maxLen = 38;
                    tipoFiltro = "frase";
                } else {
                    minLen = 6; maxLen = 11;
                    tipoFiltro = "parola";
                }
                break;
            case DifficoltaParola::DIFFICILE:
                if (rollTipo <= 60) {
                    minLen = 20; maxLen = 60;
                    tipoFiltro = "frase";
                } else {
                    minLen = 10; maxLen = 40;
                    tipoFiltro = "parola";
                }
                break;
            case DifficoltaParola::ESTREMO:
                s.usaRandom = true;
                break;
        }

        if (s.usaRandom) {
            s.infoParola = {generaParole(randomGen(15, 28)), "casuale", "parola"};
        } else {
            s.infoParola = pescaParola(minLen, maxLen, s.paroleUsate, tipoFiltro, s.config.lingua);
        }

        s.tipoParola = TipoParola::NORMALE;
        if (s.lv >= 2) {
            int roll = randomGen(1, 100);
            if (s.vite < s.viteMax && roll <= 10) {
                s.tipoParola = TipoParola::CURA;
            } else if (roll <= 22) {
                s.tipoParola = TipoParola::CONGELA;
            } else if (roll <= 32) {
                s.tipoParola = TipoParola::ORO;
            }
        }

        s.zombieMaxTime = calcolaTempoZombie(s.infoParola.testo.size(), s.diffEffettiva, s.lv, s.config.modalita);
        s.zombieTimer = s.zombieMaxTime;
        s.zombieVisualRatio = 1.0;

        s.statoChar.assign(s.infoParola.testo.size(), 0);
        s.idx = 0;
        s.erroriParola = 0;
    }

    void completaParola(StatoGioco& s) {
        const LinguaTesto lingua = s.config.lingua;
        int len = static_cast<int>(s.infoParola.testo.size());

        if (s.erroriParola == 0) {
            s.parolePerfette++;
            s.combo = true;
            s.comboLv++;
            s.maxCombo = std::max(s.maxCombo, s.comboLv);

            int bonus = len * s.comboLv;
            if (s.tipoParola == TipoParola::ORO) bonus *= 2;
            s.score += bonus;
            s.timeLeft += static_cast<double>(len);

            s.ultimoFeedback = std::string(translator(TestoID::GAME_FB_PERFETTA, lingua)) +
                               std::to_string(bonus) + " pt, +" + std::to_string(len) + "s";
            s.feedbackTipo = FeedbackTipo::SUCCESSO;

            s.eventi.push_back({EventoVisivoTipo::PAROLA_PERFETTA, "+" + std::to_string(bonus) + " pt  +" + std::to_string(len) + "s"});

            if (s.tipoParola == TipoParola::CONGELA) {
                s.freezeLeft += DURATA_CONGELAMENTO;
                s.ultimoFeedback += translator(TestoID::GAME_FB_FREEZE_TAG, lingua);
                s.feedbackTipo = FeedbackTipo::FREEZE;
                s.eventi.push_back({EventoVisivoTipo::FREEZE, translator(TestoID::GAME_EV_FREEZE, lingua)});
            } else if (s.tipoParola == TipoParola::CURA && s.vite < s.viteMax) {
                s.vite++;
                s.ultimoFeedback += translator(TestoID::GAME_FB_CURA_TAG, lingua);
                s.feedbackTipo = FeedbackTipo::CURA;
                s.eventi.push_back({EventoVisivoTipo::CURA, translator(TestoID::GAME_EV_CURA, lingua)});
            } else if (s.tipoParola == TipoParola::ORO) {
                s.ultimoFeedback += translator(TestoID::GAME_FB_ORO_TAG, lingua);
                s.feedbackTipo = FeedbackTipo::ORO;
                s.eventi.push_back({EventoVisivoTipo::ORO, translator(TestoID::GAME_EV_ORO, lingua)});
            }
        } else {
            s.ultimoFeedback = translator(s.infoParola.tipo == "frase" ? TestoID::GAME_TIPO_FRASE : TestoID::GAME_TIPO_PAROLA, lingua);
            s.ultimoFeedback += translator(TestoID::GAME_FB_ERRATA_SUFFIX, lingua);
            s.feedbackTipo = FeedbackTipo::INFO;
            s.eventi.push_back({EventoVisivoTipo::PAROLA_ERRATA, translator(TestoID::GAME_EV_NO_BONUS, lingua)});
        }
        s.feedbackTimer = 1.8;

        s.paroleCompletate++;
        s.lv++;
        int maxLv = livelloMaxArcade(s);
        if (s.config.modalita == ModalitaGioco::ARCADE && s.lv > maxLv) {
            s.vittoria = true;
            s.terminata = true;
            s.motivoFine = std::string(translator(TestoID::GAME_MOTIVO_VITTORIA_1, lingua)) +
                           std::to_string(maxLv) +
                           translator(TestoID::GAME_MOTIVO_VITTORIA_2, lingua);
            return;
        }

        preparaProssimaParola(s);
    }
}

void iniziaPartita(StatoGioco& s, const ConfigPartita& config, bool estremo) {
    s = StatoGioco{};
    s.config = config;
    s.estremo = estremo;

    s.viteMax = VITE_ARCADE;
    s.timeLeft = TEMPO_INIZIALE_ARCADE;
    if (config.modalita == ModalitaGioco::SOPRAVVENZA) {
        s.viteMax = VITE_SOPRAVVENZA;
        s.timeLeft = TEMPO_INIZIALE_SOPRAVVENZA;
    } else if (config.modalita == ModalitaGioco::PERFETTA) {
        s.viteMax = VITE_PERFETTA;
        s.timeLeft = TEMPO_INIZIALE_PERFETTA;
    }
    s.vite = s.viteMax;

    preparaProssimaParola(s);
}

void aggiornaPartita(StatoGioco& s, double dt) {
    if (s.terminata) return;

    const LinguaTesto lingua = s.config.lingua;
    s.elapsedSec += dt;

    if (s.feedbackTimer > 0.0) {
        s.feedbackTimer = std::max(0.0, s.feedbackTimer - dt);
        if (s.feedbackTimer == 0.0) {
            s.ultimoFeedback.clear();
            s.feedbackTipo = FeedbackTipo::NESSUNO;
        }
    }

    if (s.freezeLeft > 0.0) {
        s.freezeLeft = std::max(0.0, s.freezeLeft - dt);
    } else {
        s.timeLeft -= dt;
        s.zombieTimer -= dt;
        s.animTime += dt;
    }

    // Interpolazione fluida della posizione visiva dello zombie
    double targetRatio = (s.zombieMaxTime > 0.0) ? std::clamp(s.zombieTimer / s.zombieMaxTime, 0.0, 1.0) : 0.0;
    double alpha = 1.0 - std::exp(-12.0 * dt);
    s.zombieVisualRatio += (targetRatio - s.zombieVisualRatio) * alpha;

    if (s.timeLeft <= 0.0) {
        s.timeLeft = 0.0;
        s.terminata = true;
        s.motivoFine = translator(TestoID::GAME_MOTIVO_TEMPO, lingua);
        return;
    }

    if (s.zombieTimer <= 0.0) {
        s.vite--;
        s.combo = false;
        s.comboLv = 0;
        s.errorCount++;
        s.ultimoFeedback = translator(TestoID::GAME_FB_MORSO, lingua);
        s.feedbackTipo = FeedbackTipo::ERRORE;
        s.feedbackTimer = 2.0;
        s.eventi.push_back({EventoVisivoTipo::MORSO, translator(TestoID::GAME_EV_MORSO, lingua)});

        if (s.vite <= 0) {
            s.vite = 0;
            s.terminata = true;
            s.motivoFine = translator(TestoID::GAME_MOTIVO_VITE, lingua);
        } else {
            preparaProssimaParola(s);
        }
    }
}

void gestisciCaratterePartita(StatoGioco& s, char ch) {
    if (s.terminata) return;
    if (ch == '\b' || ch == 8 || ch == 127) return;
    if (ch < 32 || ch > 126) return;
    if (s.idx >= s.infoParola.testo.size()) return;

    // Ignora uno spazio accidentale prima del primo carattere
    if (ch == ' ' && s.idx == 0) return;

    const LinguaTesto lingua = s.config.lingua;
    const std::string& target = s.infoParola.testo;
    if (ch == target[s.idx]) {
        s.statoChar[s.idx] = 1;
        s.tastiCorretti++;
        s.score += 1;
        s.idx++;
        s.eventi.push_back({EventoVisivoTipo::COLPO_CORRETTO, ""});
    } else {
        s.statoChar[s.idx] = 2;
        s.tastiErrati++;
        s.errorCount++;
        s.erroriParola++;
        s.combo = false;
        s.comboLv = 0;

        double penTempo = 0.0;
        int penPunti = penalitaErrore(s.diffEffettiva, penTempo);
        s.score = std::max(0, s.score - penPunti);
        s.timeLeft = std::max(0.0, s.timeLeft - penTempo);
        s.zombieTimer -= 0.7;

        char msg[96];
        std::snprintf(msg, sizeof(msg), "%s%d pt, -%.0fs",
                      translator(TestoID::GAME_FB_ERRORE_PREFIX, lingua), penPunti, penTempo);
        s.ultimoFeedback = msg;
        s.feedbackTipo = FeedbackTipo::ERRORE;
        s.feedbackTimer = 1.4;

        char pop[64];
        std::snprintf(pop, sizeof(pop), "-%d pt  -%.0fs", penPunti, penTempo);
        s.eventi.push_back({EventoVisivoTipo::ERRORE, pop});

        if (s.config.modalita == ModalitaGioco::PERFETTA) {
            s.vite = 0;
            s.terminata = true;
            s.motivoFine = translator(TestoID::GAME_MOTIVO_PERFETTA, lingua);
            return;
        }
        if (s.timeLeft <= 0.0) {
            s.timeLeft = 0.0;
            s.terminata = true;
            s.motivoFine = translator(TestoID::GAME_MOTIVO_TEMPO, lingua);
            return;
        }
        s.idx++;
    }

    if (s.idx == target.size()) {
        completaParola(s);
    }
}

void gestisciBackspacePartita(StatoGioco& s) {
    if (s.terminata) return;
    if (s.feedbackTimer <= 0.0) {
        s.ultimoFeedback = translator(TestoID::GAME_FB_BACKSPACE, s.config.lingua);
        s.feedbackTipo = FeedbackTipo::INFO;
        s.feedbackTimer = 0.9;
    }
}

void interrompiPartita(StatoGioco& s) {
    if (s.terminata) return;
    s.terminata = true;
    s.vittoria = false;
    s.motivoFine = translator(TestoID::GAME_MOTIVO_INTERROTTA, s.config.lingua);
}

GameStats costruisciStats(const StatoGioco& s) {
    int totTasti = s.tastiCorretti + s.tastiErrati;
    double precisione = (totTasti > 0) ? (100.0 * s.tastiCorretti / totTasti) : 0.0;
    double wpm = (s.elapsedSec >= 1.0)
        ? (static_cast<double>(s.tastiCorretti) / 5.0) / (s.elapsedSec / 60.0)
        : 0.0;

    GameStats stats;
    stats.punteggio_finale = s.score;
    stats.combo_massima = s.maxCombo;
    stats.secondi_sopravvissuti = static_cast<int>(s.elapsedSec);
    stats.parole_completate = s.paroleCompletate;
    stats.livello_raggiunto = std::min(s.lv, (s.config.modalita == ModalitaGioco::ARCADE) ? livelloMaxArcade(s) : s.lv);
    stats.tasti_corretti = s.tastiCorretti;
    stats.tasti_errati = s.tastiErrati;
    stats.precisione = precisione;
    stats.wpm = wpm;
    stats.vittoria = s.vittoria;
    stats.motivo_fine = s.motivoFine;
    stats.modalita = nomeModalita(s.config.modalita);
    stats.difficolta = nomeDifficolta(s.config.difficoltaIniziale);
    return stats;
}