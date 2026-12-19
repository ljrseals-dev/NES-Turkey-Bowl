/*
 * WORLD FORGE: The Architect of Realms
 * NES ~1988 8-bit Action-Adventure / World-Restoration Epic
 * MMC1 – large bank layout ready for near-1MB ROM
 *
 * Story: The Cosmic Forge has shattered. The Void Behemoth consumes the realms.
 * You, the Apprentice Architect, must rebuild the Nametables tile by tile
 * with the Sacred Forge Hammer and defeat the Void Behemoth.
 */

#include <stdint.h>
#include <stdbool.h>

/* ========== Hardware ========== */
#define PPU_CTRL   (*(volatile uint8_t*)0x2000)
#define PPU_MASK   (*(volatile uint8_t*)0x2001)
#define PPU_STATUS (*(volatile uint8_t*)0x2002)
#define PPU_SCROLL (*(volatile uint8_t*)0x2005)
#define OAM_DMA    (*(volatile uint8_t*)0x4014)

#define APU_PULSE1_CTRL   (*(volatile uint8_t*)0x4000)
#define APU_PULSE1_TIMERL (*(volatile uint8_t*)0x4002)
#define APU_PULSE1_TIMERH (*(volatile uint8_t*)0x4003)
#define APU_PULSE2_CTRL   (*(volatile uint8_t*)0x4004)
#define APU_PULSE2_TIMERL (*(volatile uint8_t*)0x4006)
#define APU_PULSE2_TIMERH (*(volatile uint8_t*)0x4007)
#define APU_TRI_CTRL      (*(volatile uint8_t*)0x4008)
#define APU_TRI_TIMERL    (*(volatile uint8_t*)0x400A)
#define APU_TRI_TIMERH    (*(volatile uint8_t*)0x400B)
#define APU_NOISE_CTRL    (*(volatile uint8_t*)0x400C)
#define APU_NOISE_PERIOD  (*(volatile uint8_t*)0x400E)
#define APU_NOISE_LEN     (*(volatile uint8_t*)0x400F)
#define APU_STATUS        (*(volatile uint8_t*)0x4015)
#define APU_FRAME         (*(volatile uint8_t*)0x4017)
#define PAD1              (*(volatile uint8_t*)0x4016)

#define BTN_A      0x80
#define BTN_B      0x40
#define BTN_SELECT 0x20
#define BTN_START  0x10
#define BTN_UP     0x08
#define BTN_DOWN   0x04
#define BTN_LEFT   0x02
#define BTN_RIGHT  0x01

/* ========== Game constants ========== */
#define MAX_LIFE       5
#define MAX_FORGE      99
#define MAX_ENEMIES    6
#define SCREEN_W       256
#define SCREEN_H       240

/* ========== States ========== */
typedef enum {
    WF_TITLE = 0,
    WF_PROLOGUE,
    WF_EXPLORE,
    WF_FORGE_MODE,      /* restoring a pedestal */
    WF_BOSS,
    WF_ENDING,
    WF_GAMEOVER
} WFState;

typedef enum {
    TOOL_HAMMER = 0,
    TOOL_CHISEL,
    TOOL_GEOSPHERE,
    TOOL_SHIELD
} Tool;

typedef struct {
    int16_t x, y;
    int8_t  vx, vy;
    uint8_t on_ground;
    uint8_t facing;     /* 0=left 1=right */
    uint8_t anim;
} Hero;

typedef struct {
    int16_t x, y;
    int8_t  vx;
    uint8_t type;       /* 0=shadow goblin, 1=void orb, 2=behemoth projectile */
    uint8_t hp;
    uint8_t active;
} Enemy;

/* ========== Globals ========== */
WFState  wf_state = WF_TITLE;
Hero     hero;
Enemy    enemies[MAX_ENEMIES];
uint8_t  life = MAX_LIFE;
uint8_t  forge_power = 0;
uint16_t score = 0;
uint8_t  world = 1, stage = 1;
uint8_t  current_tool = TOOL_HAMMER;
uint8_t  tiles_restored = 0;
uint8_t  boss_hp = 12;
uint8_t  pad, pad_prev;
uint8_t  sfx_timer;
const uint16_t* sfx_ptr;
uint16_t scroll_x = 0;
uint8_t  invuln = 0;        /* invulnerability frames after hit */

/* Simple SFX period tables */
static const uint16_t SFX_JUMP[]   = {0x180, 0x140, 0x100, 0};
static const uint16_t SFX_HAMMER[] = {0x220, 0x1A0, 0x120, 0};
static const uint16_t SFX_HIT[]    = {0x300, 0x280, 0};
static const uint16_t SFX_PICKUP[] = {0x0C0, 0x0A0, 0x080, 0};
static const uint16_t SFX_BOSS[]   = {0x400, 0x380, 0x300, 0x280, 0};

