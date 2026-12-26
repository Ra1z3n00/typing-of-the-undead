#include "gui.hpp"
#include "listaparole.hpp"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <filesystem>

// Flag globale di compilazione:
//   1 -> compila e mostra il tasto DEBUG nel menu iniziale
//   0 -> esclude completamente il tasto e la logica debug dalla compilazione
// Si puo anche sovrascrivere da riga di comando con -DABILITA_DEBUG=0 / -DABILITA_DEBUG=1
#ifndef ABILITA_DEBUG
#define ABILITA_DEBUG 0
#endif

namespace {
    // Palette moderna dark arcade
    constexpr Color BG_TOP        = { 11,  15,  26, 255 };
    constexpr Color BG_BOTTOM     = { 22,  30,  48, 255 };
    constexpr Color CARD_BG       = { 20,  27,  42, 232 };
    constexpr Color CARD_BG_ALT   = { 28,  37,  56, 240 };
    constexpr Color CARD_BORDER   = { 58,  74, 106, 255 };
    constexpr Color TEXT_MAIN     = { 236, 242, 252, 255 };
    constexpr Color TEXT_MUTED    = { 148, 163, 184, 255 };
    constexpr Color TEXT_DIM      = { 100, 116, 139, 255 };

    constexpr Color COL_GREEN     = {  74, 222, 128, 255 };
    constexpr Color COL_GREEN_DK  = {  22, 101,  52, 255 };
    constexpr Color COL_RED       = { 248, 113, 113, 255 };
    constexpr Color COL_RED_DEEP  = { 185,  28,  28, 255 };
    constexpr Color COL_CYAN      = {  56, 189, 248, 255 };
    constexpr Color COL_YELLOW    = { 250, 204,  21, 255 };
    constexpr Color COL_ORANGE    = { 251, 146,  60, 255 };
    constexpr Color COL_PURPLE    = { 192, 132, 252, 255 };

    constexpr float DURATA_CARICAMENTO_SEC = 25.0f;
    constexpr float HUD_Y = 20.0f;
    constexpr float HUD_H = 118.0f;

    bool g_mostraGuida = false;

    constexpr float INTERVALLO_CONSIGLIO_SEC  = 6.5f; // tempo totale per consiglio
    constexpr float DURATA_FADE_CONSIGLIO_SEC = 1.9f; // durata fade-in e fade-out

    int g_indiceConsiglio = 0;
    float g_consiglioTimer = 0.0f;

#if ABILITA_DEBUG
    constexpr int IDX_ESTREMO    = 3;
    constexpr int IDX_CLASSIFICA = 4;
    constexpr int IDX_AUDIO      = 5;
    constexpr int IDX_LINGUA     = 6;
    constexpr int IDX_GUIDA      = 7;
    constexpr int IDX_DEBUG      = 8;
    constexpr int IDX_ESCI       = 9;
    constexpr int NUM_VOCI_MENU  = 10;
    constexpr double DEBUG_TIME_VAL = 9999.0;

    bool g_debugAttivo = false;

    void applicaDebugPreStep(StatoGioco& s) {
        if (!g_debugAttivo) return;
        s.vite = std::max(s.viteMax, 10);
        s.timeLeft = DEBUG_TIME_VAL;
    }

    void applicaDebugPostStep(StatoGioco& s) {
        if (!g_debugAttivo) return;
        s.vite = s.viteMax;
        s.timeLeft = DEBUG_TIME_VAL;
    }
#else
    constexpr int IDX_ESTREMO    = 3;
    constexpr int IDX_CLASSIFICA = 4;
    constexpr int IDX_AUDIO      = 5;
    constexpr int IDX_LINGUA     = 6;
    constexpr int IDX_GUIDA      = 7;
    constexpr int IDX_ESCI       = 8;
    constexpr int NUM_VOCI_MENU  = 9;
#endif

    constexpr TestoID g_consigli[] = {
        TestoID::HINT_1,
        TestoID::HINT_2,
        TestoID::HINT_3,
        TestoID::HINT_4,
        TestoID::HINT_5,
        TestoID::HINT_6,
        TestoID::HINT_7,
    };
    constexpr int NUM_CONSIGLI = static_cast<int>(sizeof(g_consigli) / sizeof(g_consigli[0]));

    std::string toUpperAscii(std::string s) {
        for (char& c : s) {
            if (c >= 'a' && c <= 'z') c = static_cast<char>(c - 'a' + 'A');
        }
        return s;
    }

    std::string difficoltaLoc(DifficoltaParola d, LinguaTesto lingua) {
        switch (d) {
            case DifficoltaParola::FACILE:    return translator(TestoID::HUD_DIFFICOLTA_FACILE, lingua);
            case DifficoltaParola::MEDIO:     return translator(TestoID::HUD_DIFFICOLTA_MEDIO, lingua);
            case DifficoltaParola::DIFFICILE: return translator(TestoID::HUD_DIFFICOLTA_DIFFICILE, lingua);
            case DifficoltaParola::ESTREMO:   return translator(TestoID::HUD_DIFFICOLTA_ESTREMO, lingua);
        }
        return "";
    }

    std::string modalitaLoc(ModalitaGioco m, LinguaTesto lingua) {
        switch (m) {
            case ModalitaGioco::ARCADE:      return translator(TestoID::HUD_MODE_ARCADE, lingua);
            case ModalitaGioco::SOPRAVVENZA: return translator(TestoID::HUD_MODE_SOPRAVVIVENZA, lingua);
            case ModalitaGioco::PERFETTA:    return translator(TestoID::HUD_MODE_PERFETTA, lingua);
        }
        return "";
    }

    std::string descrizioneModalitaLoc(ModalitaGioco m, LinguaTesto lingua) {
        switch (m) {
            case ModalitaGioco::ARCADE:      return translator(TestoID::MODE_DESC_ARCADE, lingua);
            case ModalitaGioco::SOPRAVVENZA: return translator(TestoID::MODE_DESC_SOPRAVVIVENZA, lingua);
            case ModalitaGioco::PERFETTA:    return translator(TestoID::MODE_DESC_PERFETTA, lingua);
        }
        return "";
    }

    std::string modalitaStrLoc(const std::string& raw, LinguaTesto lingua) {
        std::string u = toUpperAscii(trim(raw));
        if (u == "ARCADE") return translator(TestoID::HUD_MODE_ARCADE, lingua);
        if (u == "SOPRAVVIVENZA" || u == "SOPRAVVENZA" || u == "SURVIVAL") return translator(TestoID::HUD_MODE_SOPRAVVIVENZA, lingua);
        if (u == "PERFETTA" || u == "PERFECT") return translator(TestoID::HUD_MODE_PERFETTA, lingua);
        return raw;
    }

    std::string difficoltaStrLoc(const std::string& raw, LinguaTesto lingua) {
        std::string u = toUpperAscii(trim(raw));
        if (u == "FACILE" || u == "EASY") return translator(TestoID::HUD_DIFFICOLTA_FACILE, lingua);
        if (u == "MEDIO" || u == "MEDIUM") return translator(TestoID::HUD_DIFFICOLTA_MEDIO, lingua);
        if (u == "DIFFICILE" || u == "HARD") return translator(TestoID::HUD_DIFFICOLTA_DIFFICILE, lingua);
        if (u == "ESTREMO" || u == "EXTREME") return translator(TestoID::HUD_DIFFICOLTA_ESTREMO, lingua);
        return raw;
    }

    std::vector<int> costruisciCodepoints() {
        std::vector<int> cps;
        for (int c = 32; c <= 126; ++c) cps.push_back(c);
        for (int c = 160; c <= 255; ++c) cps.push_back(c);
        return cps;
    }

    Font caricaPrimoFontDisponibile(const std::vector<std::string>& percorsi, int baseSize, bool& ok) {
        ok = false;
        auto cps = costruisciCodepoints();
        for (const auto& p : percorsi) {
            std::error_code ec;
            if (std::filesystem::exists(p, ec)) {
                Font f = LoadFontEx(p.c_str(), baseSize, cps.data(), static_cast<int>(cps.size()));
                if (f.texture.id > 0 && f.glyphCount > 0) {
                    SetTextureFilter(f.texture, TEXTURE_FILTER_BILINEAR);
                    ok = true;
                    return f;
                }
            }
        }
        return GetFontDefault();
    }

    Sound caricaPrimoSuonoDisponibile(const std::vector<std::string>& percorsi, bool& ok) {
        ok = false;
        if (!IsAudioDeviceReady()) return Sound{};
        for (const auto& p : percorsi) {
            std::error_code ec;
            if (std::filesystem::exists(p, ec)) {
                Sound s = LoadSound(p.c_str());
                if (s.frameCount > 0) {
                    ok = true;
                    return s;
                }
            }
        }
        return Sound{};
    }

    void riproduciSuono(const Sound& s, bool ok, bool abilitato, float volume = 1.0f, float pitch = 1.0f) {
        if (!abilitato || !ok || !IsAudioDeviceReady()) return;
        SetSoundVolume(s, volume);
        SetSoundPitch(s, pitch);
        PlaySound(s);
    }

    float misuraLarghezza(const Font& f, const std::string& testo, float size, float spacing) {
        return MeasureTextEx(f, testo.c_str(), size, spacing).x;
    }

    void disegnaTesto(const Font& f, const std::string& testo, Vector2 pos, float size, float spacing, Color col) {
        DrawTextEx(f, testo.c_str(), pos, size, spacing, col);
    }

    void disegnaTestoCentrato(const Font& f, const std::string& testo, float cx, float y, float size, float spacing, Color col) {
        Vector2 sz = MeasureTextEx(f, testo.c_str(), size, spacing);
        DrawTextEx(f, testo.c_str(), Vector2{cx - sz.x * 0.5f, y}, size, spacing, col);
    }

    void disegnaSfondoGradiente(float w, float h, float t) {
        DrawRectangleGradientV(0, 0, static_cast<int>(w), static_cast<int>(h), BG_TOP, BG_BOTTOM);

        // Sottile griglia prospettica sullo sfondo
        Color gridCol = Fade(COL_CYAN, 0.045f);
        float step = 64.0f;
        float offset = std::fmod(t * 14.0f, step);
        for (float x = -offset; x < w; x += step) {
            DrawLineV(Vector2{x, 0}, Vector2{x, h}, gridCol);
        }
        for (float y = 0; y < h; y += step) {
            DrawLineV(Vector2{0, y}, Vector2{w, y}, gridCol);
        }

        // Bagliore soffuso orizzonte
        DrawCircleGradient(Vector2{w * 0.5f, h * 0.42f}, w * 0.65f, Color{45, 70, 105, 110}, Color{45, 70, 105, 0});
    }

    void disegnaCuore(Vector2 centro, float raggio, bool pieno) {
        Color col = pieno ? COL_RED : Color{60, 72, 94, 180};
        float r = raggio * 0.52f;
        DrawCircleV(Vector2{centro.x - r * 0.85f, centro.y - r * 0.4f}, r, col);
        DrawCircleV(Vector2{centro.x + r * 0.85f, centro.y - r * 0.4f}, r, col);
        Vector2 p1 = { centro.x - r * 1.72f, centro.y - r * 0.05f };
        Vector2 p2 = { centro.x + r * 1.72f, centro.y - r * 0.05f };
        Vector2 p3 = { centro.x, centro.y + r * 1.9f };
        DrawTriangle(p1, p3, p2, col);
        if (pieno) {
            DrawCircleV(Vector2{centro.x - r * 1.0f, centro.y - r * 0.65f}, r * 0.28f, Fade(WHITE, 0.45f));
        }
    }

