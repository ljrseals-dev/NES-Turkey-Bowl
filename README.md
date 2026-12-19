# NES Dual-Game Collection
## TURKEY BOWL: Jackson State Classic  +  WORLD FORGE: The Architect of Realms

Two complete 8-bit NES game engines + browser demos in one repository.

**Target ROM size:** ~768 KB – 1 MB (MMC1, 512 KB PRG + 256 KB CHR)

---

## Quick Start (Browser Demos)

Open these files in any modern browser for immediate playable demos:

- [`demos/turkey-bowl.html`](demos/turkey-bowl.html) — TURKEY BOWL
- [`demos/world-forge.html`](demos/world-forge.html) — WORLD FORGE

---

## 1. TURKEY BOWL: Jackson State Classic (1989)

Neighborhood Thanksgiving football on Jackson State University blue turf.

### Concept Art
![Gameplay](assets/images/gameplay_screenshot_v2.jpg)
![Poster](assets/images/merchandise_poster_v2.jpg)
![Bracket](assets/images/tournament_bracket.jpg)

### Engine Features (`src/templates/mmc1/`)
- 16 unique plays (including **FG SHORT** and **FG LONG**)
- Post-Dinner Stamina (“Food Coma”)
- Real-time audible
- 4-team tournament (Afternoon → Dusk → Floodlights)
- APU SFX + marching-band hype stubs
- Sprite-0 HUD split ready
- Large data tables for AI, rosters, cutscenes

### Controls
| Button | Action |
|--------|--------|
| D-Pad | Move / cycle plays |
| A | Snap / confirm / FG power |
| B | Juke / stiff-arm / FG power |
| SELECT | Audible |
| START | Pause / advance |

---

## 2. WORLD FORGE: The Architect of Realms (NES, ~1988)

An 8-bit action-adventure about rebuilding a shattered universe tile by tile.

### Concept Art
![Title](assets/images/worldforge/title_screen.png)
![Prologue](assets/images/worldforge/prologue_architect.jpg)
![Stage 1-1](assets/images/worldforge/stage_1_1_foothills.jpg)
![Boss](assets/images/worldforge/boss_void_behemoth.png)

### Engine Features (`src/worldforge/`)
- Full state machine: Title → Prologue → Explore → Boss → Ending
- Hero movement, jump, gravity, platforms
- Forge Hammer (restore tiles + combat)
- Tool cycling (Hammer / Chisel / Geosphere / Shield)
- Shadow Goblins + Void Orbs
- Void Behemoth boss with HP and projectiles
- Life, Forge Power, Score, invulnerability
- APU SFX

### Controls
| Button | Action |
|--------|--------|
| D-Pad | Move |
| A | Jump |
| B | Forge Hammer / restore |
| SELECT | Cycle tools |
| START | Pause / advance |

---

## Project Structure

```
turkey-bowl-jackson-state-classic/
├── README.md
├── LICENSE
├── config/mappers.yaml          # MMC1 512KB PRG / 256KB CHR
├── docs/
│   ├── ENGINE_PROMPT.md
│   └── GAME_CONCEPT.md
├── demos/                       # Playable HTML5 demos
│   ├── turkey-bowl.html
│   └── world-forge.html
├── assets/
│   ├── images/                  # All concept art
│   │   └── worldforge/
│   ├── chr/                     # (ready for tiles)
│   ├── nametables/
│   ├── music/
│   └── sfx/
└── src/
    ├── templates/mmc1/          # Turkey Bowl engine
    │   └── src/
    │       ├── main.c
    │       └── data_large.h
    └── worldforge/
        └── main_wf.c            # World Forge engine
```

---

## Building Real .nes ROMs

Requires **llvm-mos** or **cc65/ca65**.

```bash
# Example (llvm-mos)
cd src/templates/mmc1
mkdir build && cd build
cmake ..
make
# → turkey_bowl.nes
```

The C engines contain the full game logic. To finish the binaries you still need:
- CHR tile data (8×8 / 8×16)
- Nametable + attribute data
- OAM sprite drawing routines
- MMC1 bank-switch register writes
- Full NSF / APU music

The architecture, playbooks, AI tables, stamina, field goals, restoration mechanics, boss fights, and state machines are already implemented.

---

## License
MIT