/* ========== APU ========== */
void apu_init(void) {
    APU_STATUS = 0x0F;
    APU_FRAME  = 0x40;
    APU_PULSE1_CTRL = APU_PULSE2_CTRL = APU_TRI_CTRL = APU_NOISE_CTRL = 0;
}

void sfx_play(const uint16_t* seq) {
    sfx_ptr = seq;
    sfx_timer = 0;
}

void sfx_update(void) {
    if (!sfx_ptr) return;
    if (sfx_timer == 0) {
        uint16_t p = *sfx_ptr++;
        if (p == 0) { APU_PULSE1_CTRL = 0; sfx_ptr = 0; return; }
        APU_PULSE1_CTRL   = 0x8F;
        APU_PULSE1_TIMERL = (uint8_t)p;
        APU_PULSE1_TIMERH = (uint8_t)((p >> 8) & 7) | 8;
        sfx_timer = 3;
    } else sfx_timer--;
}

void music_title(void) {
    APU_TRI_CTRL = 0x81;
    APU_TRI_TIMERL = 0x50;
    APU_TRI_TIMERH = 0x08;
    APU_PULSE2_CTRL = 0x9A;
    APU_PULSE2_TIMERL = 0x70;
    APU_PULSE2_TIMERH = 0x08;
}

void music_stop(void) {
    APU_TRI_CTRL = 0;
    APU_PULSE2_CTRL = 0;
}

/* ========== Input ========== */
uint8_t read_pad(void) {
    PAD1 = 1; PAD1 = 0;
    uint8_t v = 0;
    for (uint8_t i = 0; i < 8; i++)
        v = (v << 1) | (PAD1 & 1);
    return v;
}

/* ========== Helpers ========== */
void spawn_enemies_stage1(void) {
    /* Shadow goblins and void orbs for Stage 1-1 */
    enemies[0] = (Enemy){180, 160, -1, 0, 2, 1};
    enemies[1] = (Enemy){220, 120,  1, 1, 1, 1};
    enemies[2] = (Enemy){300, 160, -1, 0, 2, 1};
    enemies[3] = (Enemy){380, 100,  1, 1, 1, 1};
    enemies[4].active = 0;
    enemies[5].active = 0;
}

void reset_hero(void) {
    hero.x = 40;
    hero.y = 160;
    hero.vx = hero.vy = 0;
    hero.on_ground = 1;
    hero.facing = 1;
    hero.anim = 0;
    invuln = 0;
}

void init_game(void) {
    life = MAX_LIFE;
    forge_power = 0;
    score = 0;
    world = 1; stage = 1;
    tiles_restored = 0;
    boss_hp = 12;
    current_tool = TOOL_HAMMER;
    scroll_x = 0;
    reset_hero();
    spawn_enemies_stage1();
}

/* Simple ground collision (flat + platforms placeholder) */
uint8_t on_solid(int16_t x, int16_t y) {
    /* Very simplified: ground at y >= 176, a few platform bands */
    if (y >= 176) return 1;
    if (y >= 120 && y <= 128 && x > 100 && x < 180) return 1; /* mid platform */
    if (y >= 80  && y <= 88  && x > 200 && x < 280) return 1;
    return 0;
}

void update_hero(void) {
    /* Horizontal */
    if (pad & BTN_LEFT)  { hero.vx = -2; hero.facing = 0; }
    else if (pad & BTN_RIGHT) { hero.vx =  2; hero.facing = 1; }
    else hero.vx = 0;

    hero.x += hero.vx;
    if (hero.x < 8) hero.x = 8;

    /* Scroll when near right edge */
    if (hero.x > 180) {
        scroll_x += (hero.x - 180);
        hero.x = 180;
    }

    /* Jump */
    if ((pad & BTN_A) && !(pad_prev & BTN_A) && hero.on_ground) {
        hero.vy = -6;
        hero.on_ground = 0;
        sfx_play(SFX_JUMP);
    }

    /* Gravity */
    hero.vy += 1;
    if (hero.vy > 6) hero.vy = 6;
    hero.y += hero.vy;

    /* Ground check */
    if (on_solid(hero.x, hero.y + 16)) {
        hero.y = (hero.y + 16) & ~0x0F; /* snap */
        if (hero.y > 176) hero.y = 176;
        hero.vy = 0;
        hero.on_ground = 1;
    } else {
        hero.on_ground = 0;
    }

    /* Hammer / restore (B) */
    if ((pad & BTN_B) && !(pad_prev & BTN_B)) {
        sfx_play(SFX_HAMMER);
        forge_power++;
        if (forge_power > MAX_FORGE) forge_power = MAX_FORGE;

        /* Restore tiles when near a pedestal zone (simplified) */
        if (hero.x > 140 && hero.x < 170 && hero.y > 140) {
            tiles_restored += 4;
            score += 50;
            sfx_play(SFX_PICKUP);
        }

        /* Damage nearby enemies */
        for (uint8_t i = 0; i < MAX_ENEMIES; i++) {
            if (!enemies[i].active) continue;
            int16_t dx = enemies[i].x - hero.x;
            if (dx < 0) dx = -dx;
            int16_t dy = enemies[i].y - hero.y;
            if (dy < 0) dy = -dy;
            if (dx < 24 && dy < 24) {
                if (enemies[i].hp > 0) enemies[i].hp--;
                if (enemies[i].hp == 0) {
                    enemies[i].active = 0;
                    score += 100;
                    sfx_play(SFX_HIT);
                }
            }
        }
    }

    /* Tool cycle */
    if ((pad & BTN_SELECT) && !(pad_prev & BTN_SELECT)) {
        current_tool = (current_tool + 1) & 3;
    }

    if (invuln) invuln--;
}