    void disegnaGiocatore(Vector2 piedi, float scala, float tempo, float recoil, bool sparando) {
        float bob = std::sin(tempo * 3.5f) * 2.5f * scala;
        float x = piedi.x - recoil * 12.0f * scala;
        float y = piedi.y;

        // Ombra a terra
        DrawEllipse(static_cast<int>(x), static_cast<int>(y + 4 * scala), 28 * scala, 7 * scala, Fade(BLACK, 0.45f));

        // Gambe
        float passo = std::sin(tempo * 2.2f) * 2.0f * scala;
        DrawLineEx(Vector2{x - 7 * scala, y - 34 * scala + bob}, Vector2{x - 12 * scala - passo, y}, 7 * scala, Color{34, 197, 94, 255});
        DrawLineEx(Vector2{x + 7 * scala, y - 34 * scala + bob}, Vector2{x + 12 * scala + passo, y}, 7 * scala, Color{22, 163, 74, 255});

        // Torso
        Rectangle torso = { x - 16 * scala, y - 78 * scala + bob, 32 * scala, 46 * scala };
        DrawRectangleRounded(torso, 0.35f, 8, Color{22, 163, 74, 255});
        DrawRectangleRoundedLinesEx(torso, 0.35f, 8, 2.0f * scala, COL_GREEN);

        // Testa e visore
        Vector2 testa = { x, y - 96 * scala + bob };
        DrawCircleV(testa, 16 * scala, COL_GREEN);
        DrawCircleLinesV(testa, 16 * scala, Color{187, 247, 208, 255});
        DrawRectangleRounded(Rectangle{testa.x + 2 * scala, testa.y - 6 * scala, 14 * scala, 8 * scala}, 0.5f, 6, Color{14, 165, 233, 255});

        // Braccio + arma
        float braccioY = y - 64 * scala + bob;
        float puntaX = x + 44 * scala - recoil * 6.0f * scala;
        DrawLineEx(Vector2{x + 8 * scala, braccioY}, Vector2{x + 28 * scala, braccioY - 2 * scala}, 7 * scala, Color{74, 222, 128, 255});
        DrawRectangleRounded(Rectangle{x + 22 * scala, braccioY - 8 * scala, 24 * scala, 11 * scala}, 0.25f, 4, Color{203, 213, 225, 255});
        DrawRectangle(static_cast<int>(x + 40 * scala), static_cast<int>(braccioY - 6 * scala), static_cast<int>(7 * scala), static_cast<int>(5 * scala), COL_CYAN);

        if (sparando) {
            DrawCircleV(Vector2{puntaX + 6 * scala, braccioY - 3 * scala}, 11 * scala, Fade(COL_CYAN, 0.7f));
            DrawCircleV(Vector2{puntaX + 6 * scala, braccioY - 3 * scala}, 5 * scala, WHITE);
        }
    }

    void disegnaZombie(Vector2 piedi, float scala, float tempo, float ratio, bool congelato, float hitFlash) {
        float x = piedi.x;
        float y = piedi.y;
        float animSpeed = congelato ? 0.0f : (ratio < 0.25f ? 9.5f : 5.5f);
        float passo = congelato ? 0.0f : std::sin(tempo * animSpeed);
        float sway = congelato ? 0.0f : std::sin(tempo * animSpeed * 0.5f) * 4.0f * scala;

        Color colBase = congelato ? COL_CYAN
                      : (ratio < 0.25f) ? COL_RED
                      : (ratio < 0.55f) ? COL_ORANGE
                                        : Color{134, 239, 172, 255};
        Color colScuro = congelato ? Color{14, 116, 144, 255}
                       : (ratio < 0.25f) ? COL_RED_DEEP
                       : (ratio < 0.55f) ? Color{180, 83, 9, 255}
                                         : Color{21, 128, 61, 255};

        if (hitFlash > 0.0f) {
            colBase = Color{
                static_cast<unsigned char>(std::min(255.0f, colBase.r + 180.0f * hitFlash)),
                static_cast<unsigned char>(std::min(255.0f, colBase.g + 180.0f * hitFlash)),
                static_cast<unsigned char>(std::min(255.0f, colBase.b + 180.0f * hitFlash)),
                255
            };
        }

        // Aura congelamento
        if (congelato) {
            DrawCircleGradient(Vector2{x, y - 54.0f * scala}, 66.0f * scala, Color{255, 80, 80, 100}, Color{255, 80, 80, 0});
            DrawRing(Vector2{x, y - 54 * scala}, 46 * scala, 51 * scala,
                     tempo * 35.0f, tempo * 35.0f + 260.0f, 36, Fade(COL_CYAN, 0.55f));
        }

        // Ombra
        DrawEllipse(static_cast<int>(x), static_cast<int>(y + 4 * scala), 30 * scala, 7 * scala, Fade(BLACK, 0.45f));

        // Gambe
        DrawLineEx(Vector2{x - 7 * scala, y - 34 * scala}, Vector2{x - 10 * scala + passo * 9 * scala, y}, 7 * scala, colScuro);
        DrawLineEx(Vector2{x + 7 * scala, y - 34 * scala}, Vector2{x + 10 * scala - passo * 9 * scala, y}, 7 * scala, colScuro);

        // Torso inclinato verso il giocatore
        Rectangle torso = { x - 18 * scala + sway * 0.4f, y - 80 * scala, 36 * scala, 48 * scala };
        DrawRectangleRounded(torso, 0.3f, 8, colScuro);
        DrawRectangleRoundedLinesEx(torso, 0.3f, 8, 2.0f * scala, colBase);

        // Braccia protese a sinistra
        float armBob = congelato ? 0.0f : std::sin(tempo * animSpeed + 1.0f) * 5.0f * scala;
        DrawLineEx(Vector2{x - 12 * scala, y - 66 * scala}, Vector2{x - 42 * scala, y - 60 * scala + armBob}, 7 * scala, colBase);
        DrawLineEx(Vector2{x - 10 * scala, y - 58 * scala}, Vector2{x - 38 * scala, y - 50 * scala - armBob}, 6 * scala, colScuro);

        // Testa rettangolare-arrotondata stile arcade
        Rectangle testa = { x - 21 * scala + sway * 0.6f, y - 114 * scala, 42 * scala, 34 * scala };
        DrawRectangleRounded(testa, 0.35f, 8, colBase);
        DrawRectangleRoundedLinesEx(testa, 0.35f, 8, 2.0f * scala, Fade(WHITE, 0.35f));

        // Occhi espressivi
        float occhioY = testa.y + 13 * scala;
        Color colOcchio = congelato ? WHITE : (ratio < 0.25f ? COL_YELLOW : Color{15, 23, 42, 255});
        if (congelato) {
            // Occhi congelati '*'
            DrawCircleV(Vector2{testa.x + 12 * scala, occhioY}, 4.5f * scala, WHITE);
            DrawCircleV(Vector2{testa.x + 26 * scala, occhioY}, 4.5f * scala, WHITE);
        } else {
            DrawCircleV(Vector2{testa.x + 11 * scala, occhioY}, 4.0f * scala, colOcchio);
            DrawCircleV(Vector2{testa.x + 25 * scala, occhioY}, 4.0f * scala, colOcchio);
            if (ratio < 0.25f) {
                DrawLineEx(Vector2{testa.x + 6 * scala, occhioY - 7 * scala}, Vector2{testa.x + 16 * scala, occhioY - 3 * scala}, 2.2f * scala, Color{15, 23, 42, 255});
                DrawLineEx(Vector2{testa.x + 30 * scala, occhioY - 7 * scala}, Vector2{testa.x + 20 * scala, occhioY - 3 * scala}, 2.2f * scala, Color{15, 23, 42, 255});
            }
        }
        // Bocca
        DrawRectangleRounded(Rectangle{testa.x + 10 * scala, testa.y + 23 * scala, 18 * scala, 5 * scala}, 0.5f, 4, Color{15, 23, 42, 255});
    }

    void spawnaParticelle(std::vector<Particella>& lista, Vector2 origine, int n, Color col, float velMin, float velMax, float rMax) {
        for (int i = 0; i < n; ++i) {
            float ang = static_cast<float>(randomGen(0, 359)) * DEG2RAD;
            float spd = velMin + (velMax - velMin) * (static_cast<float>(randomGen(0, 1000)) / 1000.0f);
            Particella p;
            p.pos = origine;
            p.vel = { std::cos(ang) * spd, std::sin(ang) * spd };
            p.vitaMax = 0.28f + 0.42f * (static_cast<float>(randomGen(0, 1000)) / 1000.0f);
            p.vita = p.vitaMax;
            p.raggio = 2.0f + (rMax - 2.0f) * (static_cast<float>(randomGen(0, 1000)) / 1000.0f);
            p.colore = col;
            lista.push_back(p);
        }
    }

    void spawnaTesto(std::vector<TestoFluttuante>& lista, Vector2 pos, const std::string& testo, Color col, float size) {
        TestoFluttuante t;
        t.pos = pos;
        t.vel = { 0.0f, -40.0f };
        t.vitaMax = 2.55f; // 1.15f
        t.vita = t.vitaMax;
        t.fontSize = size;
        t.testo = testo;
        t.colore = col;
        lista.push_back(t);
    }

    DifficoltaParola ruotaDifficolta(DifficoltaParola d, int step) {
        return static_cast<DifficoltaParola>((static_cast<int>(d) + step + 4) % 4);
    }

    ModalitaGioco ruotaModalita(ModalitaGioco m, int step) {
        return static_cast<ModalitaGioco>((static_cast<int>(m) + step + 3) % 3);
    }

    // Calcola geometria condivisa della corsia tra update (particelle) e draw
    void calcolaPosizioniCorsia(float w, float h, Rectangle& cardCorsia, float& floorY, float& playerX, float& zombieMinX, float& zombieMaxX, float& scala) {
        float padX = std::clamp(w * 0.06f, 36.0f, 96.0f);
        float cardY = std::max(std::clamp(h * 0.21f, 130.0f, 170.0f), HUD_Y + HUD_H + 14.0f);
        float cardH = std::clamp(h * 0.30f, 185.0f, 240.0f);
        cardCorsia = { padX, cardY, w - padX * 2.0f, cardH };
        floorY = cardCorsia.y + cardCorsia.height - 46.0f;
        scala = std::clamp(cardCorsia.height / 215.0f, 0.80f, 1.15f);
        playerX = cardCorsia.x + 88.0f * scala;
        zombieMinX = playerX + 68.0f * scala;
        zombieMaxX = cardCorsia.x + cardCorsia.width - 88.0f * scala;
        if (zombieMaxX < zombieMinX) zombieMaxX = zombieMinX;
    }

