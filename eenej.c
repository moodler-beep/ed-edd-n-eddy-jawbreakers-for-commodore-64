#include <stdint.h>
#include <string.h>

// VIC-II Registers
#define VIC_SPR0_X    (*(volatile uint8_t*)0xD000)
#define VIC_SPR0_Y    (*(volatile uint8_t*)0xD001)
#define VIC_SPR1_X    (*(volatile uint8_t*)0xD002)
#define VIC_SPR1_Y    (*(volatile uint8_t*)0xD003)
#define VIC_SPR_MSB   (*(volatile uint8_t*)0xD010)
#define VIC_RASTER    (*(volatile uint8_t*)0xD012)
#define VIC_SPR_ENA   (*(volatile uint8_t*)0xD015)
#define VIC_SPR_MC    (*(volatile uint8_t*)0xD01C)
#define VIC_BORDER    (*(volatile uint8_t*)0xD020)
#define VIC_BG        (*(volatile uint8_t*)0xD021)
#define VIC_SPR_MC0   (*(volatile uint8_t*)0xD025)
#define VIC_SPR_MC1   (*(volatile uint8_t*)0xD026)
#define VIC_SPR0_COL  (*(volatile uint8_t*)0xD027)
#define VIC_SPR1_COL  (*(volatile uint8_t*)0xD028)

// Sprite Pointers & Screen Memory
#define SPR0_PTR      (*(volatile uint8_t*)0x07F8)
#define SPR1_PTR      (*(volatile uint8_t*)0x07F9)
#define SCREEN_RAM    ((volatile uint8_t*)0x0400)
#define COLOR_RAM     ((volatile uint8_t*)0xD800)

// CIA1 Keyboard & Joystick Registers
#define CIA1_PRA      (*(volatile uint8_t*)0xDC00)
#define CIA1_PRB      (*(volatile uint8_t*)0xDC01)

// SID Audio Registers
#define SID_FREQ_LO   (*(volatile uint8_t*)0xD400)
#define SID_FREQ_HI   (*(volatile uint8_t*)0xD401)
#define SID_CTRL      (*(volatile uint8_t*)0xD404)
#define SID_AD        (*(volatile uint8_t*)0xD405)
#define SID_SR        (*(volatile uint8_t*)0xD406)
#define SID_VOL       (*(volatile uint8_t*)0xD418)

// Tile Screen Codes
#define TILE_EMPTY     32
#define TILE_GROUND    160 // Solid block
#define TILE_CRACKED   102 // Checkerboard destructible wall (Ed smashes)
#define TILE_SWITCH    83  // 'S' switch (Double D shoots)
#define TILE_DOOR      124 // Vertical bar gate
#define TILE_JAW       81  // 'O' Jawbreaker

// Sprite RAM Blocks
uint8_t* const spr_ed     = (uint8_t*)0x0340; // Pointer 13
uint8_t* const spr_edd    = (uint8_t*)0x0380; // Pointer 14
uint8_t* const spr_eddy   = (uint8_t*)0x03C0; // Pointer 15
uint8_t* const spr_pebble = (uint8_t*)0x02C0; // Pointer 11

// Multicolor Sprites
const uint8_t bmp_ed[63] = {
    0x00,0x54,0x00, 0x01,0x55,0x00, 0x01,0x55,0x00, 0x00,0x54,0x00,
    0x00,0x54,0x00, 0x02,0xAA,0x80, 0x0A,0xAA,0xA0, 0x0A,0xAA,0xA0,
    0x0A,0xAA,0xA0, 0x0A,0xAA,0xA0, 0x02,0xAA,0x80, 0x02,0xAA,0x80,
    0x03,0xFF,0xC0, 0x03,0xC3,0xC0, 0x03,0xC3,0xC0, 0x03,0xC3,0xC0,
    0x03,0xC3,0xC0, 0x03,0xC3,0xC0, 0x03,0xC3,0xC0, 0x0F,0x00,0xF0,
    0x00,0x00,0x00
};

const uint8_t bmp_edd[63] = {
    0x00,0x00,0x00, 0x00,0x00,0x00, 0x00,0xFC,0x00, 0x03,0xFF,0x00,
    0x03,0x57,0x00, 0x01,0x55,0x00, 0x00,0x54,0x00, 0x02,0xAA,0x80,
    0x02,0xAA,0x80, 0x02,0xAA,0x80, 0x02,0xAA,0x80, 0x02,0xAA,0x80,
    0x00,0xFC,0x00, 0x00,0xF3,0x00, 0x00,0xF3,0x00, 0x00,0xF3,0x00,
    0x00,0xF3,0x00, 0x00,0xF3,0x00, 0x01,0xF7,0x80, 0x00,0x00,0x00,
    0x00,0x00,0x00
};