void update_enemies(void) {
    for (uint8_t i = 0; i < MAX_ENEMIES; i++) {
        if (!enemies[i].active) continue;
        enemies[i].x += enemies[i].vx;

        /* Bounce */
        if (enemies[i].x < 16 || enemies[i].x > 400) enemies[i].vx = -enemies[i].vx;

        /* Collision with hero */
        if (invuln) continue;
        int16_t dx = enemies[i].x - hero.x;
        if (dx < 0) dx = -dx;
        int16_t dy = enemies[i].y - hero.y;
        if (dy < 0) dy = -dy;
        if (dx < 16 && dy < 16) {
            if (life > 0) life--;
            invuln = 60;
            sfx_play(SFX_HIT);
            if (life == 0) wf_state = WF_GAMEOVER;
        }
    }
}

void update_boss(void) {
    /* Simplified Void Behemoth pattern */
    static uint8_t boss_timer = 0;
    boss_timer++;

    if ((pad & BTN_B) && !(pad_prev & BTN_B) && forge_power >= 5) {
        forge_power -= 5;
        if (boss_hp > 0) boss_hp--;
        sfx_play(SFX_HAMMER);
        if (boss_hp == 0) {
            score += 5000;
            wf_state = WF_ENDING;
            sfx_play(SFX_BOSS);
        }
    }

    /* Occasional projectile (reuse enemy slot) */
    if ((boss_timer & 0x3F) == 0) {
        for (uint8_t i = 0; i < MAX_ENEMIES; i++) {
            if (!enemies[i].active) {
                enemies[i].x = 200;
                enemies[i].y = 100;
                enemies[i].vx = -2;
                enemies[i].type = 2;
                enemies[i].hp = 1;
                enemies[i].active = 1;
                break;
            }
        }
    }
    update_enemies();
}

/* ========== Main ========== */
void wait_vblank(void) {
    while (PPU_STATUS & 0x80) {}
    while (!(PPU_STATUS & 0x80)) {}
}

void main(void) {
    PPU_CTRL = 0x80;
    PPU_MASK = 0x1E;
    apu_init();
    music_title();

    while (1) {
        wait_vblank();
        PPU_SCROLL = (uint8_t)(scroll_x & 0xFF);
        PPU_SCROLL = 0;

        pad_prev = pad;
        pad = read_pad();
        sfx_update();

        switch (wf_state) {
            case WF_TITLE:
                if ((pad & BTN_START) && !(pad_prev & BTN_START)) {
                    music_stop();
                    wf_state = WF_PROLOGUE;
                }
                break;

            case WF_PROLOGUE:
                /* Advance on A or Start */
                if ((pad & (BTN_A | BTN_START)) && !(pad_prev & (BTN_A | BTN_START))) {
                    init_game();
                    wf_state = WF_EXPLORE;
                }
                break;

            case WF_EXPLORE:
                update_hero();
                update_enemies();
                /* Advance to boss when enough tiles restored */
                if (tiles_restored >= 40) {
                    boss_hp = 12;
                    wf_state = WF_BOSS;
                    scroll_x = 0;
                    reset_hero();
                    for (uint8_t i = 0; i < MAX_ENEMIES; i++) enemies[i].active = 0;
                }
                break;

            case WF_BOSS:
                update_hero();
                update_boss();
                break;

            case WF_ENDING:
            case WF_GAMEOVER:
                if ((pad & BTN_START) && !(pad_prev & BTN_START)) {
                    wf_state = WF_TITLE;
                    music_title();
                }
                break;

            default: break;
        }
    }
}
