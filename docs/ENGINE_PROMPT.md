# Full Engine Prompt (apple-cider / nes-worldforge)

**TITLE:** TURKEY BOWL: JACKSON STATE CLASSIC (NES / MMC1 Mapper)

**STYLE:** Authentic 1989 8-bit side-scrolling arcade football, inspired by and expanding beyond Tecmo Bowl.

**SETTING:** Jackson State University field (blue turf, Tiger midfield logo, autumn bleachers, neighborhood Thanksgiving crowd).

## CORE ENGINE UPGRADES (BEYOND TECMO BOWL)

### 1. Expanded Playbook & Audibles
- Replace the rigid 4-play grid with 8 selectable plays per side (4 Run, 4 Pass) plus 1 real-time pre-snap audible triggered with SELECT.
- Maintain instant snap-and-go responsiveness: players pick a play simultaneously on a split bottom HUD so neither couch co-op player can screen-peek.

### 2. Physics, Momentum & "Post-Dinner Stamina"
- Each player sprite tracks Speed, Acceleration, Tackle-Break, and a custom Stamina meter ("Food Coma" factor from Thanksgiving dinner).
- High-speed jukes and stiff-arms (B button) drain stamina; calling a short timeout or rotating neighborhood substitutes restores burst speed.

### 3. Tournament Rounds & Dynamic Lighting
- 4-team single-elimination bracket:
  - Semifinal A (Afternoon Sun)
  - Semifinal B (Dusk)
  - Turkey Bowl Final (4th-Quarter Stadium Floodlights)
- Stamina partially recovers between rounds; Overtime sudden-death caps stamina recovery for dramatic late drives.

### 4. Sprite Multiplexing & Cutscene Engine
- 9v9 on-field action with flicker-managed sprite cycling so offensive and defensive lines stay readable.
- Trigger brief, skippable 2-tile-high dramatic pixel cutscenes for big events: Diving Interceptions, Broken Tackles ("UNSTOPPABLE!"), Touchdowns, and the post-game Trophy Ceremony.

### 5. Neighborhood Roster & Audio
- 4 playable neighborhood teams representing different blocks and generations (e.g., "Lynch St. Legends", "Westside Uncs", "The Varsity Kids", "JSU Alumni").
- Upbeat chiptune pulse-wave marching band cadence and drumline percussion between plays (inspired by classic HBCU band energy).

## CONTROLS
- **D-Pad:** Move player / Aim pass / Cycle playbook cursor
- **A Button:** Snap ball / Throw pass / Sprint dive tackle
- **B Button:** Cycle receiver / Stiff-arm or Juke / Switch defender
- **SELECT:** Pre-snap audible / Jump on defense
- **START:** Pause / Substitution menu