const uint8_t bmp_eddy[63] = {
    0x00,0x00,0x00, 0x00,0x00,0x00, 0x00,0x00,0x00, 0x00,0x00,0x00,
    0x01,0x55,0x00, 0x05,0x55,0x40, 0x05,0x55,0x40, 0x05,0x55,0x40,
    0x01,0x55,0x00, 0x0A,0xAA,0xA0, 0x0A,0xAA,0xA0, 0x0A,0xAA,0xA0,
    0x0A,0xAA,0xA0, 0x02,0xAA,0x80, 0x03,0xFF,0xC0, 0x03,0xC3,0xC0,
    0x03,0xC3,0xC0, 0x03,0xC3,0xC0, 0x0F,0x00,0xF0, 0x00,0x00,0x00,
    0x00,0x00,0x00
};

const uint8_t bmp_pebble[63] = {
    0x00,0x00,0x00, 0x00,0x18,0x00, 0x00,0x3C,0x00, 0x00,0x18,0x00,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
};

// Keyboard Matrix Scanner
uint8_t key_pressed(uint8_t row_mask, uint8_t col_mask) {
    uint8_t state;
    CIA1_PRA = ~row_mask;
    state = CIA1_PRB;
    CIA1_PRA = 0xFF;
    return !(state & col_mask);
}

// Conflict-Free Key Helpers
#define KEY_O()     key_pressed(0x10, 0x40) // Row 4, Col 6
#define KEY_P()     key_pressed(0x20, 0x02) // Row 5, Col 1
#define KEY_Z()     key_pressed(0x02, 0x10) // Row 1, Col 4 (Cycle character)
#define KEY_1()     key_pressed(0x80, 0x01) // Row 7, Col 0 (Select Ed)
#define KEY_2()     key_pressed(0x80, 0x08) // Row 7, Col 3 (Select Double D)
#define KEY_3()     key_pressed(0x02, 0x01) // Row 1, Col 0 (Select Eddy)
#define KEY_F()     key_pressed(0x04, 0x20) // Row 2, Col 5 (Slingshot)

// Check Spacebar (both Keyboard Matrix Row 7 Col 4 AND Joystick 2 Fire bit 4)
uint8_t space_pressed(void) {
    CIA1_PRA = 0xFF;
    if (!(CIA1_PRA & 0x10)) return 1; // 8bitworkshop maps Space to Joy2 Fire
    return key_pressed(0x80, 0x10);
}

void play_sfx(uint8_t freq_hi, uint8_t waveform, uint8_t ad, uint8_t sr) {
    SID_CTRL = 0;
    SID_FREQ_LO = 0;
    SID_FREQ_HI = freq_hi;
    SID_AD = ad;
    SID_SR = sr;
    SID_CTRL = waveform | 1;
}

void wait_frame(void) {
    while (VIC_RASTER != 250);
    while (VIC_RASTER == 250);
}

void set_tile(uint8_t col, uint8_t row, uint8_t tile, uint8_t color) {
    uint16_t idx = (uint16_t)row * 40 + col;
    SCREEN_RAM[idx] = tile;
    COLOR_RAM[idx] = color;
}

uint8_t get_tile(uint8_t col, uint8_t row) {
    if (col >= 40 || row >= 25) return TILE_GROUND;
    return SCREEN_RAM[(uint16_t)row * 40 + col];
}

void build_level(void) {
    uint16_t i;
    uint8_t x, y;
    for (i = 0; i < 1000; i++) {
        SCREEN_RAM[i] = TILE_EMPTY;
        COLOR_RAM[i] = 1;
    }

    for (x = 0; x < 40; x++) set_tile(x, 22, TILE_GROUND, 5);
    for (x = 2; x <= 9; x++) set_tile(x, 15, TILE_GROUND, 9);
    set_tile(4, 14, TILE_SWITCH, 7);

    for (y = 16; y <= 21; y++) set_tile(16, y, TILE_DOOR, 2);
    for (y = 18; y <= 21; y++) set_tile(28, y, TILE_CRACKED, 8);

    set_tile(12, 21, TILE_JAW, 7);
    set_tile(22, 21, TILE_JAW, 4);
    set_tile(34, 21, TILE_JAW, 2);
}

void set_character(uint8_t id) {
    if (id == 0) { SPR0_PTR = 13; VIC_SPR0_COL = 5; }      // Ed (Green)
    else if (id == 1) { SPR0_PTR = 14; VIC_SPR0_COL = 7; } // Double D (Yellow)
    else { SPR0_PTR = 15; VIC_SPR0_COL = 2; }              // Eddy (Red)
    play_sfx(30 + id * 10, 0x10, 0x00, 0x50);
}

