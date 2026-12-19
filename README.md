# TURKEY BOWL: Jackson State Classic + WORLD FORGE

Two NES games in one repository, designed to use a large MMC1 ROM budget (approaching 1 MB when full assets are linked).

## ROM Size Target
- **PRG:** 512 KB (32 × 16 KB banks)
- **CHR:** 256 KB (32 × 8 KB banks)
- **Total:** ~768 KB – 1 MB with complete graphics, music, and cutscene data
- Battery-backed 8 KB SRAM for records

This is intentional headroom. The current source + tables are small; the bank layout and placeholder arrays are sized so that real CHR tiles, NSF music, and AI tables will fill most of the 1 MB limit.

---

## 1. TURKEY BOWL: Jackson State Classic (1989)

Neighborhood Thanksgiving football on Jackson State University blue turf.

### 16 Unique Plays
| ID | Name         | Type   |
|----|--------------|--------|
| 0  | TOSS LEFT    | Run    |
| 1  | DIVE MID     | Run    |
| 2  | SWEEP RIGHT  | Run    |
| 3  | QB DRAW      | Run    |
| 4  | SLANT QUICK  | Pass   |
| 5  | CORNER POST  | Pass   |
| 6  | SCREEN RB    | Pass   |
| 7  | HAIL MARY    | Pass   |
| 8  | **FG SHORT** | Kick   |
| 9  | **FG LONG**  | Kick   |
|10  | PITCH LEFT   | Run    |
|11  | PITCH RIGHT  | Run    |
|12  | OUT ROUTE    | Pass   |
|13  | GO ROUTE     | Pass   |
|14  | ISO LEAD     | Run    |
|15  | FLAT PASS    | Pass   |

### Field Goals
- **FG SHORT** – high % inside ~35 yd
- **FG LONG** – lower % up to ~50 yd
- Hold/mash A/B during kick window to build power
- Success = +3 points

### Other systems
- Post-Dinner Stamina (Food Coma)
- Real-time audible
- 4-team tournament (Afternoon → Dusk → Floodlights)
- Full APU SFX banks + marching-band hype
- Sprite-0 locked HUD
- Large roster name tables + AI tendency tables

---

## 2. WORLD FORGE: The Architect of Realms (NES ~1988)

Companion action-adventure. The Apprentice Architect uses the Sacred Forge Hammer to rebuild shattered nametables and defeat the Void Behemoth.

Skeleton is included under `src/worldforge/`. Same MMC1 large-bank approach.

---

## Build
```bash
# Requires llvm-mos (or equivalent NES C toolchain)
cd src/templates/mmc1
mkdir build && cd build
cmake ..
make
# → turkey_bowl.nes  (size grows with real CHR/music assets)
```

## Controls (Turkey Bowl)
| Button  | Action                        |
|---------|-------------------------------|
| D-Pad   | Move / cycle 16 plays         |
| A       | Snap / confirm / kick power   |
| B       | Juke / stiff-arm / kick power |
| SELECT  | Audible                       |
| START   | Pause / advance               |

## Assets
`assets/images/` contains concept art, posters, and bracket screens.
`assets/chr/`, `nametables/`, `music/`, `sfx/` are ready for the large data that will push the ROM toward 1 MB.

## License
MIT
