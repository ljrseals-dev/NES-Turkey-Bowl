/* data_large.h — Large static tables to utilize near-1MB ROM budget
 * These are placeholders that become real when CHR / audio assets are linked.
 * Keep under control with bank switching (MMC1).
 */

#ifndef DATA_LARGE_H
#define DATA_LARGE_H

#include <stdint.h>

/* Expanded playbook – 16 plays */
#define NUM_PLAYS_FULL 16

typedef struct {
    uint8_t id;
    uint8_t flags;      /* PF_PASS, PF_FG, direction, deep */
    uint8_t power;
    uint8_t stamina_cost;
    uint8_t success_mod;
    char    name[14];
} PlayFull;

/* 16 unique plays */
static const PlayFull PLAYBOOK_FULL[NUM_PLAYS_FULL] = {
    { 0, 0x02, 10, 4,  0, "TOSS LEFT"},
    { 1, 0x00, 12, 6,  0, "DIVE MID"},
    { 2, 0x04,  9, 5,  0, "SWEEP RIGHT"},
    { 3, 0x00,  8, 8,  0, "QB DRAW"},
    { 4, 0x01, 11, 3,  0, "SLANT QUICK"},
    { 5, 0x09, 13, 7,  0, "CORNER POST"},
    { 6, 0x01, 10, 4,  0, "SCREEN RB"},
    { 7, 0x09, 15,10,  0, "HAIL MARY"},
    { 8, 0x10, 14, 5, 15, "FG SHORT"},
    { 9, 0x18, 11, 8, -5, "FG LONG"},
    {10, 0x02, 11, 5,  0, "PITCH LEFT"},
    {11, 0x04, 10, 5,  0, "PITCH RIGHT"},
    {12, 0x01, 12, 4,  0, "OUT ROUTE"},
    {13, 0x09, 14, 9,  0, "GO ROUTE"},
    {14, 0x00, 13, 7,  0, "ISO LEAD"},
    {15, 0x01,  9, 3,  0, "FLAT PASS"}
};

/* Large name / string tables (banked) */
static const char* const ROSTER_NAMES[4][12] = {
    /* Lynch St. Legends */
    {"BIG RON","T-BONE","SLICK","DEACON","JUNIOR","SHADE","K-LOVE","MONSTER","FAST E","COACH J","UNCLE B","LIL T"},
    /* The Varsity Kids */
    {"YOUNG G","SPARK","ROOKIE","FLASH","KID A","KID B","SPEEDY","HANDS","POCKET","ROOK 2","ROOK 3","ROOK 4"},
    /* Westside Uncs */
    {"UNC CEE","BIG UNK","OLD SKOOL","GHOST","HEAVY","SMOOTH","CAP","DUKE","SLIM","ROCK","TONY","VET"},
    /* JSU Alumni */
    {"ALUM QB","ALUM RB","ALUM WR","ALUM TE","ALUM OL","ALUM DL","ALUM LB","ALUM DB","ALUM K","ALUM P","COACH A","COACH B"}
};

/* AI tendency tables – 4 teams × 16 plays × 4 downs (compressed) */
/* In real build these live in separate PRG banks */
static const uint8_t AI_TENDENCY[4][16] = {
    /* Lynch St – run heavy */
    {18,22,15,12, 8, 6, 7, 4, 3, 2,10, 9, 5, 3,14, 6},
    /* Varsity – balanced / pass */
    {10,12, 9, 8,14,12,11,10, 4, 3, 7, 6,13,11, 8,12},
    /* Westside – power run + short pass */
    {16,20,14,11, 9, 5,12, 3, 5, 2,11,10, 8, 4,15, 9},
    /* JSU Alumni – pro style */
    {12,14,11,10,12,13,10, 9, 6, 5, 8, 7,11,12,10,11}
};

/* Large SFX / music period banks (placeholder sizes) */
#define SFX_BANK_SIZE 64
static const uint16_t SFX_BANK_SNAP[SFX_BANK_SIZE] = {
    0x1A0,0x150,0x120,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
};
static const uint16_t SFX_BANK_WHISTLE[SFX_BANK_SIZE] = {
    0x0C0,0x0A0,0x080,0x070,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
};
static const uint16_t SFX_BANK_TD[SFX_BANK_SIZE] = {
    0x0A0,0x090,0x080,0x070,0x060,0x050,0x048,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
};
static const uint16_t SFX_BANK_FG[SFX_BANK_SIZE] = {
    0x220,0x1C0,0x160,0x120,0x0E0,0x0C0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
};

/* Cutscene script placeholders (large string + timing tables) */
#define CUTSCENE_MAX 12
static const char* const CUTSCENE_TEXT[CUTSCENE_MAX] = {
    "UNSTOPPABLE!",
    "PICKED OFF!",
    "TOUCHDOWN!",
    "FIELD GOAL GOOD!",
    "NO GOOD!",
    "4TH AND LONG",
    "TURKEY BOWL!",
    "CHAMPIONS!",
    "FOOD COMA...",
    "HBCU PRIDE",
    "NEIGHBORHOOD",
    "JACKSON STATE"
};

/* Large empty CHR bank placeholders – real tiles replace these */
/* In a finished build these become 8KB CHR banks */
#define CHR_PLACEHOLDER_SIZE 2048
static const uint8_t CHR_FIELD_PLACEHOLDER[CHR_PLACEHOLDER_SIZE] = {0};
static const uint8_t CHR_SPRITE_PLACEHOLDER[CHR_PLACEHOLDER_SIZE] = {0};
static const uint8_t CHR_UI_PLACEHOLDER[CHR_PLACEHOLDER_SIZE] = {0};

#endif /* DATA_LARGE_H */