void main(void) {
    uint16_t px = 48;
    uint8_t py = 200;
    int8_t vy = 0;
    uint8_t on_ground = 1;
    uint8_t current_ed = 0;
    uint8_t prev_z = 0, prev_f = 0;

    uint8_t proj_active = 0;
    uint16_t proj_x = 0;
    uint8_t proj_y = 0;
    int8_t proj_dir = 4;
    int8_t facing = 1;

    uint8_t jawbreakers = 0;
    uint8_t col, row, target_col, y;

    VIC_BG = 14;
    VIC_BORDER = 14;
    VIC_SPR_MC = 0x01;
    VIC_SPR_MC0 = 10;
    VIC_SPR_MC1 = 6;

    memcpy(spr_ed, bmp_ed, 63);
    memcpy(spr_edd, bmp_edd, 63);
    memcpy(spr_eddy, bmp_eddy, 63);
    memcpy(spr_pebble, bmp_pebble, 63);

    SPR0_PTR = 13;
    SPR1_PTR = 11;
    VIC_SPR0_COL = 5;
    VIC_SPR1_COL = 0;
    VIC_SPR_ENA = 1;

    SID_VOL = 15;
    build_level();

    while (1) {
        wait_frame();

        // 1. Swap Character with 'Z' or '1'/'2'/'3' (Zero conflict with Space!)
        if (!space_pressed()) {
            if (KEY_Z() && !prev_z) {
                current_ed = (current_ed + 1) % 3;
                set_character(current_ed);
            }
            if (KEY_1() && current_ed != 0) { current_ed = 0; set_character(0); }
            if (KEY_2() && current_ed != 1) { current_ed = 1; set_character(1); }
            if (KEY_3() && current_ed != 2) { current_ed = 2; set_character(2); }
        }
        prev_z = KEY_Z();

        // 2. Horizontal Movement ('O' = Left, 'P' = Right)
        if (KEY_O()) {
            facing = -1;
            target_col = (px - 26) / 8;
            row = (py - 42) / 8;
            if (get_tile(target_col, row) == TILE_CRACKED && current_ed == 0) {
                for (y = 18; y <= 21; y++) set_tile(target_col, y, TILE_EMPTY, 1);
                play_sfx(12, 0x80, 0x08, 0x00);
            } else if (get_tile(target_col, row) != TILE_GROUND &&
                       get_tile(target_col, row) != TILE_DOOR &&
                       get_tile(target_col, row) != TILE_CRACKED && px > 28) {
                px -= (current_ed == 2) ? 3 : 2;
            }
        }
        if (KEY_P()) {
            facing = 1;
            target_col = (px - 12) / 8;
            row = (py - 42) / 8;
            if (get_tile(target_col, row) == TILE_CRACKED && current_ed == 0) {
                for (y = 18; y <= 21; y++) set_tile(target_col, y, TILE_EMPTY, 1);
                play_sfx(12, 0x80, 0x08, 0x00);
            } else if (get_tile(target_col, row) != TILE_GROUND &&
                       get_tile(target_col, row) != TILE_DOOR &&
                       get_tile(target_col, row) != TILE_CRACKED && px < 328) {
                px += (current_ed == 2) ? 3 : 2;
            }
        }

        // 3. Jump with 'Space'
        if (space_pressed() && on_ground) {
            vy = (current_ed == 2) ? -12 : -9;
            on_ground = 0;
            play_sfx(25, 0x20, 0x04, 0x00);
        }

        // 4. Special Ability with 'F' (Double D Slingshot)
        if (KEY_F() && !prev_f && current_ed == 1 && !proj_active) {
            proj_active = 1;
            proj_x = px;
            proj_y = py + 4;
            proj_dir = (facing == 1) ? 5 : -5;
            VIC_SPR_ENA |= 0x02;
            play_sfx(60, 0x40, 0x02, 0x00);
        }
        prev_f = KEY_F();

        // 5. Gravity & Platform Landing
        py += vy;
        col = (px - 18) / 8;
        row = (py - 30) / 8;
        if (vy >= 0 && get_tile(col, row) == TILE_GROUND) {
            py = row * 8 + 29;
            vy = 0;
            on_ground = 1;
        } else {
            on_ground = 0;
            if (vy < 8) vy += 1;
        }

        // 6. Update Slingshot Pebble
        if (proj_active) {
            proj_x += proj_dir;
            col = (proj_x - 18) / 8;
            row = (proj_y - 46) / 8;
            if (get_tile(col, row) == TILE_SWITCH) {
                set_tile(col, row, TILE_SWITCH, 5);
                for (y = 16; y <= 21; y++) set_tile(16, y, TILE_EMPTY, 1);
                play_sfx(80, 0x10, 0x06, 0x00);
                proj_active = 0;
                VIC_SPR_ENA &= ~0x02;
} else if (proj_x < 24 || proj_x > 335 || get_tile(col, row) != TILE_EMPTY) {
proj_active = 0;
VIC_SPR_ENA &= ~0x02;
}
}
// 7. Collect Jawbreakers
col = (px - 18) / 8;
row = (py - 40) / 8;
if (get_tile(col, row) == TILE_JAW) {
set_tile(col, row, TILE_EMPTY, 1);
jawbreakers++;
play_sfx(95, 0x10, 0x05, 0x40);
if (jawbreakers == 3) {
VIC_BORDER = 5;
}
}
// 8. Update Hardware Sprite Coordinates
VIC_SPR0_X = px & 0xFF;
VIC_SPR0_Y = py;
if (px > 255) VIC_SPR_MSB |= 0x01; else VIC_SPR_MSB &= ~0x01;
if (proj_active) {
VIC_SPR1_X = proj_x & 0xFF;
VIC_SPR1_Y = proj_y;
if (proj_x > 255) VIC_SPR_MSB |= 0x02; else VIC_SPR_MSB &= ~0x02;
}
}
}