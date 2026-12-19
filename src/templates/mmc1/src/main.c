/*
 * TURKEY BOWL: Jackson State Classic
 * Full engine targeting near-1 MB ROM (MMC1 512 KB PRG + 256 KB CHR)
 * 16 unique plays, 2 field goals, full APU, tournament, large data tables
 */

#include <stdint.h>
#include <stdbool.h>
#include "data_large.h"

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

#define BTN_A 0x80
#define BTN_B 0x40
#define BTN_SELECT 0x20
#define BTN_START 0x10
#define BTN_UP 0x08
#define BTN_DOWN 0x04
#define BTN_LEFT 0x02
#define BTN_RIGHT 0x01

#define NUM_PLAYERS 9
#define MAX_STAMINA 100
#define JUKE_COST 12
#define FIELD_WIDTH 1024
#define FG_RANGE_SHORT 280
#define FG_RANGE_LONG 420
#define PF_PASS 0x01
#define PF_FG 0x10

typedef enum {
    ST_TITLE, ST_BRACKET, ST_PLAY_SELECT, ST_PRE_SNAP, ST_ACTIVE,
    ST_FG_ATTEMPT, ST_CUTSCENE, ST_TD, ST_FG_GOOD, ST_FG_MISS,
    ST_ROUND_OVER, ST_CHAMPION
} GameState;

typedef enum { STAGE_SEMI_A, STAGE_SEMI_B, STAGE_FINAL } Stage;

typedef struct {
    int16_t x; uint8_t y; int8_t vx, vy;
    uint8_t speed, stamina, power, flags;
} Player;

GameState state = ST_TITLE;
Stage stage = STAGE_SEMI_A;
uint8_t home_score, away_score, quarter;
uint16_t clock_sec, scroll_x;
uint8_t sel_play, audible_used, home_team, away_team;
uint8_t pad, pad_prev, sfx_timer, fg_timer, fg_power, fg_success;
const uint16_t* sfx_ptr;
Player off[NUM_PLAYERS], def[NUM_PLAYERS];

/* APU */
void apu_init(void) {
    APU_STATUS = 0x0F; APU_FRAME = 0x40;
    APU_PULSE1_CTRL = APU_PULSE2_CTRL = APU_TRI_CTRL = APU_NOISE_CTRL = 0;
}
void sfx_play(const uint16_t* seq) { sfx_ptr = seq; sfx_timer = 0; }
void sfx_update(void) {
    if (!sfx_ptr) return;
    if (sfx_timer == 0) {
        uint16_t p = *sfx_ptr++;
        if (p == 0) { APU_PULSE1_CTRL = 0; sfx_ptr = 0; return; }
        APU_PULSE1_CTRL = 0x8F;
        APU_PULSE1_TIMERL = (uint8_t)p;
        APU_PULSE1_TIMERH = (uint8_t)((p >> 8) & 7) | 8;
        sfx_timer = 4;
    } else sfx_timer--;
}
void sfx_noise_hit(void) {
    APU_NOISE_CTRL = 0x0F; APU_NOISE_PERIOD = 0x08; APU_NOISE_LEN = 0x10;
}
void music_hype_start(void) {
    APU_TRI_CTRL = 0x81; APU_TRI_TIMERL = 0x40; APU_TRI_TIMERH = 0x08;
    APU_PULSE2_CTRL = 0x9F; APU_PULSE2_TIMERL = 0x60; APU_PULSE2_TIMERH = 0x08;
}
void music_stop(void) { APU_TRI_CTRL = 0; APU_PULSE2_CTRL = 0; }

uint8_t read_pad(void) {
    PAD1 = 1; PAD1 = 0;
    uint8_t v = 0;
    for (uint8_t i = 0; i < 8; i++) v = (v << 1) | (PAD1 & 1);
    return v;
}

void setup_stage(Stage s) {
    stage = s; home_score = away_score = 0; quarter = 1; clock_sec = 180;
    scroll_x = 0; sel_play = 0; audible_used = 0; fg_timer = fg_power = 0;
    switch (s) {
        case STAGE_SEMI_A: home_team = 0; away_team = 1; break;
        case STAGE_SEMI_B: home_team = 2; away_team = 3; break;
        case STAGE_FINAL:  home_team = 0; away_team = 2; break;
    }
    for (uint8_t i = 0; i < NUM_PLAYERS; i++) {
        off[i].stamina = MAX_STAMINA; off[i].speed = (i==0)?3:2; off[i].power = 8;
        off[i].x = 200 + i*12; off[i].y = 80 + (i&3)*8; off[i].flags = 0;
        def[i].stamina = MAX_STAMINA; def[i].speed = 2; def[i].power = 9;
        def[i].x = 400 + i*10; def[i].y = 80 + (i&3)*8; def[i].flags = 0;
    }
    off[0].flags = 1;
}

void recover_stamina(void) {
    for (uint8_t i = 0; i < NUM_PLAYERS; i++) {
        if (off[i].stamina < 85) off[i].stamina += 15;
        if (def[i].stamina < 85) def[i].stamina += 15;
    }
}

bool can_attempt_fg(uint8_t id) {
    if (!(PLAYBOOK_FULL[id].flags & PF_FG)) return false;
    if (id == 8) return scroll_x < FG_RANGE_SHORT;
    if (id == 9) return scroll_x < FG_RANGE_LONG;
    return false;
}