    void processaEventiVisivi(StatoUI& ui, const RisorseGUI& r) {
        float w = static_cast<float>(GetScreenWidth());
        float h = static_cast<float>(GetScreenHeight());
        Rectangle cardCorsia;
        float floorY, playerX, zombieMinX, zombieMaxX, scala;
        calcolaPosizioniCorsia(w, h, cardCorsia, floorY, playerX, zombieMinX, zombieMaxX, scala);

        float ratio = static_cast<float>(ui.gioco.zombieVisualRatio);
        float zx = zombieMinX + (zombieMaxX - zombieMinX) * ratio;
        Vector2 muzzle = { playerX + 50.0f * scala, floorY - 66.0f * scala };
        Vector2 zombieCentro = { zx, floorY - 66.0f * scala };

        for (const auto& ev : ui.gioco.eventi) {
            switch (ev.tipo) {
                case EventoVisivoTipo::COLPO_CORRETTO: {
                    float pitchVar = 0.94f + static_cast<float>(randomGen(0, 12)) * 0.01f;
                    riproduciSuono(r.sndSparo, r.hasSndSparo, ui.audioAttivo, 0.55f, pitchVar);
                    ui.recoilPlayer = 1.0f;
                    ui.hitZombie = 0.55f;
                    ui.raggi.push_back({ muzzle, zombieCentro, 0.12f, 0.12f, COL_CYAN });
                    spawnaParticelle(ui.particelle, zombieCentro, 7, COL_GREEN, 70.0f, 210.0f, 4.5f);
                    break;
                }
                case EventoVisivoTipo::ERRORE:
                    riproduciSuono(r.sndErrore, r.hasSndErrore, ui.audioAttivo, 0.65f, 1.0f);
                    ui.shakeTimer = 0.22f;
                    ui.shakeIntensita = 7.0f;
                    ui.flashTimer = 0.20f;
                    ui.flashColore = COL_RED;
                    spawnaTesto(ui.testiFluttuanti, Vector2{zombieCentro.x, zombieCentro.y - 50.0f * scala}, ev.testo, COL_RED, 32.0f);
                    break;
                case EventoVisivoTipo::MORSO:
                    riproduciSuono(r.sndMorso, r.hasSndMorso, ui.audioAttivo, 0.85f, 1.0f);
                    ui.shakeTimer = 0.42f;
                    ui.shakeIntensita = 14.0f;
                    ui.flashTimer = 0.36f;
                    ui.flashColore = COL_RED_DEEP;
                    spawnaParticelle(ui.particelle, Vector2{playerX, floorY - 60.0f * scala}, 24, COL_RED, 90.0f, 280.0f, 6.0f);
                    spawnaTesto(ui.testiFluttuanti, Vector2{playerX, floorY - 125.0f * scala}, ev.testo, COL_RED, 36.0f);
                    break;
                case EventoVisivoTipo::PAROLA_PERFETTA:
                    riproduciSuono(r.sndPerfetta, r.hasSndPerfetta, ui.audioAttivo, 0.70f, 1.0f);
                    ui.hitZombie = 1.0f;
                    spawnaParticelle(ui.particelle, zombieCentro, 26, COL_GREEN, 100.0f, 320.0f, 6.0f);
                    spawnaTesto(ui.testiFluttuanti, Vector2{zombieCentro.x, zombieCentro.y - 50.0f * scala}, ev.testo, COL_GREEN, 32.0f);
                    break;
                case EventoVisivoTipo::PAROLA_ERRATA:
                    spawnaParticelle(ui.particelle, zombieCentro, 12, TEXT_MUTED, 50.0f, 150.0f, 4.0f);
                    break;
                case EventoVisivoTipo::FREEZE:
                    riproduciSuono(r.sndPowerup, r.hasSndPowerup, ui.audioAttivo, 0.80f, 1.08f);
                    ui.flashTimer = 0.25f;
                    ui.flashColore = COL_CYAN;
                    spawnaParticelle(ui.particelle, zombieCentro, 28, COL_CYAN, 80.0f, 260.0f, 5.5f);
                    spawnaTesto(ui.testiFluttuanti, Vector2{w * 0.5f, cardCorsia.y + 40.0f}, ev.testo, COL_CYAN, 38.0f);
                    break;
                case EventoVisivoTipo::CURA:
                    riproduciSuono(r.sndPowerup, r.hasSndPowerup, ui.audioAttivo, 0.80f, 1.00f);
                    ui.flashTimer = 0.22f;
                    ui.flashColore = COL_GREEN;
                    spawnaParticelle(ui.particelle, Vector2{playerX, floorY - 65.0f * scala}, 22, COL_GREEN, 60.0f, 210.0f, 5.5f);
                    spawnaTesto(ui.testiFluttuanti, Vector2{playerX, floorY - 135.0f * scala}, ev.testo, COL_GREEN, 36.0f);
                    break;
                case EventoVisivoTipo::ORO:
                    riproduciSuono(r.sndPowerup, r.hasSndPowerup, ui.audioAttivo, 0.80f, 1.18f);
                    ui.flashTimer = 0.22f;
                    ui.flashColore = COL_YELLOW;
                    spawnaParticelle(ui.particelle, zombieCentro, 30, COL_YELLOW, 90.0f, 300.0f, 6.0f);
                    spawnaTesto(ui.testiFluttuanti, Vector2{w * 0.5f, cardCorsia.y + 40.0f}, ev.testo, COL_YELLOW, 38.0f);
                    break;
            }
        }
        ui.gioco.eventi.clear();
    }

    void aggiornaParticelle(StatoUI& ui, float dt) {
        for (auto& p : ui.particelle) {
            p.pos.x += p.vel.x * dt;
            p.pos.y += p.vel.y * dt;
            p.vel.y += 280.0f * dt;
            p.vita -= dt;
        }
        ui.particelle.erase(
            std::remove_if(ui.particelle.begin(), ui.particelle.end(), [](const Particella& p) { return p.vita <= 0.0f; }),
            ui.particelle.end()
        );

        for (auto& t : ui.testiFluttuanti) {
            t.pos.x += t.vel.x * dt;
            t.pos.y += t.vel.y * dt;
            t.vita -= dt;
        }
        ui.testiFluttuanti.erase(
            std::remove_if(ui.testiFluttuanti.begin(), ui.testiFluttuanti.end(), [](const TestoFluttuante& t) { return t.vita <= 0.0f; }),
            ui.testiFluttuanti.end()
        );

        for (auto& r : ui.raggi) {
            r.vita -= dt;
        }
        ui.raggi.erase(
            std::remove_if(ui.raggi.begin(), ui.raggi.end(), [](const RaggioSparo& r) { return r.vita <= 0.0f; }),
            ui.raggi.end()
        );

        ui.shakeTimer = std::max(0.0f, ui.shakeTimer - dt);
        ui.flashTimer = std::max(0.0f, ui.flashTimer - dt);
        ui.recoilPlayer = std::max(0.0f, ui.recoilPlayer - dt * 7.5f);
        ui.hitZombie = std::max(0.0f, ui.hitZombie - dt * 6.0f);
    }

    void passaAGameOver(StatoUI& ui) {
        ui.ultimeStats = costruisciStats(ui.gioco);
#if ABILITA_DEBUG
        ui.eRecord = g_debugAttivo ? false : eDaRecord(ui.ultimeStats.punteggio_finale);
#else
        ui.eRecord = eDaRecord(ui.ultimeStats.punteggio_finale);
#endif
        ui.recordSalvato = false;
        ui.posizioneSalvata = 0;
        ui.nomeInput.clear();
        ui.schermata = Schermata::GAME_OVER;
    }

    // Calcola i rettangoli delle voci menu (condivisi tra update e draw)
    std::vector<Rectangle> rettangoliMenu(float w, float h) {
        float itemW = std::clamp(w * 0.44f, 440.0f, 560.0f);
#if ABILITA_DEBUG
        float itemH = 48.0f;
        float gap = 10.0f;
        float startY = std::max(185.0f, h * 0.255f);
        if (h < 680.0f) {
            itemH = 35.0f;
            gap = 5.0f;
            startY = 148.0f;
        } else if (h < 760.0f) {
            itemH = 40.0f;
            gap = 7.0f;
            startY = std::max(165.0f, h * 0.235f);
        } else if (h < 860.0f) {
            itemH = 44.0f;
            gap = 8.0f;
            startY = std::max(180.0f, h * 0.25f);
        }
#else
        float itemH = 50.0f;
        float gap = 10.0f;
        float startY = std::max(188.0f, h * 0.265f);
        if (h < 680.0f) {
            itemH = 38.0f;
            gap = 6.0f;
            startY = 152.0f;
        } else if (h < 760.0f) {
            itemH = 43.0f;
            gap = 8.0f;
            startY = std::max(172.0f, h * 0.255f);
        }
#endif
        float x = (w - itemW) * 0.5f;
        std::vector<Rectangle> recs;
        recs.reserve(NUM_VOCI_MENU);
        for (int i = 0; i < NUM_VOCI_MENU; ++i) {
            recs.push_back({ x, startY + i * (itemH + gap), itemW, itemH });
        }
        return recs;
    }

    // Divide il testo in righe rispettando gli spazi per evitare overflow della card
    struct SegmentoRiga {
        size_t start;
        size_t end; // escluso
    };

    std::vector<SegmentoRiga> spezzaRighe(const std::string& testo, const Font& f, float fontSize, float spacing, float maxW) {
        std::vector<SegmentoRiga> righe;
        if (testo.empty()) {
            righe.push_back({0, 0});
            return righe;
        }
        size_t pos = 0;
        while (pos < testo.size()) {
            if (misuraLarghezza(f, testo.substr(pos), fontSize, spacing) <= maxW) {
                righe.push_back({pos, testo.size()});
                break;
            }
            size_t fine = pos;
            size_t ultimoSpazio = std::string::npos;
            while (fine < testo.size()) {
                std::string pezzo = testo.substr(pos, fine - pos + 1);
                if (misuraLarghezza(f, pezzo, fontSize, spacing) > maxW) break;
                if (testo[fine] == ' ') ultimoSpazio = fine;
                fine++;
            }
            if (fine == pos) fine = pos + 1;
            if (ultimoSpazio != std::string::npos && ultimoSpazio > pos) {
                righe.push_back({pos, ultimoSpazio + 1});
                pos = ultimoSpazio + 1;
            } else {
                righe.push_back({pos, fine});
                pos = fine;
            }
        }
        return righe;
    }

    // ================= SCHERMATE DRAW =================

    void disegnaMenu(const StatoUI& ui, const RisorseGUI& r, float w, float h) {
        const LinguaTesto lingua = ui.config.lingua;
        float cx = w * 0.5f;
        float topY = std::max((h < 680.0f) ? 14.0f : 20.0f, h * 0.03f);
        const std::string titolo = "TYPING OF THE UNDEAD";
        float titleSz = std::clamp(w * 0.095f, 56.0f, 130.0f);
        float titleSpacing = 2.0f;

        // Scala automaticamente se supera la larghezza dello schermo
        float tw = misuraLarghezza(r.fontTitle, titolo, titleSz, titleSpacing);
        float maxTw = w - 60.0f;
        if (tw > maxTw && tw > 0.0f) {
            titleSz *= (maxTw / tw);
        }

        // Ombra + titolo
        disegnaTestoCentrato(r.fontTitle, titolo, cx + 4.0f, topY + 5.0f, titleSz, titleSpacing, Fade(BLACK, 0.78f));
        disegnaTestoCentrato(r.fontTitle, titolo, cx, topY, titleSz, titleSpacing, COL_GREEN);

        auto recs = rettangoliMenu(w, h);
        const std::vector<std::string> voci = {
            translator(TestoID::MENU_NUOVA_PARTITA, lingua),
            std::string(translator(TestoID::MENU_DIFFICOLTA, lingua)) + difficoltaLoc(ui.config.difficoltaIniziale, lingua),
            std::string(translator(TestoID::MENU_MODALITA, lingua)) + modalitaLoc(ui.config.modalita, lingua),
            std::string(translator(TestoID::MENU_ESTREMO, lingua)) + translator(ui.estremo ? TestoID::STATO_ATTIVO : TestoID::STATO_SPENTO, lingua),
            translator(TestoID::MENU_CLASSIFICA, lingua),
            std::string(translator(TestoID::MENU_SUONI, lingua)) + translator(ui.audioAttivo ? TestoID::STATO_ATTIVI : TestoID::STATO_DISATTIVATI, lingua),
            std::string(translator(TestoID::MENU_LINGUA, lingua)) + nomeLingua(lingua),
            translator(TestoID::MENU_GUIDA, lingua),
#if ABILITA_DEBUG
            std::string(translator(TestoID::MENU_DEBUG, lingua)) + translator(g_debugAttivo ? TestoID::STATO_ATTIVO : TestoID::STATO_SPENTO, lingua),
#endif
            translator(TestoID::MENU_ESCI, lingua)
        };

        for (int i = 0; i < NUM_VOCI_MENU; ++i) {
            bool sel = (i == ui.menuPos);
            Color acc = (i == 0) ? COL_GREEN
                      : (i == IDX_GUIDA) ? COL_YELLOW
                      : (i == IDX_ESCI ? COL_RED : COL_CYAN);
            Color colTxt = sel ? TEXT_MAIN : TEXT_MUTED;
            if (i == IDX_ESTREMO && ui.estremo) {
                acc = COL_PURPLE;
                colTxt = sel ? TEXT_MAIN : COL_PURPLE;
            }
            if (i == IDX_AUDIO) {
                acc = ui.audioAttivo ? COL_GREEN : COL_RED;
                colTxt = sel ? TEXT_MAIN : (ui.audioAttivo ? COL_GREEN : COL_RED);
            }
#if ABILITA_DEBUG
            if (i == IDX_DEBUG && g_debugAttivo) {
                acc = COL_ORANGE;
                colTxt = sel ? COL_YELLOW : COL_ORANGE;
            }
#endif
            Rectangle rc = recs[static_cast<size_t>(i)];

            DrawRectangleRounded(rc, 0.25f, 8, sel ? Fade(acc, 0.20f) : CARD_BG);
            DrawRectangleRoundedLinesEx(rc, 0.25f, 8, sel ? 2.5f : 1.5f, sel ? acc : CARD_BORDER);

            if (sel) {
                float pulse = 3.0f + std::sin(ui.tempoGlobale * 6.0f) * 2.5f;
                DrawCircleV(Vector2{rc.x + 24.0f, rc.y + rc.height * 0.5f}, 5.5f + pulse * 0.25f, acc);
            }

            float fontVoce = std::min(22.0f, rc.height * 0.56f);
            Vector2 sz = MeasureTextEx(r.fontUI, voci[static_cast<size_t>(i)].c_str(), fontVoce, 1.0f);
            DrawTextEx(r.fontUI, voci[static_cast<size_t>(i)].c_str(),
                       Vector2{cx - sz.x * 0.5f, rc.y + (rc.height - sz.y) * 0.5f},
                       fontVoce, 1.0f, colTxt);
        }

        // Descrizione modalita in basso
        std::string descTxt = descrizioneModalitaLoc(ui.config.modalita, lingua);
        float descSize = 24.0f;
        float descSpacing = 0.5f;
        Vector2 descSz = MeasureTextEx(r.fontUI, descTxt.c_str(), descSize, descSpacing);

#if ABILITA_DEBUG
        float descGap = (h < 680.0f) ? 8.0f : (h < 760.0f ? 12.0f : 18.0f);
#else
        float descGap = (h < 680.0f) ? 10.0f : (h < 760.0f ? 14.0f : 20.0f);
#endif
        float descY = recs.back().y + recs.back().height + descGap;
        float cardW = std::min(w - 80.0f, std::max(640.0f, descSz.x + 64.0f));
        float cardH = std::max((h < 680.0f) ? 44.0f : 50.0f, descSz.y + ((h < 680.0f) ? 14.0f : 20.0f));
        Rectangle infoCard = { (w - cardW) * 0.5f, descY, cardW, cardH };
        DrawRectangleRounded(infoCard, 0.35f, 8, Fade(COL_YELLOW, 0.09f));
        DrawRectangleRoundedLinesEx(infoCard, 0.35f, 8, 1.2f, Fade(COL_YELLOW, 0.45f));
        disegnaTestoCentrato(r.fontUI, descTxt, cx, descY + (cardH - descSz.y) * 0.5f, descSize, descSpacing, COL_YELLOW);

        // Mini personaggi decorativi ai lati
        float decorY = h - 76.0f;
        if (w >= 1040.0f) {
            disegnaGiocatore(Vector2{135.0f, decorY}, 0.85f, ui.tempoGlobale, 0.0f, false);
            disegnaZombie(Vector2{w - 135.0f, decorY}, 0.85f, ui.tempoGlobale, 0.7f, false, 0.0f);
        }
    }

