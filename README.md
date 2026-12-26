# Typing of the Dead

A fast-paced, dark-arcade typing survival game built with **C++17** and **Raylib**. Type words and sentences accurately before the approaching zombie reaches you or the timer runs out.

![Language](https://img.shields.io/badge/Language-C%2B%2B17-blue.svg)
![Library](https://img.shields.io/badge/Graphics-Raylib-green.svg)
![Localization](https://img.shields.io/badge/Languages-IT%20%7C%20EN-orange.svg)
![License](https://img.shields.io/badge/License-MIT-lightgrey.svg)

---

## Features

- **Arcade-Style Typing Combat**: Real-time character-by-character validation with laser beam effects, recoil animations, screen shake, particle bursts, and floating feedback text.
- **No Backspace Policy**: Mistakes force you to keep moving forward, resetting your combo, deducting points/time, and pushing the zombie closer.
- **Bilingual Support (IT / EN)**: Full UI localization (`local.hpp` / `local.cpp`) and bilingual word/sentence CSV databases (`parole.csv`, `frasi.csv`) switchable directly from the main menu.
- **Persistent Top 10 Leaderboard**: Local CSV-based leaderboard (`classifica.csv`) tracking player name, score, WPM, accuracy percentage, level reached, game mode, and date.
- **Dynamic Audio & Fonts**: Automatic loading of custom TrueType fonts (with system fallbacks) and sound effects (`shoot`, `errore`, `morso`, `perfetta`, `powerup`), plus an audio toggle.
- **Smooth Loading Screen**: Non-skippable loading sequence featuring a live duel preview and rotating gameplay hints with smoothstep fade transitions.
- **Compile-Time Debug Mode**: Optional debug mode (`-DABILITA_DEBUG=1`) providing infinite lives and time (with leaderboard submission automatically disabled).

---

## Game Modes

| Mode | Starting Lives | Starting Time | Levels | Special Rules |
| :--- | :---: | :---: | :---: | :--- |
| **Arcade** | 5 | 120s | 90 (99 w/ Extreme) | Standard progression to victory. |
| **Survival** | 3 | 90s | Endless | Faster zombies; survive as long as possible. |
| **Perfect** | 1 | 120s | Endless | A single typing mistake ends the run immediately. |

### Extreme Mode (Levels 90–99)
Can be toggled in the main menu. When enabled, levels 90 to 99 switch from dictionary words/sentences to **random character sequences** (15–28 characters long).

---

## Special Words (Available from Level 2)

Completing a special word **without errors** activates its bonus effect:

- **`[FREEZE]` (Cyan)**: Freezes both the countdown timer and the zombie for **5 seconds**.
- **`[HEAL]` (Green)**: Restores **+1 life** (when below max lives).
- **`[GOLD]` (Yellow)**: **Doubles** the point bonus for the completed word.

---

## Scoring & Penalties

- **Correct keystroke**: `+1 pt`
- **Flawless word/sentence**: Increments combo (`combo + 1`), awards `length × combo` bonus points, and adds `+length` seconds to the timer.
- **Typing error**: Resets combo to `0`, advances the zombie by `0.7s`, and applies difficulty-based penalties:

| Difficulty | Point Penalty | Time Penalty |
| :--- | :---: | :---: |
| **Easy** | `-3 pts` | `-2s` |
| **Medium** | `-6 pts` | `-4s` |
| **Hard** | `-9 pts` | `-6s` |
| **Extreme** | `-15 pts` | `-8s` |

- **Zombie Bite** (zombie reaches player): `-1 life` and combo reset.

---

## Controls

- **Keyboard**: Type characters directly to shoot the zombie (`Backspace` is disabled in gameplay).
- **`ESC`**: Immediately end the current match / go back from submenus / exit from the main menu.
- **`Alt + Enter`**: Toggle fullscreen mode.
- **Arrow Keys / `WASD` / Mouse**: Navigate the main menu and adjust settings.

---

## Project Structure

```text
├── main.cpp              # Entry point and main Raylib loop
├── gui.hpp / gui.cpp     # Rendering, menus, animations, audio, HUD, leaderboard & guide
├── gioco.hpp / gioco.cpp # Core game loop, combat logic, difficulty scaling & stats
├── listaparole.hpp/.cpp  # Bilingual CSV loader with UTF-8 BOM & header filtering
├── local.hpp / local.cpp # IT/EN translation dictionary (TestoID enum)
├── utility.hpp / .cpp    # Helpers, RNG, formatting & leaderboard CSV persistence
├── parole.csv            # Bilingual word list (col 1: Italian, col 2: English)
├── frasi.csv             # Bilingual sentence list (col 1: Italian, col 2: English)
├── classifica.csv        # Saved Top 10 leaderboard (generated automatically)
└── assets/
    ├── font/
    │   └── Nosifer-Regular.ttf
    └── sound/
        ├── shoot.wav (.ogg)
        ├── errore.wav (.ogg)
        ├── morso.wav (.ogg)
        ├── perfetta.wav (.ogg)
        └── powerup.wav (.ogg)
```

---

## Building & Running

### Prerequisites
- A C++17-compatible compiler (`g++`, `clang++`, or MSVC)
- **Raylib** installed and properly linked

### Compile (Linux / macOS)
```bash
g++ -std=c++17 main.cpp gui.cpp gioco.cpp listaparole.cpp local.cpp utility.cpp \
    -o typing_of_the_dead -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
```

### Compile (Windows with MinGW)
```bash
g++ -std=c++17 main.cpp gui.cpp gioco.cpp listaparole.cpp local.cpp utility.cpp \
    -o typing_of_the_dead.exe -lraylib -lopengl32 -lgdi32 -lwinmm
```

### Optional: Enable Debug Menu Entry
Add `-DABILITA_DEBUG=1` to the compiler command to expose the **DEBUG** toggle in the main menu (infinite lives & time, leaderboard disabled).

### Run
Make sure `parole.csv`, `frasi.csv`, and the `assets/` folder are in the same working directory as the executable:
```bash
./typing_of_the_dead
```

---

## Custom Word & Sentence Databases

Both `parole.csv` and `frasi.csv` support either `;` or `,` as column delimiters, optional headers (`testo_ita;testo_eng`, `it;en`, etc.), and UTF-8 BOM stripping:

```csv
testo_ita;testo_eng
zombi;zombie
sopravvivenza;survival
```

---

## License

This project is released under the **MIT License**.