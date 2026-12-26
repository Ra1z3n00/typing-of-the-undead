#include "local.hpp"

const char* translator(TestoID id, LinguaTesto lingua) {
    const bool eng = (lingua == LinguaTesto::INGLESE);

    switch (id) {
        // Menu principale
        case TestoID::MENU_NUOVA_PARTITA:       return eng ? "NEW GAME"             : "NUOVA PARTITA";
        case TestoID::MENU_DIFFICOLTA:          return eng ? "DIFFICULTY: "         : "DIFFICOLTA: ";
        case TestoID::MENU_MODALITA:            return eng ? "MODE: "               : "MODALITA: ";
        case TestoID::MENU_ESTREMO:             return eng ? "EXTREME (LV 90-99): " : "ESTREMO (LV 90-99): ";
        case TestoID::MENU_CLASSIFICA:          return eng ? "LEADERBOARD (TOP 10)" : "CLASSIFICA (TOP 10)";
        case TestoID::MENU_SUONI:               return eng ? "SOUND: "              : "SUONI: ";
        case TestoID::MENU_LINGUA:              return eng ? "LANGUAGE: "           : "LINGUA: ";
        case TestoID::MENU_GUIDA:               return eng ? "GUIDE"                : "GUIDA";
        case TestoID::MENU_DEBUG:               return eng ? "DEBUG: "              : "DEBUG: ";
        case TestoID::MENU_ESCI:                return eng ? "EXIT"                 : "ESCI";

        // Stati toggle
        case TestoID::STATO_ATTIVO:             return eng ? "ON"  : "ATTIVO";
        case TestoID::STATO_SPENTO:             return eng ? "OFF" : "SPENTO";
        case TestoID::STATO_ATTIVI:             return eng ? "ON"  : "ATTIVI";
        case TestoID::STATO_DISATTIVATI:        return eng ? "OFF" : "DISATTIVATI";

        // Descrizioni modalita
        case TestoID::MODE_DESC_ARCADE:
            return eng ? "Arcade: 90 levels (99 with Extreme), 5 lives, 120s starting time."
                       : "Arcade: 90 livelli (99 con Estremo), 5 vite, 120s iniziali.";
        case TestoID::MODE_DESC_SOPRAVVIVENZA:
            return eng ? "Survival: 3 lives, 90s starting time, faster zombies, endless."
                       : "Sopravvivenza: 3 vite, 90s iniziali, zombie piu veloci, infinita.";
        case TestoID::MODE_DESC_PERFETTA:
            return eng ? "Perfect: 1 life only, 120s starting time, 1 error ends the run."
                       : "Perfetta: 1 sola vita, 120s iniziali, basta 1 errore per perdere.";

        // Schermata di caricamento
        case TestoID::LOAD_TITOLO:              return eng ? "PREPARING MATCH" : "PREPARAZIONE PARTITA";
        case TestoID::LOAD_MODALITA:            return eng ? "Mode: "          : "Modalita: ";
        case TestoID::LOAD_DIFFICOLTA:          return eng ? "Difficulty: "    : "Difficolta: ";
        case TestoID::LOAD_ESTREMO:             return eng ? "Extreme: "       : "Estremo: ";

        // HUD di gioco
        case TestoID::HUD_LIVELLO:              return eng ? "LEVEL"     : "LIVELLO";
        case TestoID::HUD_PUNTEGGIO:            return eng ? "SCORE"     : "PUNTEGGIO";
        case TestoID::HUD_VITE:                 return eng ? "LIVES"     : "VITE";
        case TestoID::HUD_TEMPO:                return eng ? "TIME LEFT" : "TEMPO RIMASTO";
        case TestoID::HUD_MODE_ARCADE:          return eng ? "ARCADE"    : "ARCADE";
        case TestoID::HUD_MODE_SOPRAVVIVENZA:   return eng ? "SURVIVAL"  : "SOPRAVVIVENZA";
        case TestoID::HUD_MODE_PERFETTA:        return eng ? "PERFECT"   : "PERFETTA";
        case TestoID::HUD_DIFFICOLTA_FACILE:    return eng ? "EASY"      : "FACILE";
        case TestoID::HUD_DIFFICOLTA_MEDIO:     return eng ? "MEDIUM"    : "MEDIO";
        case TestoID::HUD_DIFFICOLTA_DIFFICILE: return eng ? "HARD"      : "DIFFICILE";
        case TestoID::HUD_DIFFICOLTA_ESTREMO:   return eng ? "EXTREME"   : "ESTREMO";
        case TestoID::HUD_COMBO:                return eng ? "COMBO"     : "COMBO";
        case TestoID::HUD_ERRORI:               return eng ? "ERRORS"    : "ERRORI";
        case TestoID::HUD_COMPLETATE:           return eng ? "CLEARED"   : "COMPLETATE";
        case TestoID::HUD_DISTANZA:             return eng ? "DISTANCE"  : "DISTANZA";
        case TestoID::HUD_CONGELATO:            return eng ? "FROZEN"    : "CONGELATO";
        case TestoID::HUD_FREEZE:               return eng ? "FREEZE"    : "FREEZE";

        // Badge parole speciali
        case TestoID::BADGE_CONGELA:
            return eng ? "[FREEZE] Complete without errors: +5s timer and zombie freeze!"
                       : "[CONGELA] Completa senza errori: +5s freeze tempo e zombie!";
        case TestoID::BADGE_CURA:
            return eng ? "[HEAL] Complete without errors: +1 life!"
                       : "[CURA] Completa senza errori: +1 vita!";
        case TestoID::BADGE_ORO:
            return eng ? "[GOLD] Complete without errors: 2x point bonus!"
                       : "[ORO] Completa senza errori: bonus punti x2!";

        // Consigli caricamento
        case TestoID::HINT_1:
            return eng ? "HINT: [FREEZE] stops time and the zombie for 5s if flawless."
                       : "CONSIGLIO: [CONGELA] ferma tempo e zombie per 5s se perfetta.";
        case TestoID::HINT_2:
            return eng ? "HINT: [HEAL] +1 life if completed without errors."
                       : "CONSIGLIO: [CURA] +1 vita se completata senza errori.";
        case TestoID::HINT_3:
            return eng ? "HINT: [GOLD] doubles the point bonus if flawless."
                       : "CONSIGLIO: [ORO] raddoppia il bonus punti se perfetta.";
        case TestoID::HINT_4:
            return eng ? "HINT: no Backspace, every mistake moves the zombie forward."
                       : "CONSIGLIO: niente Backspace, ogni errore ti fa avanzare.";
        case TestoID::HINT_5:
            return eng ? "HINT: flawless words and sentences grant combo and +time."
                       : "CONSIGLIO: parole e frasi perfette danno combo e +tempo.";
        case TestoID::HINT_6:
            return eng ? "HINT: with EXTREME enabled, levels 90-99 use random words."
                       : "CONSIGLIO: con ESTREMO attivo i livelli 90-99 usano parole random.";
        case TestoID::HINT_7:
            return eng ? "HINT: press ESC to end the current match."
                       : "CONSIGLIO: premi ESC per terminare la partita in corso.";

        // Classifica
        case TestoID::LB_TITOLO:                return eng ? "TOP 10 LEADERBOARD" : "CLASSIFICA TOP 10";
        case TestoID::LB_VUOTA_1:
            return eng ? "No records saved yet."
                       : "Nessun record salvato ancora.";
        case TestoID::LB_VUOTA_2:
            return eng ? "Complete a match to enter the Top 10!"
                       : "Completa una partita per entrare nella Top 10!";
        case TestoID::LB_COL_GIOCATORE:         return eng ? "PLAYER" : "GIOCATORE";
        case TestoID::LB_COL_PUNTI:             return eng ? "SCORE"  : "PUNTI";
        case TestoID::LB_COL_PREC:              return eng ? "ACC%"   : "PREC%";
        case TestoID::LB_COL_LIV:               return eng ? "LVL"    : "LIV";
        case TestoID::LB_COL_MODALITA:          return eng ? "MODE"   : "MODALITA";
        case TestoID::LB_COL_DATA:              return eng ? "DATE"   : "DATA";
        case TestoID::LB_ANONIMO:               return eng ? "Anonymous" : "Anonimo";

        // Guida
        case TestoID::GUIDE_TITOLO:             return eng ? "GAME GUIDE" : "GUIDA AL GIOCO";
        case TestoID::GUIDE_SEC_OBIETTIVO:      return eng ? "OBJECTIVE & CONTROLS" : "OBIETTIVO & COMANDI";
        case TestoID::GUIDE_OBJ_1:
            return eng ? "Type the words and sentences before the zombie reaches you or time runs out."
                       : "Digita le parole e le frasi prima che lo zombie ti raggiunga o scada il tempo.";
        case TestoID::GUIDE_OBJ_2:
            return eng ? "ESC: immediately end the current match."
                       : "ESC: termina subito la partita in corso.";
        case TestoID::GUIDE_OBJ_3:
            return eng ? "Alt + Enter: toggle fullscreen."
                       : "Alt + Invio: attiva / disattiva schermo intero.";

        case TestoID::GUIDE_SEC_MODALITA:       return eng ? "GAME MODES" : "MODALITA DI GIOCO";
        case TestoID::GUIDE_MOD_1:
            return eng ? "Arcade: 90 levels (99 with Extreme enabled), 5 lives, 120s starting time."
                       : "Arcade: 90 livelli (99 con Estremo attivo), 5 vite, 120s iniziali.";
        case TestoID::GUIDE_MOD_2:
            return eng ? "Survival: 3 lives, 90s starting time, faster zombies, endless."
                       : "Sopravvivenza: 3 vite, 90s iniziali, zombie piu veloci, infinita.";
        case TestoID::GUIDE_MOD_3:
            return eng ? "Perfect: 1 life only, 120s starting time, 1 error ends the run."
                       : "Perfetta: 1 sola vita, 120s iniziali, basta 1 errore per perdere.";
        case TestoID::GUIDE_MOD_4:
            return eng ? "Extreme (lv 90-99): random character sequences."
                       : "Estremo (lv 90-99): sequenze casuali di caratteri.";

        case TestoID::GUIDE_SEC_SPECIALI:       return eng ? "SPECIAL WORDS (FROM LEVEL 2)" : "PAROLE SPECIALI (DAL LIVELLO 2)";
        case TestoID::GUIDE_SPEC_1:
            return eng ? "[FREEZE] (cyan): if flawless, stops timer and zombie for 5s."
                       : "[CONGELA] (azzurro): se perfetta, ferma tempo e zombie per 5s.";
        case TestoID::GUIDE_SPEC_2:
            return eng ? "[HEAL] (green): if flawless and below max lives, +1 life."
                       : "[CURA] (verde): se perfetta e non hai vite piene, +1 vita.";
        case TestoID::GUIDE_SPEC_3:
            return eng ? "[GOLD] (yellow): if flawless, doubles the point bonus."
                       : "[ORO] (giallo): se perfetta, raddoppia il bonus punti.";

        case TestoID::GUIDE_SEC_PUNTEGGIO:      return eng ? "SCORING & PENALTIES" : "PUNTEGGIO & PENALITA";
        case TestoID::GUIDE_SCR_1:
            return eng ? "Each correct key awards +1 point."
                       : "Ogni tasto corretto vale +1 punto.";
        case TestoID::GUIDE_SCR_2:
            return eng ? "Flawless word: combo +1, bonus (length x combo) and +length seconds."
                       : "Parola perfetta: combo +1, bonus (lunghezza x combo) e +lunghezza secondi.";
        case TestoID::GUIDE_SCR_3:
            return eng ? "Error: resets combo, moves the zombie forward by 0.7s and deducts pts/time:"
                       : "Errore: azzera combo, fa avanzare lo zombie di 0.7s e toglie punti/tempo:";
        case TestoID::GUIDE_SCR_4:
            return eng ? "  Easy: -3 pts / -2s    |   Medium: -6 pts / -4s"
                       : "  Facile: -3 pt / -2s   |   Medio: -6 pt / -4s";
        case TestoID::GUIDE_SCR_5:
            return eng ? "  Hard: -9 pts / -6s    |   Extreme: -15 pts / -8s"
                       : "  Difficile: -9 pt / -6s |   Estremo: -15 pt / -8s";
        case TestoID::GUIDE_SCR_6:
            return eng ? "Bite (zombie reached you): -1 life and combo reset."
                       : "Morso (zombie arrivato): -1 vita e reset della combo.";

        // Game Over / Vittoria
        case TestoID::GO_VITTORIA:              return eng ? "VICTORY!" : "VITTORIA!";
        case TestoID::GO_GAME_OVER:             return eng ? "GAME OVER" : "GAME OVER";
        case TestoID::GO_DEBUG_TAG:
            return eng ? "  [DEBUG - record disabled]"
                       : "  [DEBUG - record disabilitato]";
        case TestoID::GO_STAT_PUNTEGGIO:        return eng ? "Final score"     : "Punteggio finale";
        case TestoID::GO_STAT_LIVELLO:          return eng ? "Level reached"   : "Livello raggiunto";
        case TestoID::GO_STAT_PAROLE:           return eng ? "Words completed" : "Parole completate";
        case TestoID::GO_STAT_COMBO:            return eng ? "Max combo"       : "Combo massima";
        case TestoID::GO_STAT_VELOCITA:         return eng ? "Average speed"   : "Velocita media";
        case TestoID::GO_STAT_PRECISIONE:       return eng ? "Accuracy"        : "Precisione";
        case TestoID::GO_STAT_SOPRAVVIVENZA:    return eng ? "Survival time"   : "Sopravvivenza";
        case TestoID::GO_NUOVO_RECORD:
            return eng ? "NEW TOP 10 RECORD! Enter your name:"
                       : "NUOVO RECORD TOP 10! Inserisci il tuo nome:";
        case TestoID::GO_SALVATO_PREFIX:
            return eng ? "Saved to leaderboard at #"
                       : "Salvato in classifica al #";

        // Pulsanti
        case TestoID::BTN_INDIETRO:             return eng ? "BACK"         : "INDIETRO";
        case TestoID::BTN_SALVA_RECORD:         return eng ? "SAVE RECORD"  : "SALVA RECORD";
        case TestoID::BTN_TORNA_MENU:           return eng ? "BACK TO MENU" : "TORNA AL MENU";

        // Feedback e motivi fine partita (gioco.cpp)
        case TestoID::GAME_FB_PERFETTA:         return eng ? "PERFECT! +"   : "PERFETTA! +";
        case TestoID::GAME_FB_FREEZE_TAG:       return eng ? "  [FREEZE +5s]" : "  [FREEZE +5s]";
        case TestoID::GAME_FB_CURA_TAG:         return eng ? "  [+1 LIFE]"    : "  [+1 VITA]";
        case TestoID::GAME_FB_ORO_TAG:          return eng ? "  [BONUS x2]"   : "  [BONUS x2]";
        case TestoID::GAME_EV_FREEZE:           return eng ? "FREEZE +5s!"    : "FREEZE +5s!";
        case TestoID::GAME_EV_CURA:             return eng ? "+1 LIFE!"       : "+1 VITA!";
        case TestoID::GAME_EV_ORO:              return eng ? "GOLD x2!"       : "ORO x2!";
        case TestoID::GAME_TIPO_FRASE:          return eng ? "Sentence"       : "Frase";
        case TestoID::GAME_TIPO_PAROLA:         return eng ? "Word"           : "Parola";
        case TestoID::GAME_FB_ERRATA_SUFFIX:
            return eng ? " cleared with errors (no bonus)"
                       : " superata con errori (nessun bonus)";
        case TestoID::GAME_EV_NO_BONUS:         return eng ? "No bonus"       : "Nessun bonus";
        case TestoID::GAME_MOTIVO_VITTORIA_1:
            return eng ? "Victory! All "
                       : "Vittoria! Tutti i ";
        case TestoID::GAME_MOTIVO_VITTORIA_2:
            return eng ? " levels completed!"
                       : " livelli completati!";
        case TestoID::GAME_MOTIVO_TEMPO:        return eng ? "Time's up!"     : "Tempo scaduto!";
        case TestoID::GAME_FB_MORSO:
            return eng ? "BITE! A zombie reached you (-1 life)"
                       : "MORSO! Uno zombie ti ha raggiunto (-1 vita)";
        case TestoID::GAME_EV_MORSO:            return eng ? "-1 LIFE!"       : "-1 VITA!";
        case TestoID::GAME_MOTIVO_VITE:
            return eng ? "Out of lives: the zombies reached you!"
                       : "Vite esaurite: gli zombie ti hanno raggiunto!";
        case TestoID::GAME_FB_ERRORE_PREFIX:    return eng ? "Error! -"       : "Errore! -";
        case TestoID::GAME_MOTIVO_PERFETTA:
            return eng ? "Fatal error (Perfect mode)!"
                       : "Errore fatale (modalita Perfetta)!";
        case TestoID::GAME_FB_BACKSPACE:
            return eng ? "Backspace disabled: keep moving forward!"
                       : "Backspace disabilitato: devi andare avanti!";
        case TestoID::GAME_MOTIVO_INTERROTTA:   return eng ? "Match aborted"  : "Partita interrotta";
    }
    return "";
}