    void disegnaCaricamento(const StatoUI& ui, const RisorseGUI& r, float w, float h) { // non deve essere skippabile
        const LinguaTesto lingua = ui.config.lingua;
        float cx = w * 0.5f;
        float topY = h * 0.14f;

        disegnaTestoCentrato(r.fontUI, translator(TestoID::LOAD_TITOLO, lingua), cx, topY, 50.0f, 2.0f, COL_GREEN); // da 40.0f l'ho impostato a 50

        std::string meta = std::string(translator(TestoID::LOAD_MODALITA, lingua)) + modalitaLoc(ui.config.modalita, lingua) +
                           "  |  " + translator(TestoID::LOAD_DIFFICOLTA, lingua) + difficoltaLoc(ui.config.difficoltaIniziale, lingua) +
                           "  |  " + translator(TestoID::LOAD_ESTREMO, lingua) + translator(ui.estremo ? TestoID::STATO_ATTIVO : TestoID::STATO_SPENTO, lingua);
        disegnaTestoCentrato(r.fontUI, meta, cx, topY + 62.0f, 20.0f, 0.6f, COL_CYAN);
        disegnaTestoCentrato(r.fontUI, descrizioneModalitaLoc(ui.config.modalita, lingua), cx, topY + 100.0f, 24.0f, 0.5f, COL_YELLOW);

        // Mini scena duello
        float sceneW = std::min(w - 180.0f, 680.0f);
        float sceneY = h * 0.42f;
        Rectangle scene = { (w - sceneW) * 0.5f, sceneY, sceneW, 160.0f };
        DrawRectangleRounded(scene, 0.12f, 10, CARD_BG);
        DrawRectangleRoundedLinesEx(scene, 0.12f, 10, 1.5f, CARD_BORDER);

        float floorY = scene.y + scene.height - 26.0f;
        DrawLineEx(Vector2{scene.x + 24.0f, floorY + 2.0f}, Vector2{scene.x + scene.width - 24.0f, floorY + 2.0f}, 3.0f, CARD_BORDER);
        float pX = scene.x + 95.0f;
        float zX = scene.x + scene.width - 95.0f;
        disegnaGiocatore(Vector2{pX, floorY}, 0.80f, ui.tempoGlobale, 0.0f, false);
        disegnaZombie(Vector2{zX, floorY}, 0.80f, ui.tempoGlobale, 0.65f, false, 0.0f);

        // Pallini laser animati
        for (int i = 0; i < 4; ++i) {
            float prog = std::fmod(ui.tempoGlobale * 1.4f + i * 0.25f, 1.0f);
            float bx = (pX + 44.0f) + ((zX - 44.0f) - (pX + 44.0f)) * prog;
            DrawCircleV(Vector2{bx, floorY - 52.0f}, 4.5f, Fade(COL_CYAN, 1.0f - prog * 0.4f));
        }

        // Consiglio con dissolvenza in entrata/uscita
        float alphaHint = std::clamp(
            std::min(g_consiglioTimer, INTERVALLO_CONSIGLIO_SEC - g_consiglioTimer) / DURATA_FADE_CONSIGLIO_SEC,
            0.0f, 1.0f
        );
        // Facoltativo: curva smoothstep per una dissolvenza più morbida
        alphaHint = alphaHint * alphaHint * (3.0f - 2.0f * alphaHint);
        disegnaTestoCentrato(r.fontUI, ui.consiglioCorrente, cx, h - 132.0f, 25.0f, 0.5f, Fade(TEXT_MUTED, alphaHint));

        // Progress bar fluida
        float ratio = std::clamp(ui.caricaElapsed / std::max(0.01f, ui.caricaDurata), 0.0f, 1.0f);
        float barW = std::min(w * 0.62f, 700.0f);
        float barH = 26.0f;
        Rectangle barBg = { cx - barW * 0.5f, h - 92.0f, barW, barH };
        DrawRectangleRounded(barBg, 0.5f, 8, Color{15, 23, 42, 255});
        DrawRectangleRoundedLinesEx(barBg, 0.5f, 8, 1.5f, CARD_BORDER);
        if (ratio > 0.01f) {
            Rectangle barFill = { barBg.x + 3.0f, barBg.y + 3.0f, (barBg.width - 6.0f) * ratio, barBg.height - 6.0f };
            DrawRectangleRounded(barFill, 0.5f, 8, COL_CYAN);
        }
        char pct[16];
        std::snprintf(pct, sizeof(pct), "%d%%", static_cast<int>(ratio * 100.0f));
        disegnaTestoCentrato(r.fontMono, pct, cx, barBg.y + 4.0f, 18.0f, 1.0f, TEXT_MAIN);
    }