uint8_t calc_fg_success(uint8_t id, uint8_t power) {
    int8_t base = (id == 8) ? 75 : 45;
    base += PLAYBOOK_FULL[id].success_mod;
    if (scroll_x < 120) base += 15;
    else if (scroll_x > 300) base -= 20;
    base += (power >> 2);
    if (base > 95) base = 95;
    if (base < 15) base = 15;
    uint8_t roll = (uint8_t)((clock_sec ^ scroll_x ^ power) & 0x7F);
    return (roll < (uint8_t)base) ? 1 : 0;
}

void start_fg_attempt(void) {
    state = ST_FG_ATTEMPT; fg_timer = 45; fg_power = 30;
    music_stop(); sfx_play(SFX_BANK_FG);
}

void do_fg_attempt(void) {
    if (pad & (BTN_A|BTN_B)) { if (fg_power < 100) fg_power += 2; }
    if (fg_timer) { fg_timer--; return; }
    fg_success = calc_fg_success(sel_play, fg_power);
    if (fg_success) {
        home_score += 3; state = ST_FG_GOOD; sfx_play(SFX_BANK_TD);
    } else {
        state = ST_FG_MISS; sfx_play(SFX_BANK_WHISTLE); sfx_noise_hit();
    }
}

void do_play_select(void) {
    if ((pad & BTN_RIGHT) && !(pad_prev & BTN_RIGHT))
        sel_play = (sel_play + 1) % NUM_PLAYS_FULL;
    if ((pad & BTN_LEFT) && !(pad_prev & BTN_LEFT))
        sel_play = (sel_play + NUM_PLAYS_FULL - 1) % NUM_PLAYS_FULL;
    if ((pad & BTN_A) && !(pad_prev & BTN_A)) {
        audible_used = 0;
        if (PLAYBOOK_FULL[sel_play].flags & PF_FG) {
            if (can_attempt_fg(sel_play)) start_fg_attempt();
            else sfx_play(SFX_BANK_WHISTLE);
        } else {
            state = ST_PRE_SNAP; sfx_play(SFX_BANK_SNAP);
        }
    }
}

void do_pre_snap(void) {
    if ((pad & BTN_SELECT) && !audible_used) {
        sel_play = (sel_play + 4) % 8; /* audible among first 8 */
        audible_used = 1; sfx_play(SFX_BANK_SNAP);
    }
    if ((pad & BTN_A) && !(pad_prev & BTN_A)) {
        state = ST_ACTIVE; music_stop(); sfx_play(SFX_BANK_WHISTLE);
    }
}

void do_active(void) {
    Player* c = &off[0];
    uint8_t spd = (c->stamina > 25) ? c->speed : 1;
    if (pad & BTN_RIGHT) { c->x += spd; scroll_x += spd; }
    if (pad & BTN_LEFT)  { c->x -= spd; if (scroll_x > spd) scroll_x -= spd; }
    if (pad & BTN_UP) c->y -= spd;
    if (pad & BTN_DOWN) c->y += spd;
    if (PLAYBOOK_FULL[sel_play].flags & PF_PASS) c->x += 1;
    if ((pad & BTN_B) && !(pad_prev & BTN_B) && c->stamina >= JUKE_COST) {
        c->stamina -= JUKE_COST; c->power += 2; sfx_play(SFX_BANK_SNAP);
    }
    if (c->x > FIELD_WIDTH - 64) {
        home_score += 6; state = ST_TD; sfx_play(SFX_BANK_TD); sfx_noise_hit();
    }
}

void wait_vblank(void) {
    while (PPU_STATUS & 0x80) {}
    while (!(PPU_STATUS & 0x80)) {}
}
void hud_split(void) {
    while (PPU_STATUS & 0x40) {}
    while (!(PPU_STATUS & 0x40)) {}
}

void main(void) {
    PPU_CTRL = 0x80; PPU_MASK = 0x1E;
    apu_init();
    setup_stage(STAGE_SEMI_A);

    while (1) {
        wait_vblank();
        PPU_SCROLL = (uint8_t)(scroll_x & 0xFF); PPU_SCROLL = 0;
        pad_prev = pad; pad = read_pad();
        sfx_update();

        switch (state) {
            case ST_TITLE:
                if ((pad & BTN_START) && !(pad_prev & BTN_START)) {
                    state = ST_BRACKET; music_hype_start();
                }
                break;
            case ST_BRACKET:
                if ((pad & BTN_A) && !(pad_prev & BTN_A)) {
                    state = ST_PLAY_SELECT; music_stop();
                }
                break;
            case ST_PLAY_SELECT: do_play_select(); break;
            case ST_PRE_SNAP: do_pre_snap(); break;
            case ST_ACTIVE: do_active(); break;
            case ST_FG_ATTEMPT: do_fg_attempt(); break;
            case ST_TD: case ST_FG_GOOD: case ST_FG_MISS: case ST_CUTSCENE:
                if ((pad & (BTN_A|BTN_START)) && !(pad_prev & (BTN_A|BTN_START)))
                    state = ST_PLAY_SELECT;
                break;
            case ST_ROUND_OVER:
                recover_stamina();
                if ((pad & BTN_START) && !(pad_prev & BTN_START)) {
                    if (stage == STAGE_FINAL) { state = ST_CHAMPION; sfx_play(SFX_BANK_TD); }
                    else { stage++; setup_stage(stage); state = ST_PLAY_SELECT; }
                }
                break;
            case ST_CHAMPION: break;
        }
        hud_split();
        PPU_SCROLL = 0; PPU_SCROLL = 0;
    }
}
