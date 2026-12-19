/*
 * WORLD FORGE: The Architect of Realms (NES, ~1988 style)
 * Companion game in the same repo. MMC1, large data ready.
 * Apprentice Architect rebuilds shattered nametables with the Sacred Forge Hammer.
 */
#include <stdint.h>
#include <stdbool.h>

#define PPU_CTRL   (*(volatile uint8_t*)0x2000)
#define PPU_MASK   (*(volatile uint8_t*)0x2001)
#define PPU_STATUS (*(volatile uint8_t*)0x2002)
#define PPU_SCROLL (*(volatile uint8_t*)0x2005)
#define APU_STATUS (*(volatile uint8_t*)0x4015)
#define PAD1       (*(volatile uint8_t*)0x4016)

#define BTN_A 0x80
#define BTN_START 0x10

typedef enum { WF_TITLE, WF_EXPLORE, WF_FORGE, WF_BOSS, WF_ENDING } WFState;

WFState wf_state = WF_TITLE;
uint8_t hammer_power = 0;
uint16_t tiles_restored = 0;

uint8_t read_pad(void) {
    PAD1 = 1; PAD1 = 0;
    uint8_t v = 0;
    for (uint8_t i = 0; i < 8; i++) v = (v << 1) | (PAD1 & 1);
    return v;
}

void wait_vblank(void) {
    while (!(PPU_STATUS & 0x80)) {}
}

void main(void) {
    PPU_CTRL = 0x80;
    PPU_MASK = 0x1E;
    APU_STATUS = 0x0F;

    while (1) {
        wait_vblank();
        uint8_t pad = read_pad();

        switch (wf_state) {
            case WF_TITLE:
                if (pad & BTN_START) wf_state = WF_EXPLORE;
                break;
            case WF_EXPLORE:
                if (pad & BTN_A) {
                    hammer_power++;
                    tiles_restored += 4;
                    if (tiles_restored > 200) wf_state = WF_BOSS;
                }
                break;
            case WF_BOSS:
                if (pad & BTN_A && hammer_power > 20) wf_state = WF_ENDING;
                break;
            case WF_ENDING:
                break;
            default: break;
        }
        PPU_SCROLL = 0; PPU_SCROLL = 0;
    }
}