    void disegnaGioco(const StatoUI& ui, const RisorseGUI& r, float w, float h) {
        const StatoGioco& s = ui.gioco;
        const LinguaTesto lingua = s.config.lingua;

        // Shake camera leggero
        float ox = 0.0f, oy = 0.0f;
        if (ui.shakeTimer > 0.0f) {
            float amt = ui.shakeIntensita * (ui.shakeTimer / 0.25f);
            ox = static_cast<float>(randomGen(-100, 100)) / 100.0f * amt;
            oy = static_cast<float>(randomGen(-100, 100)) / 100.0f * amt;
        }

        // ---- 1. HUD Superiore ----
        float padX = std::clamp(w * 0.06f, 36.0f, 96.0f);
        Rectangle hud = { padX + ox, HUD_Y + oy, w - padX * 2.0f, HUD_H };
        DrawRectangleRounded(hud, 0.18f, 10, CARD_BG);
        Color bordoHud = (s.freezeLeft > 0.0) ? COL_CYAN : CARD_BORDER;
#if ABILITA_DEBUG
        if (g_debugAttivo && s.freezeLeft <= 0.0) bordoHud = COL_ORANGE;
#endif
        DrawRectangleRoundedLinesEx(hud, 0.18f, 10, 1.6f, bordoHud);

        float colW = hud.width / 4.0f;
        float labelY = hud.y + 11.0f;
        float valueY = hud.y + 38.0f;
        float subY   = hud.y + 83.0f;
        constexpr float HUD_LABEL_SIZE = 21.0f;
        constexpr float HUD_VALUE_SIZE = 36.0f;
        constexpr float HUD_SUB_SIZE   = 19.0f;

        // Livello + Modalita
        int maxLv = s.estremo ? LIVELLO_MAX_ARCADE_ESTREMO : LIVELLO_MAX_ARCADE_NORMALE;
        std::string lvTxt = (s.config.modalita == ModalitaGioco::ARCADE)
            ? (std::to_string(std::min(s.lv, maxLv)) + "/" + std::to_string(maxLv))
            : std::to_string(s.lv);
        disegnaTesto(r.fontUI, translator(TestoID::HUD_LIVELLO, lingua), Vector2{hud.x + 24.0f, labelY}, HUD_LABEL_SIZE, 1.0f, TEXT_DIM);
        disegnaTesto(r.fontMono, lvTxt, Vector2{hud.x + 24.0f, valueY}, HUD_VALUE_SIZE, 1.0f, COL_YELLOW);
        disegnaTesto(r.fontUI, modalitaLoc(s.config.modalita, lingua) + " / " + difficoltaLoc(s.diffEffettiva, lingua),
                     Vector2{hud.x + 24.0f, subY}, HUD_SUB_SIZE, 0.6f, TEXT_MUTED);

        // Punti + Combo
        float c2 = hud.x + colW;
        disegnaTesto(r.fontUI, translator(TestoID::HUD_PUNTEGGIO, lingua), Vector2{c2 + 12.0f, labelY}, HUD_LABEL_SIZE, 1.0f, TEXT_DIM);
        disegnaTesto(r.fontMono, std::to_string(s.score), Vector2{c2 + 12.0f, valueY}, HUD_VALUE_SIZE, 1.0f, COL_GREEN);
        std::string comboTxt = std::string(translator(TestoID::HUD_COMBO, lingua)) +
                               (s.combo ? (" " + std::to_string(s.comboLv) + "X") : " -");
        disegnaTesto(r.fontUI, comboTxt, Vector2{c2 + 12.0f, subY}, HUD_SUB_SIZE, 0.8f, s.combo ? COL_CYAN : TEXT_DIM);

        // Vite (cuori vettoriali o INF in debug) + Errori
        float c3 = hud.x + colW * 2.0f;
        disegnaTesto(r.fontUI, translator(TestoID::HUD_VITE, lingua), Vector2{c3 + 12.0f, labelY}, HUD_LABEL_SIZE, 1.0f, TEXT_DIM);
#if ABILITA_DEBUG
        if (g_debugAttivo) {
            disegnaTesto(r.fontMono, "INF", Vector2{c3 + 12.0f, valueY}, HUD_VALUE_SIZE, 1.0f, COL_ORANGE);
        } else
#endif
        {
            for (int i = 0; i < s.viteMax; ++i) {
                disegnaCuore(Vector2{c3 + 27.0f + i * 35.0f, hud.y + 54.0f}, 14.5f, i < s.vite);
            }
        }
        disegnaTesto(r.fontUI, std::string(translator(TestoID::HUD_ERRORI, lingua)) + ": " + std::to_string(s.errorCount),
                     Vector2{c3 + 12.0f, subY}, HUD_SUB_SIZE, 0.6f, s.errorCount > 0 ? COL_RED : TEXT_MUTED);

        // Tempo + Freeze (o INF in debug) + Completate perfette
        float c4 = hud.x + colW * 3.0f;
        Color colTempo = (s.freezeLeft > 0.0) ? COL_CYAN
                       : (s.timeLeft < 20.0)  ? COL_RED
                       : (s.timeLeft < 40.0)  ? COL_YELLOW
                                              : TEXT_MAIN;
        disegnaTesto(r.fontUI, translator(TestoID::HUD_TEMPO, lingua), Vector2{c4 + 12.0f, labelY}, HUD_LABEL_SIZE, 1.0f, TEXT_DIM);

#if ABILITA_DEBUG
        if (g_debugAttivo) {
            disegnaTesto(r.fontMono, "INF", Vector2{c4 + 12.0f, valueY}, HUD_VALUE_SIZE, 1.0f, COL_ORANGE);
            std::string sub4 = (s.freezeLeft > 0.0)
                ? (std::string(translator(TestoID::HUD_FREEZE, lingua)) + " " + std::to_string(static_cast<int>(std::ceil(s.freezeLeft))) + "s  |  " + translator(TestoID::HUD_COMPLETATE, lingua) + ": " + std::to_string(s.parolePerfette))
                : (std::string("DEBUG  |  ") + translator(TestoID::HUD_COMPLETATE, lingua) + ": " + std::to_string(s.parolePerfette));
            disegnaTesto(r.fontUI, sub4, Vector2{c4 + 12.0f, subY}, HUD_SUB_SIZE, 0.6f,
                         s.freezeLeft > 0.0 ? COL_CYAN : COL_ORANGE);
        } else
#endif
        {
            disegnaTesto(r.fontMono, formattaTempo(static_cast<int>(s.timeLeft + 0.999)),
                         Vector2{c4 + 12.0f, valueY}, HUD_VALUE_SIZE, 1.0f, colTempo);
            std::string sub4 = std::string(translator(TestoID::HUD_COMPLETATE, lingua)) + ": " + std::to_string(s.parolePerfette);
            if (s.freezeLeft > 0.0) {
                char fbuf[48];
                std::snprintf(fbuf, sizeof(fbuf), " %.1fs  |  ", s.freezeLeft);
                sub4 = std::string(translator(TestoID::HUD_FREEZE, lingua)) + fbuf + sub4;
            }
            disegnaTesto(r.fontUI, sub4, Vector2{c4 + 12.0f, subY}, HUD_SUB_SIZE, 0.6f,
                         s.freezeLeft > 0.0 ? COL_CYAN : TEXT_MUTED);
        }

        // ---- 2. Corsia Zombie ----
        Rectangle cardCorsia;
        float floorY, playerX, zombieMinX, zombieMaxX, scala;
        calcolaPosizioniCorsia(w, h, cardCorsia, floorY, playerX, zombieMinX, zombieMaxX, scala);
        cardCorsia.x += ox;
        cardCorsia.y += oy;
        floorY += oy;
        playerX += ox;
        zombieMinX += ox;
        zombieMaxX += ox;

        DrawRectangleRounded(cardCorsia, 0.08f, 10, CARD_BG);
        Color bordoCorsia = (s.freezeLeft > 0.0) ? COL_CYAN
                          : (s.zombieVisualRatio < 0.25) ? Fade(COL_RED, 0.65f + 0.35f * std::sin(ui.tempoGlobale * 10.0f))
                          : CARD_BORDER;
        DrawRectangleRoundedLinesEx(cardCorsia, 0.08f, 10, 2.0f, bordoCorsia);

        // Zona pericolo vicino al giocatore
        float dangerW = (zombieMaxX - zombieMinX) * 0.22f + 70.0f * scala;
        DrawRectangleGradientH(static_cast<int>(cardCorsia.x + 2.0f), static_cast<int>(cardCorsia.y + 2.0f),
                               static_cast<int>(dangerW), static_cast<int>(cardCorsia.height - 4.0f),
                               Fade(COL_RED, s.zombieVisualRatio < 0.25 ? 0.22f : 0.06f), BLANK);

        // Linea pavimento con tacche distanza
        DrawLineEx(Vector2{cardCorsia.x + 24.0f, floorY + 2.0f},
                   Vector2{cardCorsia.x + cardCorsia.width - 24.0f, floorY + 2.0f},
                   3.0f, Color{71, 85, 105, 255});
        for (int i = 1; i < 6; ++i) {
            float tx = zombieMinX + (zombieMaxX - zombieMinX) * (i / 6.0f);
            DrawLineV(Vector2{tx, floorY + 2.0f}, Vector2{tx, floorY + 10.0f}, Color{71, 85, 105, 180});
        }

        float ratio = static_cast<float>(s.zombieVisualRatio);
        float zx = zombieMinX + (zombieMaxX - zombieMinX) * ratio;

        // Giocatore e zombie
        disegnaGiocatore(Vector2{playerX, floorY}, scala, ui.tempoGlobale, ui.recoilPlayer, !ui.raggi.empty());
        disegnaZombie(Vector2{zx, floorY}, scala, static_cast<float>(s.animTime), ratio, s.freezeLeft > 0.0, ui.hitZombie);

        // Raggi sparo
        for (const auto& rg : ui.raggi) {
            float a = std::clamp(rg.vita / rg.vitaMax, 0.0f, 1.0f);
            DrawLineEx(rg.da, rg.a, 4.5f * a + 1.0f, Fade(rg.colore, a));
            DrawLineEx(rg.da, rg.a, 1.8f * a, Fade(WHITE, a));
        }

        // Barra distanza zombie dentro la base della corsia
        float dBarW = cardCorsia.width - 180.0f;
        float dBarH = 14.0f;
        Rectangle dBg = { cardCorsia.x + 150.0f, cardCorsia.y + cardCorsia.height - 28.0f, dBarW, dBarH };
        Color colDist = (s.freezeLeft > 0.0) ? COL_CYAN
                      : (ratio < 0.25f) ? COL_RED
                      : (ratio < 0.55f) ? COL_YELLOW
                                        : COL_GREEN;
        disegnaTesto(r.fontUI, translator(s.freezeLeft > 0.0 ? TestoID::HUD_CONGELATO : TestoID::HUD_DISTANZA, lingua),
                     Vector2{cardCorsia.x + 28.0f, dBg.y - 2.0f}, 15.0f, 1.0f, colDist);
        DrawRectangleRounded(dBg, 0.5f, 8, Color{15, 23, 42, 255});
        if (ratio > 0.01f) {
            Rectangle dFill = { dBg.x + 2.0f, dBg.y + 2.0f, (dBg.width - 4.0f) * ratio, dBg.height - 4.0f };
            DrawRectangleRounded(dFill, 0.5f, 8, colDist);
        }

        // ---- 3. Card Parola / Frase ----
        float wordY = cardCorsia.y + cardCorsia.height + 24.0f;
        float wordH = std::max(170.0f, h - wordY - 62.0f);
        Rectangle wordCard = { padX + ox, wordY, w - padX * 2.0f, wordH };
        DrawRectangleRounded(wordCard, 0.10f, 10, CARD_BG_ALT);

        Color badgeCol = TEXT_MUTED;
        std::string badgeTxt;
        switch (s.tipoParola) {
            case TipoParola::CONGELA:
                badgeCol = COL_CYAN;
                badgeTxt = translator(TestoID::BADGE_CONGELA, lingua);
                break;
            case TipoParola::CURA:
                badgeCol = COL_GREEN;
                badgeTxt = translator(TestoID::BADGE_CURA, lingua);
                break;
            case TipoParola::ORO:
                badgeCol = COL_YELLOW;
                badgeTxt = translator(TestoID::BADGE_ORO, lingua);
                break;
            case TipoParola::NORMALE:
                break;
        }
        DrawRectangleRoundedLinesEx(wordCard, 0.10f, 10,
                                    s.tipoParola == TipoParola::NORMALE ? 1.5f : 2.2f,
                                    s.tipoParola == TipoParola::NORMALE ? CARD_BORDER : badgeCol);

        // Badge in alto dentro la card
        if (!badgeTxt.empty()) {
            disegnaTestoCentrato(r.fontUI, badgeTxt, wordCard.x + wordCard.width * 0.5f, wordCard.y + 20.0f, 30.0f, 0.6f, badgeCol);
        }

        // Testo parola/frase carattere per carattere con word-wrap automatico
        const std::string& target = s.infoParola.testo;
        float maxTextW = wordCard.width - 72.0f;
        float fontSize = (target.size() > 38) ? 30.0f : (target.size() > 24 ? 36.0f : 44.0f);
        float spacing = 2.0f;
        auto righe = spezzaRighe(target, r.fontMono, fontSize, spacing, maxTextW);
        if (righe.size() > 2 && fontSize > 26.0f) {
            fontSize = 26.0f;
            righe = spezzaRighe(target, r.fontMono, fontSize, spacing, maxTextW);
        }

        float lineH = fontSize + 18.0f;
        float totalH = static_cast<float>(righe.size()) * lineH;
        float areaTop = wordCard.y + 54.0f;
        float areaH = wordCard.height - 98.0f;
        float startY = areaTop + (areaH - totalH) * 0.5f + 4.0f;

        for (size_t ri = 0; ri < righe.size(); ++ri) {
            const auto& seg = righe[ri];
            std::string sub = target.substr(seg.start, seg.end - seg.start);
            float lw = misuraLarghezza(r.fontMono, sub, fontSize, spacing);
            float curX = wordCard.x + (wordCard.width - lw) * 0.5f;
            float curY = startY + static_cast<float>(ri) * lineH;

            for (size_t k = seg.start; k < seg.end; ++k) {
                char cBuf[2] = { target[k], '\0' };
                float chW = misuraLarghezza(r.fontMono, cBuf, fontSize, spacing);
                float cellW = chW + spacing;

                Color colChar = Color{180, 194, 214, 255};
                if (k < s.idx) {
                    if (s.statoChar[k] == 1) {
                        colChar = COL_GREEN;
                    } else {
                        colChar = COL_RED;
                        DrawRectangleRounded(Rectangle{curX - 2.0f, curY - 3.0f, cellW + 2.0f, fontSize + 8.0f},
                                             0.25f, 4, Fade(COL_RED_DEEP, 0.45f));
                        if (target[k] == ' ') cBuf[0] = '_';
                    }
                } else if (k == s.idx) {
                    float pulse = 0.55f + 0.45f * std::sin(ui.tempoGlobale * 9.0f);
                    DrawRectangleRounded(Rectangle{curX - 2.0f, curY - 3.0f, cellW + 2.0f, fontSize + 8.0f},
                                         0.25f, 4, Fade(COL_CYAN, 0.22f * pulse + 0.10f));
                    DrawRectangle(static_cast<int>(curX - 1.0f), static_cast<int>(curY + fontSize + 2.0f),
                                  static_cast<int>(cellW), 4, Fade(COL_CYAN, pulse));
                    colChar = TEXT_MAIN;
                }

                DrawTextEx(r.fontMono, cBuf, Vector2{curX, curY}, fontSize, spacing, colChar);
                curX += cellW;
            }
        }

        // Feedback testuale nella parte bassa della word card
        if (!s.ultimoFeedback.empty()) {
            Color fc = TEXT_MUTED;
            switch (s.feedbackTipo) {
                case FeedbackTipo::SUCCESSO: fc = COL_GREEN; break;
                case FeedbackTipo::ERRORE:   fc = COL_RED; break;
                case FeedbackTipo::FREEZE:   fc = COL_CYAN; break;
                case FeedbackTipo::CURA:     fc = COL_GREEN; break;
                case FeedbackTipo::ORO:      fc = COL_YELLOW; break;
                default:                     fc = TEXT_MUTED; break;
            }
            disegnaTestoCentrato(r.fontUI, s.ultimoFeedback, wordCard.x + wordCard.width * 0.5f,
                                 wordCard.y + wordCard.height - 45.0f, 30.0f, 0.5f, fc);
        }

        // ---- 4. Particelle & testi fluttuanti ----
        for (const auto& p : ui.particelle) {
            float a = std::clamp(p.vita / p.vitaMax, 0.0f, 1.0f);
            DrawCircleV(p.pos, p.raggio * a, Fade(p.colore, a));
        }
        for (const auto& t : ui.testiFluttuanti) {
            float a = std::clamp(t.vita / t.vitaMax, 0.0f, 1.0f);
            disegnaTestoCentrato(r.fontUI, t.testo, t.pos.x, t.pos.y, t.fontSize, 0.8f, Fade(t.colore, a));
        }

        // Flash schermo per errore / powerup
        if (ui.flashTimer > 0.0f) {
            float a = (ui.flashTimer / 0.35f) * 0.22f;
            DrawRectangle(0, 0, static_cast<int>(w), static_cast<int>(h), Fade(ui.flashColore, std::clamp(a, 0.0f, 0.3f)));
        }
    }

    struct LayoutClassifica {
        float titoloY;
        float titoloSize;
        Rectangle card;
        Rectangle btnIndietro;
        float btnFontSize;
        float footerY;
        float footerSize;
    };

    LayoutClassifica calcolaLayoutClassifica(float w, float h) {
        LayoutClassifica l{};
        float padX = std::clamp(w * 0.045f, 30.0f, 88.0f);

        l.footerSize = std::clamp(h * 0.028f, 18.0f, 26.0f);
        l.footerY = h - l.footerSize - std::clamp(h * 0.020f, 12.0f, 22.0f);

        float btnW = std::clamp(w * 0.21f, 220.0f, 340.0f);
        float btnH = std::clamp(h * 0.064f, 42.0f, 60.0f);
        float btnGapFooter = std::clamp(h * 0.018f, 10.0f, 20.0f);
        float btnY = l.footerY - btnGapFooter - btnH;
        l.btnIndietro = { (w - btnW) * 0.5f, btnY, btnW, btnH };
        l.btnFontSize = std::clamp(btnH * 0.45f, 18.0f, 27.0f);

        l.titoloY = std::clamp(h * 0.028f, 18.0f, 42.0f);
        l.titoloSize = std::clamp(std::min(w * 0.040f, h * 0.068f), 34.0f, 56.0f);

        float cardTop = l.titoloY + l.titoloSize + std::clamp(h * 0.022f, 12.0f, 26.0f);
        float cardBot = btnY - std::clamp(h * 0.022f, 14.0f, 26.0f);
        float availH = std::max(240.0f, cardBot - cardTop);

        float tableW = std::min(w - padX * 2.0f, 1680.0f);
        float tableH = std::min(availH, 900.0f);
        l.card = { (w - tableW) * 0.5f, cardTop + (availH - tableH) * 0.5f, tableW, tableH };
        return l;
    }

    void disegnaClassifica(const StatoUI& ui, const RisorseGUI& r, float w, float h) {
        const LinguaTesto lingua = ui.config.lingua;
        float cx = w * 0.5f;
        LayoutClassifica l = calcolaLayoutClassifica(w, h);
        const Rectangle& card = l.card;

        disegnaTestoCentrato(r.fontUI, translator(TestoID::LB_TITOLO, lingua), cx, l.titoloY, l.titoloSize, 2.0f, COL_YELLOW);

        DrawRectangleRounded(card, 0.04f, 10, CARD_BG);
        DrawRectangleRoundedLinesEx(card, 0.04f, 10, 1.8f, CARD_BORDER);

        float padLR = std::clamp(card.width * 0.026f, 22.0f, 44.0f);
        float innerW = card.width - padLR * 2.0f;

        if (ui.classificaCache.empty()) {
            float emptyMainSz = std::clamp(card.height * 0.055f, 22.0f, 38.0f);
            float emptySubSz  = std::clamp(card.height * 0.038f, 17.0f, 26.0f);
            disegnaTestoCentrato(r.fontUI, translator(TestoID::LB_VUOTA_1, lingua), cx, card.y + card.height * 0.41f, emptyMainSz, 0.8f, TEXT_MUTED);
            disegnaTestoCentrato(r.fontUI, translator(TestoID::LB_VUOTA_2, lingua), cx, card.y + card.height * 0.51f, emptySubSz, 0.5f, TEXT_DIM);
        } else {
            // Colonne proporzionali rispetto a innerW (evita overflow a destra su DATA)
            float xPos   = card.x + padLR;
            float xNome  = card.x + padLR + innerW * 0.060f;
            float xPunti = card.x + padLR + innerW * 0.290f;
            float xWpm   = card.x + padLR + innerW * 0.415f;
            float xPrec  = card.x + padLR + innerW * 0.510f;
            float xLiv   = card.x + padLR + innerW * 0.615f;
            float xMod   = card.x + padLR + innerW * 0.685f;
            float xData  = card.x + padLR + innerW * 0.850f;

            float hdrTop   = std::clamp(card.height * 0.036f, 14.0f, 30.0f);
            float hdrSize  = std::clamp(std::min(innerW * 0.020f, card.height * 0.040f), 16.0f, 27.0f);
            float lineGap  = std::clamp(card.height * 0.018f, 8.0f, 16.0f);
            float rowsGap  = std::clamp(card.height * 0.016f, 8.0f, 14.0f);
            float padBot   = std::clamp(card.height * 0.022f, 10.0f, 20.0f);

            float hy       = card.y + hdrTop;
            float lineY    = hy + hdrSize + lineGap;
            float rowsTop  = lineY + rowsGap;
            float rowH     = (card.y + card.height - padBot - rowsTop) / 10.0f;

            disegnaTesto(r.fontUI, "#",                                             Vector2{xPos, hy},   hdrSize, 1.0f, COL_CYAN);
            disegnaTesto(r.fontUI, translator(TestoID::LB_COL_GIOCATORE, lingua),   Vector2{xNome, hy},  hdrSize, 1.0f, COL_CYAN);
            disegnaTesto(r.fontUI, translator(TestoID::LB_COL_PUNTI, lingua),       Vector2{xPunti, hy}, hdrSize, 1.0f, COL_CYAN);
            disegnaTesto(r.fontUI, "WPM",                                           Vector2{xWpm, hy},   hdrSize, 1.0f, COL_CYAN);
            disegnaTesto(r.fontUI, translator(TestoID::LB_COL_PREC, lingua),        Vector2{xPrec, hy},  hdrSize, 1.0f, COL_CYAN);
            disegnaTesto(r.fontUI, translator(TestoID::LB_COL_LIV, lingua),         Vector2{xLiv, hy},   hdrSize, 1.0f, COL_CYAN);
            disegnaTesto(r.fontUI, translator(TestoID::LB_COL_MODALITA, lingua),    Vector2{xMod, hy},   hdrSize, 1.0f, COL_CYAN);
            disegnaTesto(r.fontUI, translator(TestoID::LB_COL_DATA, lingua),        Vector2{xData, hy},  hdrSize, 1.0f, COL_CYAN);
            DrawLineEx(Vector2{card.x + padLR * 0.65f, lineY},
                       Vector2{card.x + card.width - padLR * 0.65f, lineY}, 1.8f, CARD_BORDER);

            float rowSizeMain = std::clamp(std::min(rowH * 0.58f, innerW * 0.0225f), 16.0f, 32.0f);
            float rowSizeSec  = std::clamp(rowSizeMain * 0.93f, 15.0f, 29.0f);
            float rowSizeMod  = std::clamp(rowSizeMain * 0.85f, 14.0f, 26.0f);
            float rowSizeData = std::clamp(rowSizeMain * 0.82f, 14.0f, 25.0f);

            size_t count = std::min<size_t>(ui.classificaCache.size(), 10);
            for (size_t i = 0; i < count; ++i) {
                const auto& rec = ui.classificaCache[i];
                float ry = rowsTop + static_cast<float>(i) * rowH;

                if (i % 2 == 0) {
                    DrawRectangleRounded(
                        Rectangle{card.x + padLR * 0.45f, ry + 1.0f, card.width - padLR * 0.90f, rowH - 2.0f},
                        0.22f, 4, Fade(WHITE, 0.035f));
                }

                Color col = TEXT_MAIN;
                if (i == 0) col = COL_YELLOW;
                else if (i == 1) col = COL_CYAN;
                else if (i == 2) col = COL_GREEN;

                std::string nomeT = rec.nome.size() > 15 ? rec.nome.substr(0, 15) : rec.nome;
                std::string modLoc = modalitaStrLoc(rec.modalita, lingua);
                std::string modT  = modLoc.size() > 11 ? modLoc.substr(0, 11) : modLoc;
                char wpmB[24], precB[24];
                std::snprintf(wpmB, sizeof(wpmB), "%.1f", rec.wpm);
                std::snprintf(precB, sizeof(precB), "%.1f%%", rec.precisione);

                float rowMidY = ry + rowH * 0.5f;
                disegnaTesto(r.fontMono, "#" + std::to_string(i + 1),   Vector2{xPos,   rowMidY - rowSizeMain * 0.5f}, rowSizeMain, 0.6f, col);
                disegnaTesto(r.fontUI,   nomeT,                         Vector2{xNome,  rowMidY - rowSizeMain * 0.5f}, rowSizeMain, 0.5f, col);
                disegnaTesto(r.fontMono, std::to_string(rec.punteggio), Vector2{xPunti, rowMidY - rowSizeMain * 0.5f}, rowSizeMain, 0.6f, col);
                disegnaTesto(r.fontMono, wpmB,                          Vector2{xWpm,   rowMidY - rowSizeSec  * 0.5f}, rowSizeSec,  0.5f, col);
                disegnaTesto(r.fontMono, precB,                         Vector2{xPrec,  rowMidY - rowSizeSec  * 0.5f}, rowSizeSec,  0.5f, col);
                disegnaTesto(r.fontMono, std::to_string(rec.livello),   Vector2{xLiv,   rowMidY - rowSizeSec  * 0.5f}, rowSizeSec,  0.5f, col);
                disegnaTesto(r.fontUI,   modT,                          Vector2{xMod,   rowMidY - rowSizeMod  * 0.5f}, rowSizeMod,  0.5f, TEXT_MUTED);
                disegnaTesto(r.fontMono, rec.data,                      Vector2{xData,  rowMidY - rowSizeData * 0.5f}, rowSizeData, 0.4f, TEXT_DIM);
            }
        }
    }

    Rectangle pulsanteIndietroClassifica(float w, float h) {
        return calcolaLayoutClassifica(w, h).btnIndietro;
    }

    void disegnaGuida(const RisorseGUI& r, float w, float h, LinguaTesto lingua) {
        float cx = w * 0.5f;
        LayoutClassifica l = calcolaLayoutClassifica(w, h);
        const Rectangle& card = l.card;

        disegnaTestoCentrato(r.fontUI, translator(TestoID::GUIDE_TITOLO, lingua), cx, l.titoloY, l.titoloSize, 2.0f, COL_YELLOW);

        DrawRectangleRounded(card, 0.04f, 10, CARD_BG);
        DrawRectangleRoundedLinesEx(card, 0.04f, 10, 1.8f, CARD_BORDER);

        float padX = std::clamp(card.width * 0.035f, 26.0f, 52.0f);
        float padY = std::clamp(card.height * 0.048f, 20.0f, 40.0f);
        float colGap = std::clamp(card.width * 0.045f, 28.0f, 56.0f);
        float colW = (card.width - padX * 2.0f - colGap) * 0.5f;
        float xL = card.x + padX;
        float xR = xL + colW + colGap;

        float secSize  = std::clamp(card.height * 0.056f, 22.0f, 34.0f);
        float txtSize  = std::clamp(card.height * 0.044f, 18.0f, 28.0f);
        float lineStep = txtSize * 1.38f;
        float secGap   = std::clamp(card.height * 0.042f, 18.0f, 34.0f);

        auto disegnaSezione = [&](float x, float& y, const std::string& titolo, Color colTitolo,
                                  const std::vector<std::string>& righe) {
            disegnaTesto(r.fontUI, titolo, Vector2{x, y}, secSize, 0.8f, colTitolo);
            y += secSize + 5.0f;
            DrawLineEx(Vector2{x, y}, Vector2{x + colW, y}, 1.4f, Fade(colTitolo, 0.45f));
            y += 10.0f;
            for (const auto& riga : righe) {
                auto wrapped = spezzaRighe(riga, r.fontUI, txtSize, 0.3f, colW);
                for (const auto& seg : wrapped) {
                    disegnaTesto(r.fontUI, riga.substr(seg.start, seg.end - seg.start),
                                 Vector2{x, y}, txtSize, 0.3f, TEXT_MAIN);
                    y += lineStep;
                }
            }
            y += secGap;
        };

        // Colonna sinistra
        float yL = card.y + padY;
        disegnaSezione(xL, yL, translator(TestoID::GUIDE_SEC_OBIETTIVO, lingua), COL_GREEN, {
            translator(TestoID::GUIDE_OBJ_1, lingua),
            translator(TestoID::GUIDE_OBJ_2, lingua),
            translator(TestoID::GUIDE_OBJ_3, lingua)
        });

        disegnaSezione(xL, yL, translator(TestoID::GUIDE_SEC_MODALITA, lingua), COL_CYAN, {
            translator(TestoID::GUIDE_MOD_1, lingua),
            translator(TestoID::GUIDE_MOD_2, lingua),
            translator(TestoID::GUIDE_MOD_3, lingua),
            translator(TestoID::GUIDE_MOD_4, lingua)
        });

        // Separatore centrale
        DrawLineEx(Vector2{cx, card.y + padY}, Vector2{cx, card.y + card.height - padY}, 1.2f, Fade(CARD_BORDER, 0.6f));

        // Colonna destra
        float yR = card.y + padY;
        disegnaSezione(xR, yR, translator(TestoID::GUIDE_SEC_SPECIALI, lingua), COL_PURPLE, {
            translator(TestoID::GUIDE_SPEC_1, lingua),
            translator(TestoID::GUIDE_SPEC_2, lingua),
            translator(TestoID::GUIDE_SPEC_3, lingua)
        });

        disegnaSezione(xR, yR, translator(TestoID::GUIDE_SEC_PUNTEGGIO, lingua), COL_ORANGE, {
            translator(TestoID::GUIDE_SCR_1, lingua),
            translator(TestoID::GUIDE_SCR_2, lingua),
            translator(TestoID::GUIDE_SCR_3, lingua),
            translator(TestoID::GUIDE_SCR_4, lingua),
            translator(TestoID::GUIDE_SCR_5, lingua),
            translator(TestoID::GUIDE_SCR_6, lingua)
        });
    }

    constexpr float SCALA_GAME_OVER = 1.20f;

    float scalaGameOver(float w, float h) {
        // Applica il +20% pieno da ~1280x720 in su; riduce leggermente solo su finestre molto basse/strette
        float maxScaleH = (h - 42.0f) / 561.0f;
        float maxScaleW = (w - 80.0f) / 760.0f;
        return std::clamp(std::min(maxScaleH, maxScaleW), 0.85f, SCALA_GAME_OVER);
    }

    Rectangle pulsanteAzioneGameOver(float w, float h, bool salvaMode) {
        float s = scalaGameOver(w, h);
        float btnW = (salvaMode ? 240.0f : 250.0f) * s;
        float btnH = 44.0f * s;
        float footerSz = 15.0f * s;
        float footerY = h - footerSz - 18.0f;
        float y = footerY - 18.0f * s - btnH;
        return Rectangle{ (w - btnW) * 0.5f, y, btnW, btnH };
    }

    void disegnaPulsanteVisivo(const Font& font, Rectangle r, const std::string& label, Color accent, float fontSize = 19.0f) {
        bool hover = CheckCollisionPointRec(GetMousePosition(), r);
        DrawRectangleRounded(r, 0.28f, 8, hover ? Fade(accent, 0.26f) : CARD_BG_ALT);
        DrawRectangleRoundedLinesEx(r, 0.28f, 8, hover ? 2.4f : 1.6f, hover ? accent : CARD_BORDER);
        Vector2 sz = MeasureTextEx(font, label.c_str(), fontSize, 1.0f);
        DrawTextEx(font, label.c_str(), Vector2{r.x + (r.width - sz.x) * 0.5f, r.y + (r.height - sz.y) * 0.5f}, fontSize, 1.0f, hover ? TEXT_MAIN : TEXT_MUTED);
    }

    void disegnaGameOver(const StatoUI& ui, const RisorseGUI& r, float w, float h) {
        const LinguaTesto lingua = ui.config.lingua;
        float s = scalaGameOver(w, h);
        float cx = w * 0.5f;
        const GameStats& st = ui.ultimeStats;

        Color colTitolo = st.vittoria ? COL_GREEN : COL_RED;
        float titleY   = 24.0f;
        float titleSz  = 52.0f * s;
        float motivoY  = titleY + titleSz + 6.0f * s;
        float motivoSz = 19.0f * s;

        disegnaTestoCentrato(r.fontUI, translator(st.vittoria ? TestoID::GO_VITTORIA : TestoID::GO_GAME_OVER, lingua), cx, titleY, titleSz, 2.5f * s, colTitolo);
        std::string motivo = st.motivo_fine;
#if ABILITA_DEBUG
        if (g_debugAttivo) motivo += translator(TestoID::GO_DEBUG_TAG, lingua);
#endif
        disegnaTestoCentrato(r.fontUI, motivo, cx, motivoY, motivoSz * 1.5f, 0.6f * s, TEXT_MUTED);

        char precB[32], wpmB[32];
        std::snprintf(precB, sizeof(precB), "%.1f%%  (%d ok / %d err)", st.precisione, st.tasti_corretti, st.tasti_errati);
        std::snprintf(wpmB, sizeof(wpmB), "%.1f WPM", st.wpm);

        int maxLvGO = ui.gioco.estremo ? LIVELLO_MAX_ARCADE_ESTREMO : LIVELLO_MAX_ARCADE_NORMALE;
        std::string lvGO = (ui.gioco.config.modalita == ModalitaGioco::ARCADE)
            ? (std::to_string(st.livello_raggiunto) + "/" + std::to_string(maxLvGO))
            : std::to_string(st.livello_raggiunto);

        struct RigaStat { std::string k; std::string v; Color c; };
        std::vector<RigaStat> stats = {
            { translator(TestoID::GO_STAT_PUNTEGGIO, lingua),     std::to_string(st.punteggio_finale), COL_YELLOW },
            { translator(TestoID::GO_STAT_LIVELLO, lingua),       lvGO + "  (" + modalitaStrLoc(st.modalita, lingua) + " / " + difficoltaStrLoc(st.difficolta, lingua) + ")", TEXT_MAIN },
            { translator(TestoID::GO_STAT_PAROLE, lingua),        std::to_string(st.parole_completate), COL_GREEN },
            { translator(TestoID::GO_STAT_COMBO, lingua),         std::to_string(st.combo_massima) + "X", COL_CYAN },
            { translator(TestoID::GO_STAT_VELOCITA, lingua),      wpmB, COL_PURPLE },
            { translator(TestoID::GO_STAT_PRECISIONE, lingua),    precB, COL_CYAN },
            { translator(TestoID::GO_STAT_SOPRAVVIVENZA, lingua), formattaTempo(st.secondi_sopravvissuti), TEXT_MAIN }
        };

        float padX    = 42.0f * s;
        float padY    = 20.0f * s;
        float rowStep = 35.0f * s;
        float keySz   = 25.0f * s; // 30 px a s = 1.20 (era 19.0f * s)
        float valSz   = 20.0f * s;
        float rowH    = std::max(keySz, valSz);
        float valOffY = (keySz - valSz) * 0.5f;
        float nRows   = static_cast<float>(stats.size());

        // Senza record: 275*s (top = bottom = padY)
        // Con record:   375*s (90*s = 48*s offset box + 42*s altezza box -> top = bottom = padY)
        float cardW = std::min(w - 80.0f, 760.0f * s);
        float cardH = ui.eRecord
            ? (padY + nRows * rowStep + 90.0f * s + padY)
            : (padY + (nRows - 1.0f) * rowStep + rowH + padY);
        float btnY  = pulsanteAzioneGameOver(w, h, ui.eRecord && !ui.recordSalvato).y;
        float availTop = motivoY + motivoSz + 15.0f * s;
        float availBot = btnY - 20.0f * s;
        float cardY = availTop + (availBot - availTop - cardH) * 0.5f;

        Rectangle card = { (w - cardW) * 0.5f, cardY, cardW, cardH };
        DrawRectangleRounded(card, 0.06f, 10, CARD_BG);
        DrawRectangleRoundedLinesEx(card, 0.06f, 10, 1.8f * s, Fade(colTitolo, 0.65f));

        float ry = card.y + padY;
        for (const auto& rs : stats) {
            disegnaTesto(r.fontUI, rs.k, Vector2{card.x + padX, ry}, keySz, 0.5f * s, TEXT_MUTED);
            Vector2 sz = MeasureTextEx(r.fontMono, rs.v.c_str(), valSz, 0.6f * s);
            disegnaTesto(r.fontMono, rs.v, Vector2{card.x + card.width - padX - sz.x, ry + valOffY}, valSz, 0.6f * s, rs.c);
            ry += rowStep;
        }

        if (ui.eRecord) {
            float sepY = ry + 6.0f * s;
            DrawLineEx(Vector2{card.x + 30.0f * s, sepY},
                       Vector2{card.x + card.width - 30.0f * s, sepY},
                       1.5f * s, CARD_BORDER);
            if (!ui.recordSalvato) {
                disegnaTestoCentrato(r.fontUI, translator(TestoID::GO_NUOVO_RECORD, lingua), cx, ry + 18.0f * s, 19.0f * s, 0.6f * s, COL_GREEN);
                float boxW = std::min(440.0f * s, cardW - 60.0f);
                float boxH = 42.0f * s;
                Rectangle box = { cx - boxW * 0.5f, ry + 48.0f * s, boxW, boxH };
                DrawRectangleRounded(box, 0.25f, 8, Color{15, 23, 42, 255});
                DrawRectangleRoundedLinesEx(box, 0.25f, 8, 2.0f * s, COL_YELLOW);
                bool curs = std::fmod(ui.tempoGlobale, 1.0f) < 0.55f;
                std::string shown = ui.nomeInput + (curs ? "_" : "");
                float inputSz = 22.0f * s;
                disegnaTesto(r.fontMono, shown,
                             Vector2{box.x + 16.0f * s, box.y + (box.height - inputSz) * 0.5f},
                             inputSz, 1.0f * s, COL_YELLOW);
            } else {
                float savedSz = 22.0f * s;
                float savedY = (sepY + (card.y + card.height) - savedSz) * 0.5f;
                std::string msgSalvato = std::string(translator(TestoID::GO_SALVATO_PREFIX, lingua)) +
                                         std::to_string(ui.posizioneSalvata) + "!";
                disegnaTestoCentrato(r.fontUI, msgSalvato, cx, savedY, savedSz, 0.8f * s, COL_GREEN);
            }
        }
    }
}

// ================= API PUBBLICHE =================

RisorseGUI caricaRisorseGUI() {
    RisorseGUI r;
    const std::vector<std::string> candidatiUI = {
        "assets/font_ui.ttf",
        "C:/Windows/Fonts/segoeui.ttf",
        "C:/Windows/Fonts/arial.ttf",
        "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
        "/usr/share/fonts/TTF/DejaVuSans.ttf",
        "/System/Library/Fonts/Supplemental/Arial.ttf"
    };
    const std::vector<std::string> candidatiMono = {
        "assets/font_mono.ttf",
        "C:/Windows/Fonts/consola.ttf",
        "C:/Windows/Fonts/lucon.ttf",
        "/usr/share/fonts/truetype/dejavu/DejaVuSansMono.ttf",
        "/usr/share/fonts/TTF/DejaVuSansMono.ttf",
        "/System/Library/Fonts/Menlo.ttc"
    };
    r.fontUI = caricaPrimoFontDisponibile(candidatiUI, 48, r.customUI);
    r.fontMono = caricaPrimoFontDisponibile(candidatiMono, 56, r.customMono);

    // Adesso r.fontUI e valido, quindi il fallback e sicuro
    r.fontTitle = r.fontUI;
    r.customTitle = false;
    const std::string pTitle = "assets/font/Nosifer-Regular.ttf";
    std::error_code ec;
    if (std::filesystem::exists(pTitle, ec)) {
        Font ft = LoadFontEx(pTitle.c_str(), 128, nullptr, 0);
        if (ft.texture.id > 0 && ft.glyphCount > 0) {
            SetTextureFilter(ft.texture, TEXTURE_FILTER_BILINEAR);
            r.fontTitle = ft;
            r.customTitle = true;
        }
    }

    r.sndSparo    = caricaPrimoSuonoDisponibile({ "assets/sound/shoot.wav",    "assets/sound/shoot.ogg"    }, r.hasSndSparo);
    r.sndErrore   = caricaPrimoSuonoDisponibile({ "assets/sound/errore.wav",   "assets/sound/errore.ogg"   }, r.hasSndErrore);
    r.sndMorso    = caricaPrimoSuonoDisponibile({ "assets/sound/morso.wav",    "assets/sound/morso.ogg"    }, r.hasSndMorso);
    r.sndPerfetta = caricaPrimoSuonoDisponibile({ "assets/sound/perfetta.wav", "assets/sound/perfetta.ogg" }, r.hasSndPerfetta);
    r.sndPowerup  = caricaPrimoSuonoDisponibile({ "assets/sound/powerup.wav",  "assets/sound/powerup.ogg"  }, r.hasSndPowerup);

    return r;
}

void rilasciaRisorseGUI(RisorseGUI& r) {
    if (r.customUI) UnloadFont(r.fontUI);
    if (r.customMono) UnloadFont(r.fontMono);
    if (r.customTitle) UnloadFont(r.fontTitle);
    if (r.hasSndSparo)    { UnloadSound(r.sndSparo);    r.hasSndSparo = false; }
    if (r.hasSndErrore)   { UnloadSound(r.sndErrore);   r.hasSndErrore = false; }
    if (r.hasSndMorso)    { UnloadSound(r.sndMorso);    r.hasSndMorso = false; }
    if (r.hasSndPerfetta) { UnloadSound(r.sndPerfetta); r.hasSndPerfetta = false; }
    if (r.hasSndPowerup)  { UnloadSound(r.sndPowerup);  r.hasSndPowerup = false; }

    r.customTitle = false;
    r.customUI = false;
    r.customMono = false;
}

void avviaCaricamento(StatoUI& ui) {
    ui.schermata = Schermata::CARICAMENTO;
    ui.caricaElapsed = 0.0f;
    ui.caricaDurata = DURATA_CARICAMENTO_SEC;
    g_indiceConsiglio = randomGen(0, NUM_CONSIGLI - 1);
    g_consiglioTimer = 0.0f;
    ui.consiglioCorrente = translator(g_consigli[g_indiceConsiglio], ui.config.lingua);
}

void aggiornaGUI(StatoUI& ui, const RisorseGUI& r, float dt) {

    processaEventiVisivi(ui, r);

    bool altPremuto = IsKeyDown(KEY_LEFT_ALT) || IsKeyDown(KEY_RIGHT_ALT);
    if (altPremuto && IsKeyPressed(KEY_ENTER)) {
        // Alternativa piu fluida su Windows/multi-monitor: ToggleBorderlessWindowed();
        ToggleFullscreen();
        return;
    }

    ui.tempoGlobale += dt;
    float w = static_cast<float>(GetScreenWidth());
    float h = static_cast<float>(GetScreenHeight());

    if (ui.schermata == Schermata::MENU) {
        if (g_mostraGuida) {
            Rectangle btn = pulsanteIndietroClassifica(w, h);
            bool hover = CheckCollisionPointRec(GetMousePosition(), btn);
            SetMouseCursor(hover ? MOUSE_CURSOR_POINTING_HAND : MOUSE_CURSOR_DEFAULT);
            if (IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_ENTER) || (hover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))) {
                SetMouseCursor(MOUSE_CURSOR_DEFAULT);
                g_mostraGuida = false;
            }
            return;
        }

        auto recs = rettangoliMenu(w, h);
        Vector2 mp = GetMousePosition();
        bool mouseSuVoce = false;
        for (int i = 0; i < NUM_VOCI_MENU; ++i) {
            if (CheckCollisionPointRec(mp, recs[static_cast<size_t>(i)])) {
                ui.menuPos = i;
                mouseSuVoce = true;
            }
        }
        SetMouseCursor(mouseSuVoce ? MOUSE_CURSOR_POINTING_HAND : MOUSE_CURSOR_DEFAULT);

        if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W)) {
            ui.menuPos = (ui.menuPos - 1 + NUM_VOCI_MENU) % NUM_VOCI_MENU;
        }
        if (IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S)) {
            ui.menuPos = (ui.menuPos + 1) % NUM_VOCI_MENU;
        }
        if (IsKeyPressed(KEY_ESCAPE)) {
            ui.chiudiApp = true;
            return;
        }

        int stepDir = 0;
        if (IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_A)) stepDir = -1;
        if (IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_D)) stepDir = 1;

        bool attiva = IsKeyPressed(KEY_ENTER) || (mouseSuVoce && IsMouseButtonPressed(MOUSE_BUTTON_LEFT));
        if (stepDir != 0) {
            if (ui.menuPos == 1) ui.config.difficoltaIniziale = ruotaDifficolta(ui.config.difficoltaIniziale, stepDir);
            else if (ui.menuPos == 2) ui.config.modalita = ruotaModalita(ui.config.modalita, stepDir);
            else if (ui.menuPos == IDX_ESTREMO) ui.estremo = !ui.estremo;
            else if (ui.menuPos == IDX_AUDIO) ui.audioAttivo = !ui.audioAttivo;
            else if (ui.menuPos == IDX_LINGUA)
                ui.config.lingua = (ui.config.lingua == LinguaTesto::ITALIANO) ? LinguaTesto::INGLESE : LinguaTesto::ITALIANO;
#if ABILITA_DEBUG
            else if (ui.menuPos == IDX_DEBUG) g_debugAttivo = !g_debugAttivo;
#endif
        } else if (attiva) {
            switch (ui.menuPos) {
                case 0:
                    SetMouseCursor(MOUSE_CURSOR_DEFAULT);
                    avviaCaricamento(ui);
                    break;
                case 1:
                    ui.config.difficoltaIniziale = ruotaDifficolta(ui.config.difficoltaIniziale, 1);
                    break;
                case 2:
                    ui.config.modalita = ruotaModalita(ui.config.modalita, 1);
                    break;
                case IDX_ESTREMO:
                    ui.estremo = !ui.estremo;
                    break;
                case IDX_CLASSIFICA:
                    SetMouseCursor(MOUSE_CURSOR_DEFAULT);
                    ui.classificaCache = caricaClassifica("classifica.csv");
                    ui.schermata = Schermata::CLASSIFICA;
                    break;
                case IDX_AUDIO:
                    ui.audioAttivo = !ui.audioAttivo;
                    break;
                case IDX_LINGUA:
                    ui.config.lingua = (ui.config.lingua == LinguaTesto::ITALIANO) ? LinguaTesto::INGLESE : LinguaTesto::ITALIANO;
                    break;
                case IDX_GUIDA:
                    SetMouseCursor(MOUSE_CURSOR_DEFAULT);
                    g_mostraGuida = true;
                    break;
#if ABILITA_DEBUG
                case IDX_DEBUG:
                    g_debugAttivo = !g_debugAttivo;
                    break;
#endif
                case IDX_ESCI:
                    ui.chiudiApp = true;
                    break;
            }
        }
    }
    else if (ui.schermata == Schermata::CARICAMENTO) {
        SetMouseCursor(MOUSE_CURSOR_DEFAULT);
        float dtClamp = std::clamp(dt, 0.0f, 0.1f);
        ui.caricaElapsed += dtClamp;
        g_consiglioTimer += dtClamp;

        if (ui.caricaElapsed >= ui.caricaDurata) {
            iniziaPartita(ui.gioco, ui.config, ui.estremo);
#if ABILITA_DEBUG
            applicaDebugPostStep(ui.gioco);
#endif
            ui.particelle.clear();
            ui.testiFluttuanti.clear();
            ui.raggi.clear();
            ui.shakeTimer = 0.0f;
            ui.flashTimer = 0.0f;
            ui.recoilPlayer = 0.0f;
            ui.hitZombie = 0.0f;
            ui.schermata = Schermata::GIOCO;
        } else if (g_consiglioTimer >= INTERVALLO_CONSIGLIO_SEC) {
            g_consiglioTimer -= INTERVALLO_CONSIGLIO_SEC;
            g_indiceConsiglio = (g_indiceConsiglio + 1) % NUM_CONSIGLI;
            ui.consiglioCorrente = translator(g_consigli[g_indiceConsiglio], ui.config.lingua);
        }
    }
    else if (ui.schermata == Schermata::GIOCO) {
        SetMouseCursor(MOUSE_CURSOR_DEFAULT);
        if (IsKeyPressed(KEY_ESCAPE)) {
            interrompiPartita(ui.gioco);
            passaAGameOver(ui);
            return;
        }
        if (IsKeyPressed(KEY_BACKSPACE)) {
            gestisciBackspacePartita(ui.gioco);
        }

#if ABILITA_DEBUG
        applicaDebugPreStep(ui.gioco);
#endif
        int key = GetCharPressed();
        while (key > 0 && !ui.gioco.terminata) {
            if (key >= 32 && key <= 126) {
                gestisciCaratterePartita(ui.gioco, static_cast<char>(key));
            }
            key = GetCharPressed();
        }

#if ABILITA_DEBUG
        applicaDebugPreStep(ui.gioco);
#endif
        aggiornaPartita(ui.gioco, static_cast<double>(dt));
#if ABILITA_DEBUG
        applicaDebugPostStep(ui.gioco);
#endif
        processaEventiVisivi(ui, r);
        aggiornaParticelle(ui, dt);

        if (ui.gioco.terminata) {
            passaAGameOver(ui);
        }
    }
    else if (ui.schermata == Schermata::CLASSIFICA) {
        Rectangle btn = pulsanteIndietroClassifica(w, h);
        bool hover = CheckCollisionPointRec(GetMousePosition(), btn);
        SetMouseCursor(hover ? MOUSE_CURSOR_POINTING_HAND : MOUSE_CURSOR_DEFAULT);
        if (IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_ENTER) || (hover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))) {
            SetMouseCursor(MOUSE_CURSOR_DEFAULT);
            ui.schermata = Schermata::MENU;
        }
    }
    else if (ui.schermata == Schermata::GAME_OVER) {
        bool salvaMode = (ui.eRecord && !ui.recordSalvato);
        Rectangle btn = pulsanteAzioneGameOver(w, h, salvaMode);
        bool hover = CheckCollisionPointRec(GetMousePosition(), btn);
        SetMouseCursor(hover ? MOUSE_CURSOR_POINTING_HAND : MOUSE_CURSOR_DEFAULT);
        bool clickBtn = hover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);

        if (salvaMode) {
            int key = GetCharPressed();
            while (key > 0) {
                if (key >= 32 && key <= 126 && key != ';' && key != ',' && ui.nomeInput.size() < 15) {
                    ui.nomeInput.push_back(static_cast<char>(key));
                }
                key = GetCharPressed();
            }
            if (IsKeyPressed(KEY_BACKSPACE) && !ui.nomeInput.empty()) {
                ui.nomeInput.pop_back();
            }
            if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_ESCAPE) || clickBtn) {
                RecordClassifica rec;
                rec.nome = (IsKeyPressed(KEY_ESCAPE) || trim(ui.nomeInput).empty())
                    ? translator(TestoID::LB_ANONIMO, ui.config.lingua)
                    : trim(ui.nomeInput);
                rec.punteggio = ui.ultimeStats.punteggio_finale;
                rec.wpm = ui.ultimeStats.wpm;
                rec.precisione = ui.ultimeStats.precisione;
                rec.livello = ui.ultimeStats.livello_raggiunto;
                rec.modalita = ui.ultimeStats.modalita;
                rec.data = dataOggi();
                ui.posizioneSalvata = aggiungiRecord(rec);
                ui.recordSalvato = true;
            }
        } else {
            if (IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_ENTER) || clickBtn) {
                SetMouseCursor(MOUSE_CURSOR_DEFAULT);
                ui.schermata = Schermata::MENU;
            }
        }
    }
}

void disegnaGUI(const StatoUI& ui, const RisorseGUI& r) {
    const LinguaTesto lingua = ui.config.lingua;
    float w = static_cast<float>(GetScreenWidth());
    float h = static_cast<float>(GetScreenHeight());

    BeginDrawing();
    disegnaSfondoGradiente(w, h, ui.tempoGlobale);

    switch (ui.schermata) {
        case Schermata::MENU:
            if (g_mostraGuida) {
                LayoutClassifica l = calcolaLayoutClassifica(w, h);
                disegnaGuida(r, w, h, lingua);
                disegnaPulsanteVisivo(r.fontUI, l.btnIndietro, translator(TestoID::BTN_INDIETRO, lingua), COL_CYAN, l.btnFontSize);
            } else {
                disegnaMenu(ui, r, w, h);
            }
            break;
        case Schermata::CARICAMENTO:
            disegnaCaricamento(ui, r, w, h);
            break;
        case Schermata::GIOCO:
            disegnaGioco(ui, r, w, h);
            break;
        case Schermata::CLASSIFICA: {
            LayoutClassifica l = calcolaLayoutClassifica(w, h);
            disegnaClassifica(ui, r, w, h);
            disegnaPulsanteVisivo(r.fontUI, l.btnIndietro, translator(TestoID::BTN_INDIETRO, lingua), COL_CYAN, l.btnFontSize);
            break;
        }
        case Schermata::GAME_OVER: {
            float s = scalaGameOver(w, h);
            disegnaGameOver(ui, r, w, h);
            bool salvaMode = (ui.eRecord && !ui.recordSalvato);
            disegnaPulsanteVisivo(r.fontUI, pulsanteAzioneGameOver(w, h, salvaMode),
                                  translator(salvaMode ? TestoID::BTN_SALVA_RECORD : TestoID::BTN_TORNA_MENU, lingua),
                                  salvaMode ? COL_GREEN : COL_CYAN, 19.0f * s);
            break;
        }
    }

    EndDrawing();
}