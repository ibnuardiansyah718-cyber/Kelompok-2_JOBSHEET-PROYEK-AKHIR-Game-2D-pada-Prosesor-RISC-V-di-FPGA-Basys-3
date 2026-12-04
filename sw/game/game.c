#include "hal.h"
#include <stdint.h>

/* =========================================================================
 * PEMETAAN TOMBOL (Fallback aman jika nama macro di hal.h berbeda)
 * ========================================================================= */
#ifndef KEY_ENTER
#define KEY_ENTER KEY_RETURN
#endif

#ifndef KEY_ESC
#ifdef KEY_ESCAPE
#define KEY_ESC KEY_ESCAPE
#else
#define KEY_ESC 0x76
#endif
#endif

/* =========================================================================
 * KONSTANTA LAYAR & GAMEPLAY (160x120 piksel, 60 FPS)
 * ========================================================================= */
#define SCREEN_W        160
#define SCREEN_H        120
#define HUD_H           12
#define ARENA_TOP       13
#define ARENA_BOT       118

#define PLAYER_W        8
#define PLAYER_H        6
#define PLAYER_Y_INIT   106
#define PLAYER_Y_MIN    (ARENA_TOP + 18)
#define PLAYER_Y_MAX    (ARENA_BOT - PLAYER_H - 4)

#define ENEMY_ROWS      3
#define ENEMY_COLS      7
#define ENEMY_TOTAL     (ENEMY_ROWS * ENEMY_COLS)
#define ENEMY_W         8
#define ENEMY_H         6
#define ENEMY_GAP_X     18
#define ENEMY_GAP_Y     11

#define BOSS_W          24
#define BOSS_H          10
#define BOSS_Y_POS      (ARENA_TOP + 10)

#define MAX_P_BULLETS   10
#define MAX_E_BULLETS   8
#define MAX_ROCKS       5
#define ROCK_W          8
#define ROCK_H          5

#define MAX_POWERUPS    3
#define PU_W            7
#define PU_H            7

#define MAX_ULT_PROJS   8
#define MAX_PARTICLES   16

#define NUM_SHIELDS     3
#define SHIELD_W        14
#define SHIELD_H        5
#define SHIELD_Y        94
#define NUM_STARS       8

#define ULT_MAX         100
#define ULT_DURATION    180     /* 3 detik pada 60 FPS */

/* Palet Warna RGB332 (rrrgggbb) */
#define COL_BLACK       0x00
#define COL_WHITE       0xFF
#define COL_RED         0xE0
#define COL_GREEN       0x1C
#define COL_BLUE        0x03
#define COL_CYAN        0x1F
#define COL_MAGENTA     0xE3
#define COL_YELLOW      0xFC
#define COL_ORANGE      0xF0
#define COL_GRAY        0x92
#define COL_DARKBLUE    0x01

/* =========================================================================
 * SPRITE RETRO 80-AN (1-BIT PER PIKSEL, LEBAR <= 8 PIKSEL)
 * ========================================================================= */
/* 4 Model Pesawat: 3 Standar + 1 Rahasia Jadul (GALAGA-X via Konami Code) */
static const uint8_t SPR_SHIPS[4][6] = {
    { 0x18, 0x18, 0x3C, 0x7E, 0xFF, 0xDB }, /* 0: VIPER    (Fire Volley) */
    { 0x18, 0x3C, 0xBD, 0xFF, 0x7E, 0x42 }, /* 1: STRIKER  (Meteor Rain) */
    { 0x3C, 0x7E, 0xFF, 0xDB, 0xFF, 0xE7 }, /* 2: TITAN    (Inferno Beam) */
    { 0x99, 0xBD, 0xFF, 0xDB, 0xFF, 0xA5 }  /* 3: GALAGA-X (Galaxy Swarm - Secret!) */
};

static const uint8_t SHIP_COLORS[4] = {
    COL_WHITE, COL_CYAN, COL_GREEN, COL_ORANGE
};

/* Animasi 2-Frame Musuh Klasik ala Space Invaders (1978) */
static const uint8_t SPR_UFO[2][6] = {
    { 0x18, 0x3C, 0x7E, 0xDB, 0xFF, 0x24 },
    { 0x18, 0x3C, 0x7E, 0xBD, 0xFF, 0x42 }
};
static const uint8_t SPR_CRAB[2][6] = {
    { 0x42, 0x24, 0x7E, 0xDB, 0xFF, 0xA5 },
    { 0x24, 0x42, 0x7E, 0xDB, 0xFF, 0x5A }
};
static const uint8_t SPR_DRONE[2][6] = {
    { 0x3C, 0x7E, 0xE7, 0x7E, 0x3C, 0x42 },
    { 0x3C, 0x7E, 0xDB, 0x7E, 0x3C, 0x81 }
};

/* Easter Egg: Mystery Red UFO klasik di bagian atas layar */
static const uint8_t SPR_MYSTERY[5]   = { 0x3C, 0x7E, 0xDB, 0xFF, 0x5A };

static const uint8_t SPR_ROCK[5]      = { 0x3C, 0x7E, 0xFF, 0x7E, 0x3C };
static const uint8_t SPR_HEART[5]     = { 0x6C, 0xFE, 0xFE, 0x7C, 0x38 };
static const uint8_t SPR_FIREBALL[6]  = { 0x30, 0x78, 0xFC, 0xFC, 0x78, 0x30 };
static const uint8_t SPR_FMETEOR[6]   = { 0x06, 0x1E, 0x7F, 0xFE, 0xFC, 0x78 };

static const uint8_t SPR_BOSS_L[6]    = { 0x07, 0x1F, 0x7F, 0xFF, 0xEF, 0x43 };
static const uint8_t SPR_BOSS_C[6]    = { 0xFF, 0xFF, 0xDB, 0xFF, 0xE7, 0x99 };
static const uint8_t SPR_BOSS_R[6]    = { 0xE0, 0xF8, 0xFE, 0xFF, 0xF7, 0xC2 };

/* =========================================================================
 * STRUKTUR DATA RINGKAS (HEMAT MEMORI BSS UNTUK TARGET <= 28 KB)
 * ========================================================================= */
typedef enum {
    ST_MENU,
    ST_CUSTOM,
    ST_PLAY,
    ST_PAUSE,
    ST_GAMEOVER
} state_t;

typedef enum {
    MODE_CLASSIC  = 0,
    MODE_BOSS     = 1,
    MODE_SURVIVAL = 2
} mode_t;

typedef enum {
    UPROJ_FIREBALL = 1,
    UPROJ_METEOR   = 2
} uproj_type_t;

typedef enum {
    PU_DOUBLE = 0,  /* [D] Kuning : Tembakan Ganda (7 detik) */
    PU_RAPID  = 1,  /* [R] Oranye : Rapid Fire (7 detik) */
    PU_SHIELD = 2,  /* [S] Cyan   : Pulihkan Semua Perisai */
    PU_HEAL   = 3,  /* [H] Hijau  : Tambah +1 Nyawa */
    PU_ULT    = 4   /* [U] Ungu   : Isi +40 Energi Ulti */
} pu_type_t;

typedef struct {
    int16_t x, y, old_x, old_y;
    uint8_t alive, need_erase, row_type;
} enemy_t;

typedef struct {
    int16_t x, y, old_x, old_y;
    int8_t vx, vy;
    uint8_t active, need_erase, is_boss;
} bullet_t;

typedef struct {
    int16_t x, y, old_x, old_y;
    int8_t vy;
    uint8_t active, need_erase;
} rock_t;

typedef struct {
    int16_t x, y, old_x, old_y;
    uint8_t type, active, need_erase;
} powerup_t;

typedef struct {
    int16_t x, y, old_x, old_y;
    int8_t vx, vy;
    uint8_t type, active, need_erase;
} ult_proj_t;

typedef struct {
    int16_t x, y, old_x, old_y;
    int8_t vx, vy;
    uint8_t life, col, active, need_erase;
} particle_t;

typedef struct {
    int16_t x;
    uint8_t hp, max_hp, dirty;
} shield_t;

typedef struct {
    int16_t x, y, old_x, old_y;
    int16_t hp, max_hp, shoot_timer;
    int8_t vx;
    uint8_t active;
} boss_t;

typedef struct {
    state_t state;
    uint8_t need_full_redraw, hud_dirty;
    uint8_t game_mode, difficulty, ship_model, ship_color_idx;
    uint8_t victory, new_hi;
    uint8_t retro_secret, konami_step, enemy_anim;
    uint16_t score, high_score;
    uint8_t wave, lives, max_lives;
    uint8_t combo, combo_timer;

    int16_t px, py, old_px, old_py;
    uint8_t fire_cooldown, invuln_timer, ult_spawn_cd;
    uint16_t double_shot_timer, rapid_fire_timer;

    int16_t ult_energy, ult_timer;

    uint8_t beam_active, beam_need_erase;
    int16_t beam_x, beam_top, beam_bot;
    int16_t beam_old_x, beam_old_top, beam_old_bot;

    /* Easter Egg: Mystery Red UFO */
    uint8_t ufo_active, ufo_need_erase;
    int16_t ufo_x, ufo_y, ufo_old_x, ufo_old_y;
    int8_t ufo_vx;
    uint16_t ufo_spawn_timer;

    enemy_t enemies[ENEMY_TOTAL];
    uint8_t enemies_alive, enemy_move_timer, enemy_move_delay;
    int8_t enemy_dir;
    boss_t boss;

    bullet_t p_bullets[MAX_P_BULLETS];
    bullet_t e_bullets[MAX_E_BULLETS];
    rock_t rocks[MAX_ROCKS];
    powerup_t powerups[MAX_POWERUPS];
    ult_proj_t ult_projs[MAX_ULT_PROJS];
    particle_t particles[MAX_PARTICLES];
    uint8_t rock_spawn_timer;
    uint16_t pu_spawn_timer;

    shield_t shields[NUM_SHIELDS];

    uint8_t star_x[NUM_STARS], star_y[NUM_STARS];
    uint8_t star_old_x[NUM_STARS], star_old_y[NUM_STARS];
    uint8_t star_col[NUM_STARS];
} game_t;

static game_t g_game;

/* =========================================================================
 * HELPER RINGKAS & BEBAS OPERASI / DAN % VARIABEL (RV32I FRIENDLY)
 * ========================================================================= */
static const char *ship_name(uint8_t m) {
    if (m == 0) return "VIPER";
    if (m == 1) return "STRIKER";
    if (m == 2) return "TITAN";
    return "GALAGA-X";
}

static const char *ship_ult_name(uint8_t m) {
    if (m == 0) return "FIRE VOLLEY";
    if (m == 1) return "METEOR RAIN";
    if (m == 2) return "INFERNO BEAM";
    return "GALAXY SWARM";
}

static const char *mode_name(uint8_t m) {
    return (m == MODE_CLASSIC) ? "CLASSIC 5W" :
           (m == MODE_BOSS)    ? "BOSS RUSH"  : "SURVIVAL";
}

static void erase_box(int x, int y, int w, int h) {
    if (x < 0) { w += x; x = 0; }
    if (y < ARENA_TOP) { h -= (ARENA_TOP - y); y = ARENA_TOP; }
    if (x + w > SCREEN_W) w = SCREEN_W - x;
    if (y + h > ARENA_BOT) h = ARENA_BOT - y;
    if (w > 0 && h > 0) fb_rect(x, y, w, h, COL_BLACK);
}

static void fb_text_center(int y, const char *s, uint8_t col) {
    int x = (SCREEN_W - fb_text_width(s, 1)) >> 1;
    fb_text((x < 0) ? 0 : x, y, s, col);
}

/* Bingkai Kabinet Arcade Retro dengan sudut rivet piksel */
static void draw_retro_cabinet_frame(uint8_t outer_col, uint8_t inner_col) {
    fb_frame(1, 1, SCREEN_W - 2, SCREEN_H - 2, outer_col);
    fb_frame(3, 3, SCREEN_W - 6, SCREEN_H - 6, inner_col);
    /* Rivet sudut retro */
    fb_rect(2, 2, 2, 2, COL_YELLOW);
    fb_rect(SCREEN_W - 4, 2, 2, 2, COL_YELLOW);
    fb_rect(2, SCREEN_H - 4, 2, 2, COL_YELLOW);
    fb_rect(SCREEN_W - 4, SCREEN_H - 4, 2, 2, COL_YELLOW);
}

static void update_leds(const game_t *g) {
    uint16_t led = 0;
    uint32_t fc = frame_count();

    if (g->lives >= 1) led |= 0x0001;
    if (g->lives >= 2) led |= 0x0002;
    if (g->lives >= 3) led |= 0x0004;
    if (g->lives >= 4) led |= 0x0008;

    led |= (uint16_t)((g->game_mode + 1) << 4);
    if (g->rapid_fire_timer > 0)  led |= 0x0040;
    if (g->double_shot_timer > 0) led |= 0x0080;
    if (g->ult_timer > 0) led |= (fc & 4) ? 0x0A00 : 0x0500;

    if (g->ult_energy >= ULT_MAX) {
        if (fc & 8) led |= 0xF000;
    } else {
        if (g->ult_energy >= 25) led |= 0x1000;
        if (g->ult_energy >= 50) led |= 0x2000;
        if (g->ult_energy >= 75) led |= 0x4000;
    }
    led_set(led);
}

static void update_score_display(game_t *g) {
    if (g->score > g->high_score) {
        g->high_score = g->score;
        g->new_hi = 1;
    }
    int ds = (g->score > 99) ? 99 : (int)g->score;
    int dw = (g->wave > 99)  ? 99 : (int)g->wave;
    score_show(dw, ds);
    g->hud_dirty = 1;
}

static void add_score_combo(game_t *g, int base_pts) {
    if (g->combo < 4) g->combo++;
    g->combo_timer = 110; /* ~1.8 detik untuk menjaga rantai combo */

    int pts = base_pts;
    if (g->combo == 2)      pts = base_pts << 1;
    else if (g->combo == 3) pts = (base_pts << 1) + base_pts;
    else if (g->combo >= 4) pts = base_pts << 2;

    g->score = (uint16_t)(g->score + pts);
    update_score_display(g);
}

static void add_ult_energy(game_t *g, int amount) {
    if (g->ult_timer > 0) return;
    g->ult_energy = (int16_t)(g->ult_energy + amount);
    if (g->ult_energy > ULT_MAX) g->ult_energy = ULT_MAX;
    g->hud_dirty = 1;
    update_leds(g);
}

/* Partikel luar angkasa: memancar singkat lalu jatuh ke bawah hingga hilang */
static void spawn_particles(game_t *g, int x, int y, int count,
                            uint8_t col1, uint8_t col2) {
    int i, spawned = 0;
    if (y < ARENA_TOP + 2 || y >= ARENA_BOT - 3) return;
    if (x < 3) x = 3;
    if (x > SCREEN_W - 5) x = SCREEN_W - 5;

    for (i = 0; i < MAX_PARTICLES && spawned < count; i++) {
        if (!g->particles[i].active && !g->particles[i].need_erase) {
            uint16_t r = rand16();
            int8_t vx = (int8_t)((r & 3) - 1);
            if (vx > 1) vx = 0;

            g->particles[i].active = 1;
            g->particles[i].need_erase = 0;
            g->particles[i].x = (int16_t)(x + ((r >> 4) & 3) - 1);
            g->particles[i].y = (int16_t)y;
            g->particles[i].old_x = g->particles[i].x;
            g->particles[i].old_y = g->particles[i].y;
            g->particles[i].vx = vx;
            g->particles[i].vy = (int8_t)(2 + ((r >> 2) & 1));
            g->particles[i].life = (uint8_t)(10 + ((r >> 6) & 0x07));
            g->particles[i].col = (r & 0x0800) ? col1 : col2;
            spawned++;
        }
    }
}

/* Background luar angkasa tenang & minimalis */
static void init_stars(game_t *g) {
    int i;
    for (i = 0; i < NUM_STARS; i++) {
        uint16_t r = rand16();
        uint8_t sx = (uint8_t)(8 + (r & 0x7F) + ((r >> 13) & 0x0F));
        uint8_t sy = (uint8_t)(ARENA_TOP + 4 + ((r >> 5) & 0x3F) + ((r >> 11) & 0x1F));
        if (sx >= SCREEN_W - 4) sx = SCREEN_W - 6;
        if (sy >= ARENA_BOT - 4) sy = ARENA_TOP + 8;
        g->star_x[i] = sx;
        g->star_y[i] = sy;
        g->star_old_x[i] = sx;
        g->star_old_y[i] = sy;
        g->star_col[i] = (i & 1) ? COL_DARKBLUE : COL_GRAY;
    }
}

static void clear_projectiles(game_t *g) {
    int i;
    for (i = 0; i < MAX_P_BULLETS; i++) {
        g->p_bullets[i].active = 0;
        g->p_bullets[i].need_erase = 0;
    }
    for (i = 0; i < MAX_E_BULLETS; i++) {
        g->e_bullets[i].active = 0;
        g->e_bullets[i].need_erase = 0;
    }
    for (i = 0; i < MAX_ROCKS; i++) {
        g->rocks[i].active = 0;
        g->rocks[i].need_erase = 0;
    }
    for (i = 0; i < MAX_POWERUPS; i++) {
        g->powerups[i].active = 0;
        g->powerups[i].need_erase = 0;
    }
    for (i = 0; i < MAX_ULT_PROJS; i++) {
        g->ult_projs[i].active = 0;
        g->ult_projs[i].need_erase = 0;
    }
    for (i = 0; i < MAX_PARTICLES; i++) {
        g->particles[i].active = 0;
        g->particles[i].need_erase = 0;
    }
    g->beam_active = 0;
    g->beam_need_erase = 0;
    g->ufo_active = 0;
    g->ufo_need_erase = 0;
    g->ufo_spawn_timer = g->retro_secret ? 220 : 420;
    g->rock_spawn_timer = (g->game_mode == MODE_SURVIVAL) ? 16 : 42;
    g->pu_spawn_timer = 150;
}

static void spawn_wave(game_t *g) {
    int r, c, idx = 0;
    g->boss.active = 0;
    g->enemy_anim = 0;

    if (g->game_mode == MODE_BOSS) {
        for (idx = 0; idx < ENEMY_TOTAL; idx++) {
            g->enemies[idx].alive = 0;
            g->enemies[idx].need_erase = 0;
        }
        g->enemies_alive = 0;

        g->boss.active = 1;
        g->boss.x = (SCREEN_W - BOSS_W) >> 1;
        g->boss.y = BOSS_Y_POS;
        g->boss.old_x = g->boss.x;
        g->boss.old_y = g->boss.y;
        g->boss.vx = (g->wave >= 2) ? 2 : 1;
        g->boss.max_hp = (g->wave == 1) ? 32 : (g->wave == 2) ? 64 : 128;
        g->boss.hp = g->boss.max_hp;
        g->boss.shoot_timer = 32;
        clear_projectiles(g);
        return;
    }

    int start_y = ARENA_TOP + 5 + ((g->wave - 1) << 1);
    if (start_y > ARENA_TOP + 13) start_y = ARENA_TOP + 13;

    int ey = start_y;
    for (r = 0; r < ENEMY_ROWS; r++) {
        int ex = 14;
        for (c = 0; c < ENEMY_COLS; c++) {
            g->enemies[idx].x = (int16_t)ex;
            g->enemies[idx].y = (int16_t)ey;
            g->enemies[idx].old_x = (int16_t)ex;
            g->enemies[idx].old_y = (int16_t)ey;
            g->enemies[idx].alive = 1;
            g->enemies[idx].need_erase = 0;
            g->enemies[idx].row_type = (uint8_t)r;
            idx++;
            ex += ENEMY_GAP_X;
        }
        ey += ENEMY_GAP_Y;
    }

    g->enemies_alive = ENEMY_TOTAL;
    g->enemy_dir = 1;

    int delay = 14 - (g->wave << 1) - (g->difficulty << 1);
    if (g->game_mode == MODE_SURVIVAL) delay -= 2;
    if (delay < 3) delay = 3;
    g->enemy_move_delay = (uint8_t)delay;
    g->enemy_move_timer = (uint8_t)delay;

    clear_projectiles(g);
}

static void start_new_game(game_t *g) {
    int i;
    g->score = 0;
    g->wave = 1;
    g->victory = 0;
    g->new_hi = 0;
    g->combo = 0;
    g->combo_timer = 0;

    g->max_lives = (g->ship_model == 2 || g->retro_secret) ? 4 : 3;
    g->lives = g->max_lives;

    g->px = (SCREEN_W >> 1) - 4;
    g->py = PLAYER_Y_INIT;
    g->old_px = g->px;
    g->old_py = g->py;

    g->fire_cooldown = 0;
    g->double_shot_timer = 0;
    g->rapid_fire_timer = 0;
    g->invuln_timer = 36;
    g->ult_energy = g->retro_secret ? ULT_MAX : 50;
    g->ult_timer = 0;
    g->ult_spawn_cd = 0;

    uint8_t base_shd = (g->ship_model == 2) ? 8 :
                       (g->ship_model == 1) ? 4 : 6;
    if (g->game_mode == MODE_SURVIVAL && base_shd > 4) base_shd = 4;

    int sx = 24;
    for (i = 0; i < NUM_SHIELDS; i++) {
        g->shields[i].x = (int16_t)sx;
        g->shields[i].hp = base_shd;
        g->shields[i].max_hp = base_shd;
        g->shields[i].dirty = 1;
        sx += 49;
    }

    init_stars(g);
    spawn_wave(g);
    update_score_display(g);
    update_leds(g);

    g->state = ST_PLAY;
    g->need_full_redraw = 1;
}

/* =========================================================================
 * HUD ATAS RETRO ARCADE (1UP, WAVE, COMBO, ULT, HEARTS)
 * ========================================================================= */
static void draw_hud(const game_t *g) {
    int i;
    int cw = fb_text_width("0", 1);
    if (cw < 4) cw = 4;

    fb_rect(0, 0, SCREEN_W, HUD_H, COL_DARKBLUE);
    fb_rect(0, HUD_H, SCREEN_W, 1, g->retro_secret ? COL_YELLOW : COL_CYAN);

    fb_text(2, 3, "S", COL_GRAY);
    fb_number(2 + cw + 1, 3, g->score, COL_YELLOW);

    fb_text(32, 3, (g->game_mode == MODE_BOSS) ? "B" : "W", COL_CYAN);
    fb_number(32 + cw + 1, 3, g->wave, COL_WHITE);

    /* Retro Combo Badge (x2, x3, x4) */
    if (g->combo >= 2) {
        fb_text(49, 3, "X", COL_ORANGE);
        fb_number(49 + cw, 3, g->combo, COL_YELLOW);
    }

    uint8_t ucol = (g->ult_timer > 0) ? COL_ORANGE :
                   (g->ult_energy >= ULT_MAX) ? COL_YELLOW : COL_GRAY;
    fb_text(63, 3, "ULT", ucol);

    int bx = 63 + (cw << 1) + cw + 2;
    if (bx > 82) bx = 82;
    fb_frame(bx, 2, 27, 8, (g->ult_energy >= ULT_MAX || g->ult_timer > 0) ? COL_YELLOW : COL_WHITE);
    fb_rect(bx + 1, 3, 25, 6, COL_BLACK);

    if (g->ult_timer > 0) {
        int bar = g->ult_timer >> 3;
        if (bar > 25) bar = 25;
        if (bar > 0) fb_rect(bx + 1, 3, bar, 6, COL_ORANGE);
    } else {
        int bar = g->ult_energy >> 2;
        if (bar > 25) bar = 25;
        if (bar > 0) fb_rect(bx + 1, 3, bar, 6, (g->ult_energy >= ULT_MAX) ? COL_YELLOW : COL_CYAN);
    }

    int hx = SCREEN_W - 4 - (g->max_lives << 3);
    for (i = 0; i < g->max_lives; i++) {
        fb_sprite(hx + (i << 3), 3, SPR_HEART, 7, 5, (i < g->lives) ? COL_RED : COL_BLACK);
    }
}

/* =========================================================================
 * 1. INISIALISASI GAME
 * ========================================================================= */
static void game_init(game_t *g) {
    g->state = ST_MENU;
    g->game_mode = MODE_CLASSIC;
    g->difficulty = 1;
    g->ship_model = 0;
    g->ship_color_idx = 0;
    g->high_score = 0;
    g->retro_secret = 0;
    g->konami_step = 0;
    g->need_full_redraw = 1;
    g->hud_dirty = 0;
    init_stars(g);
    score_show(0, 0);
    led_set(0x0000);
}

/* =========================================================================
 * 2. SISTEM POWER-UP JATUH DARI ATAS KE BAWAH (5 TIPE)
 * ========================================================================= */
static uint8_t pick_powerup_type(const game_t *g) {
    uint16_t r = rand16() & 7;
    if (g->lives < g->max_lives && r == 0) return PU_HEAL;
    if (r <= 1) return PU_DOUBLE;
    if (r <= 3) return PU_RAPID;
    if (r == 4) return PU_SHIELD;
    if (r == 5) return (g->lives < g->max_lives) ? PU_HEAL : PU_ULT;
    return PU_ULT;
}

static void spawn_powerup(game_t *g, int x, int y) {
    int i;
    if (x < 6) x = 6;
    if (x > SCREEN_W - PU_W - 6) x = SCREEN_W - PU_W - 6;
    if (y < ARENA_TOP + 2) y = ARENA_TOP + 2;

    for (i = 0; i < MAX_POWERUPS; i++) {
        if (!g->powerups[i].active && !g->powerups[i].need_erase) {
            g->powerups[i].active = 1;
            g->powerups[i].need_erase = 0;
            g->powerups[i].type = pick_powerup_type(g);
            g->powerups[i].x = (int16_t)x;
            g->powerups[i].y = (int16_t)y;
            g->powerups[i].old_x = g->powerups[i].x;
            g->powerups[i].old_y = g->powerups[i].y;
            return;
        }
    }
}

static void powerup_try_spawn_top(game_t *g) {
    if (g->pu_spawn_timer > 0) {
        g->pu_spawn_timer--;
        return;
    }
    g->pu_spawn_timer = (g->game_mode == MODE_BOSS) ? 240 : 280;
    uint16_t r = rand16();
    spawn_powerup(g, 12 + (int)(r & 0x7F), ARENA_TOP + 2);
}

static void apply_powerup(game_t *g, uint8_t type) {
    int j;
    spawn_particles(g, g->px + 3, g->py, 5, COL_YELLOW, COL_WHITE);

    if (type == PU_DOUBLE) {
        g->double_shot_timer = 420;
    } else if (type == PU_RAPID) {
        g->rapid_fire_timer = 420;
    } else if (type == PU_SHIELD) {
        for (j = 0; j < NUM_SHIELDS; j++) {
            g->shields[j].hp = g->shields[j].max_hp;
            g->shields[j].dirty = 1;
        }
    } else if (type == PU_HEAL) {
        if (g->lives < g->max_lives) {
            g->lives++;
            g->hud_dirty = 1;
        } else {
            g->score += 15;
            update_score_display(g);
        }
    } else {
        add_ult_energy(g, 40);
    }
    update_leds(g);
}

/* =========================================================================
 * 3. SISTEM TEMBAKAN & ULTI SPESIFIK PESAWAT
 * ========================================================================= */
static void spawn_player_bullet(game_t *g, int x_offset, int vx) {
    int i;
    for (i = 0; i < MAX_P_BULLETS; i++) {
        if (!g->p_bullets[i].active && !g->p_bullets[i].need_erase) {
            g->p_bullets[i].active = 1;
            g->p_bullets[i].need_erase = 0;
            g->p_bullets[i].is_boss = 0;
            g->p_bullets[i].x = (int16_t)(g->px + x_offset);
            g->p_bullets[i].y = (int16_t)(g->py - 5);
            g->p_bullets[i].old_x = g->p_bullets[i].x;
            g->p_bullets[i].old_y = g->p_bullets[i].y;
            g->p_bullets[i].vx = (int8_t)vx;
            g->p_bullets[i].vy = -3;
            return;
        }
    }
}

static void spawn_ult_proj(game_t *g, int x, int y, int vx, int vy, uint8_t type) {
    int i;
    for (i = 0; i < MAX_ULT_PROJS; i++) {
        if (!g->ult_projs[i].active && !g->ult_projs[i].need_erase) {
            g->ult_projs[i].active = 1;
            g->ult_projs[i].need_erase = 0;
            g->ult_projs[i].x = (int16_t)x;
            g->ult_projs[i].y = (int16_t)y;
            g->ult_projs[i].old_x = g->ult_projs[i].x;
            g->ult_projs[i].old_y = g->ult_projs[i].y;
            g->ult_projs[i].vx = (int8_t)vx;
            g->ult_projs[i].vy = (int8_t)vy;
            g->ult_projs[i].type = type;
            return;
        }
    }
}

static void activate_ultimate(game_t *g) {
    int i;
    g->ult_energy = 0;
    g->ult_timer = ULT_DURATION;
    g->ult_spawn_cd = 0;
    g->invuln_timer = ULT_DURATION;
    g->hud_dirty = 1;

    for (i = 0; i < MAX_E_BULLETS; i++) {
        if (g->e_bullets[i].active) {
            spawn_particles(g, g->e_bullets[i].x, g->e_bullets[i].y, 2, COL_ORANGE, COL_YELLOW);
            g->e_bullets[i].old_x = g->e_bullets[i].x;
            g->e_bullets[i].old_y = g->e_bullets[i].y;
            g->e_bullets[i].need_erase = 1;
            g->e_bullets[i].active = 0;
        }
    }
    for (i = 0; i < MAX_ROCKS; i++) {
        if (g->rocks[i].active) {
            spawn_particles(g, g->rocks[i].x + 3, g->rocks[i].y + 2, 3, COL_ORANGE, COL_RED);
            g->rocks[i].old_x = g->rocks[i].x;
            g->rocks[i].old_y = g->rocks[i].y;
            g->rocks[i].need_erase = 1;
            g->rocks[i].active = 0;
            g->score += 1;
        }
    }

    if (g->ship_model == 0) {
        spawn_ult_proj(g, g->px - 1, g->py - 6, -1, -3, UPROJ_FIREBALL);
        spawn_ult_proj(g, g->px + 1, g->py - 7,  0, -3, UPROJ_FIREBALL);
        spawn_ult_proj(g, g->px + 3, g->py - 6,  1, -3, UPROJ_FIREBALL);
    } else if (g->ship_model == 1) {
        spawn_ult_proj(g, 28,  ARENA_TOP + 2,  1, 3, UPROJ_METEOR);
        spawn_ult_proj(g, 76,  ARENA_TOP + 2,  0, 3, UPROJ_METEOR);
        spawn_ult_proj(g, 124, ARENA_TOP + 2, -1, 3, UPROJ_METEOR);
    } else if (g->ship_model == 2) {
        g->beam_active = 1;
        for (i = 0; i < NUM_SHIELDS; i++) {
            g->shields[i].hp += 2;
            if (g->shields[i].hp > g->shields[i].max_hp) {
                g->shields[i].hp = g->shields[i].max_hp;
            }
            g->shields[i].dirty = 1;
        }
    } else {
        /* GALAGA-X Secret Ulti: Galaxy Swarm (5 Bola Api Kipas + Full Shield) */
        spawn_ult_proj(g, g->px - 2, g->py - 6, -2, -3, UPROJ_FIREBALL);
        spawn_ult_proj(g, g->px,     g->py - 6, -1, -3, UPROJ_FIREBALL);
        spawn_ult_proj(g, g->px + 1, g->py - 7,  0, -3, UPROJ_FIREBALL);
        spawn_ult_proj(g, g->px + 2, g->py - 6,  1, -3, UPROJ_FIREBALL);
        spawn_ult_proj(g, g->px + 4, g->py - 6,  2, -3, UPROJ_FIREBALL);
    }

    update_score_display(g);
    update_leds(g);
}

/* =========================================================================
 * 4. INPUT KEYBOARD & EASTER EGG KONAMI CODE (U U D D L R L R)
 * ========================================================================= */
static void check_konami_code(game_t *g, uint8_t dir) {
    /* dir: 1=UP, 2=DOWN, 3=LEFT, 4=RIGHT */
    static const uint8_t seq[8] = { 1, 1, 2, 2, 3, 4, 3, 4 };
    if (dir == seq[g->konami_step]) {
        g->konami_step++;
        if (g->konami_step == 8) {
            g->konami_step = 0;
            g->retro_secret = 1;
            g->ship_model = 3; /* Otomatis pilih pesawat rahasia GALAGA-X */
            g->ship_color_idx = 0;
            led_set(0xFFFF);
            g->need_full_redraw = 1;
        }
    } else {
        g->konami_step = (dir == 1) ? 1 : 0;
    }
}

static void game_input(game_t *g) {
    uint8_t max_ship = g->retro_secret ? 3 : 2;

    if (g->state == ST_MENU) {
        if (key_pressed(KEY_W) || key_pressed(KEY_UP)) {
            check_konami_code(g, 1);
            g->difficulty = (g->difficulty >= 2) ? 0 : (uint8_t)(g->difficulty + 1);
            g->need_full_redraw = 1;
        }
        if (key_pressed(KEY_S) || key_pressed(KEY_DOWN)) {
            check_konami_code(g, 2);
            g->difficulty = (g->difficulty >= 2) ? 0 : (uint8_t)(g->difficulty + 1);
            g->need_full_redraw = 1;
        }
        if (key_pressed(KEY_A) || key_pressed(KEY_LEFT)) {
            check_konami_code(g, 3);
            g->game_mode = (g->game_mode == 0) ? 2 : (uint8_t)(g->game_mode - 1);
            g->need_full_redraw = 1;
        }
        if (key_pressed(KEY_D) || key_pressed(KEY_RIGHT)) {
            check_konami_code(g, 4);
            g->game_mode = (g->game_mode >= 2) ? 0 : (uint8_t)(g->game_mode + 1);
            g->need_full_redraw = 1;
        }
        if (key_pressed(KEY_C)) {
            g->state = ST_CUSTOM;
            g->need_full_redraw = 1;
        }
        if (key_pressed(KEY_ENTER) || key_pressed(KEY_SPACE)) {
            start_new_game(g);
        }
        return;
    }

    if (g->state == ST_CUSTOM) {
        if (key_pressed(KEY_D) || key_pressed(KEY_RIGHT)) {
            g->ship_model = (g->ship_model >= max_ship) ? 0 : (uint8_t)(g->ship_model + 1);
            g->need_full_redraw = 1;
        }
        if (key_pressed(KEY_A) || key_pressed(KEY_LEFT)) {
            g->ship_model = (g->ship_model == 0) ? max_ship : (uint8_t)(g->ship_model - 1);
            g->need_full_redraw = 1;
        }
        if (key_pressed(KEY_W) || key_pressed(KEY_UP) ||
            key_pressed(KEY_S) || key_pressed(KEY_DOWN)) {
            g->ship_color_idx = (uint8_t)((g->ship_color_idx + 1) & 3);
            g->need_full_redraw = 1;
        }
        if (key_pressed(KEY_ESC)) {
            g->state = ST_MENU;
            g->need_full_redraw = 1;
        }
        if (key_pressed(KEY_ENTER) || key_pressed(KEY_SPACE)) {
            start_new_game(g);
        }
        return;
    }

    if (g->state == ST_PAUSE) {
        if (key_pressed(KEY_P) || key_pressed(KEY_ENTER) || key_pressed(KEY_SPACE)) {
            g->state = ST_PLAY;
            g->need_full_redraw = 1;
        }
        if (key_pressed(KEY_ESC)) {
            g->state = ST_MENU;
            g->need_full_redraw = 1;
            led_set(0x0000);
        }
        return;
    }

    if (g->state == ST_GAMEOVER) {
        if (key_pressed(KEY_ENTER) || key_pressed(KEY_SPACE)) {
            start_new_game(g);
        }
        if (key_pressed(KEY_ESC)) {
            g->state = ST_MENU;
            g->need_full_redraw = 1;
            led_set(0x0000);
        }
        return;
    }

    /* STATE ST_PLAY */
    if (key_pressed(KEY_P) || key_pressed(KEY_ESC)) {
        g->state = ST_PAUSE;
        g->need_full_redraw = 1;
        return;
    }

    g->old_px = g->px;
    g->old_py = g->py;

    uint32_t fc = frame_count();
    int spd = (g->ship_model == 1 || g->ship_model == 3) ? 3 :
              (g->ship_model == 2) ? (((fc & 3) == 0) ? 1 : 2) : 2;
    if (g->ult_timer > 0) spd += 1;

    if (key_down(KEY_LEFT) || key_down(KEY_A)) {
        g->px = (int16_t)(g->px - spd);
        if (g->px < 4) g->px = 4;
    }
    if (key_down(KEY_RIGHT) || key_down(KEY_D)) {
        g->px = (int16_t)(g->px + spd);
        if (g->px > SCREEN_W - 4 - PLAYER_W) g->px = SCREEN_W - 4 - PLAYER_W;
    }
    if (key_down(KEY_UP) || key_down(KEY_W)) {
        g->py = (int16_t)(g->py - spd);
        if (g->py < PLAYER_Y_MIN) g->py = PLAYER_Y_MIN;
    }
    if (key_down(KEY_DOWN) || key_down(KEY_S)) {
        g->py = (int16_t)(g->py + spd);
        if (g->py > PLAYER_Y_MAX) g->py = PLAYER_Y_MAX;
    }

    if (g->ult_energy >= ULT_MAX && key_down(KEY_SPACE) && key_down(KEY_ENTER)) {
        activate_ultimate(g);
        return;
    }

    if (g->fire_cooldown > 0) g->fire_cooldown--;
    if ((key_down(KEY_SPACE) || key_pressed(KEY_SPACE)) && g->fire_cooldown == 0) {
        int cd;
        if (g->ship_model == 3) {
            /* GALAGA-X: Twin Fighter Shot bawaan (dan Triple saat Double Shot) */
            spawn_player_bullet(g, 0, 0);
            spawn_player_bullet(g, 6, 0);
            if (g->double_shot_timer > 0) spawn_player_bullet(g, 3, 0);
            cd = 7;
        } else if (g->double_shot_timer > 0 || (g->ult_timer > 0 && g->ship_model == 1)) {
            spawn_player_bullet(g, 1, 0);
            spawn_player_bullet(g, 5, 0);
            cd = (g->ship_model == 1) ? 7 : 10;
        } else {
            spawn_player_bullet(g, 3, 0);
            cd = (g->ship_model == 1) ? 8 :
                 (g->ship_model == 2) ? 14 : 11;
        }
        if (g->rapid_fire_timer > 0) {
            cd >>= 1;
            if (cd < 4) cd = 4;
        }
        g->fire_cooldown = (uint8_t)cd;
    }
}

/* =========================================================================
 * 5. LOGIKA UPDATE, MYSTERY UFO, POWER-UP JATUH & PARTIKEL
 * ========================================================================= */
static void update_background(game_t *g) {
    int i;
    uint32_t fc = frame_count();
    if (fc & 1) {
        for (i = 0; i < NUM_STARS; i++) {
            g->star_old_x[i] = g->star_x[i];
            g->star_old_y[i] = g->star_y[i];
        }
        return;
    }

    for (i = 0; i < NUM_STARS; i++) {
        g->star_old_x[i] = g->star_x[i];
        g->star_old_y[i] = g->star_y[i];
        uint8_t ny = (uint8_t)(g->star_y[i] + 1);
        if (ny >= ARENA_BOT - 2) {
            uint16_t r = rand16();
            uint8_t nx = (uint8_t)(8 + (r & 0x7F) + ((r >> 12) & 0x0F));
            if (nx >= SCREEN_W - 4) nx = SCREEN_W - 6;
            g->star_x[i] = nx;
            g->star_y[i] = ARENA_TOP + 3;
        } else {
            g->star_y[i] = ny;
        }
    }
}

static void update_particles(game_t *g) {
    int i;
    uint32_t fc = frame_count();

    for (i = 0; i < MAX_PARTICLES; i++) {
        if (!g->particles[i].active) continue;

        g->particles[i].old_x = g->particles[i].x;
        g->particles[i].old_y = g->particles[i].y;
        g->particles[i].need_erase = 1;

        g->particles[i].x = (int16_t)(g->particles[i].x + g->particles[i].vx);
        g->particles[i].y = (int16_t)(g->particles[i].y + g->particles[i].vy);

        if ((fc & 3) == 0 && g->particles[i].vy < 4) {
            g->particles[i].vy++;
        }

        if (g->particles[i].life > 0) g->particles[i].life--;

        if (g->particles[i].life == 0 ||
            g->particles[i].y >= ARENA_BOT - 3 ||
            g->particles[i].y <= ARENA_TOP + 1 ||
            g->particles[i].x <= 2 ||
            g->particles[i].x >= SCREEN_W - 4) {
            g->particles[i].active = 0;
        }
    }
}

/* Easter Egg: Mystery Red UFO melintas di bagian atas layar */
static void update_mystery_ufo(game_t *g) {
    if (g->boss.active) return;

    if (!g->ufo_active) {
        if (g->ufo_spawn_timer > 0) {
            g->ufo_spawn_timer--;
            return;
        }
        g->ufo_spawn_timer = g->retro_secret ? 360 : 660;
        g->ufo_active = 1;
        g->ufo_need_erase = 0;
        g->ufo_y = ARENA_TOP + 1;
        if (rand16() & 1) {
            g->ufo_x = 4;
            g->ufo_vx = 1;
        } else {
            g->ufo_x = SCREEN_W - 12;
            g->ufo_vx = -1;
        }
        g->ufo_old_x = g->ufo_x;
        g->ufo_old_y = g->ufo_y;
        return;
    }

    g->ufo_old_x = g->ufo_x;
    g->ufo_old_y = g->ufo_y;
    g->ufo_need_erase = 1;
    g->ufo_x = (int16_t)(g->ufo_x + g->ufo_vx);

    if (g->ufo_x <= 3 || g->ufo_x >= SCREEN_W - 11) {
        g->ufo_active = 0;
    }
}

static void kill_enemy(game_t *g, int idx) {
    g->enemies[idx].old_x = g->enemies[idx].x;
    g->enemies[idx].old_y = g->enemies[idx].y;
    g->enemies[idx].need_erase = 1;
    g->enemies[idx].alive = 0;
    g->enemies_alive--;

    uint8_t c1 = (g->enemies[idx].row_type == 0) ? COL_MAGENTA :
                 (g->enemies[idx].row_type == 1) ? COL_CYAN : COL_YELLOW;
    spawn_particles(g, g->enemies[idx].x + 3, g->enemies[idx].y + 2, 5, c1, COL_ORANGE);

    int base = (g->enemies[idx].row_type == 0) ? 3 :
               (g->enemies[idx].row_type == 1) ? 2 : 1;
    add_score_combo(g, base);
    add_ult_energy(g, 12);

    if ((rand16() & 0x07) == 0) {
        spawn_powerup(g, g->enemies[idx].x, g->enemies[idx].y);
    }
}

static void damage_boss(game_t *g, int dmg, int hit_x, int hit_y) {
    if (!g->boss.active || g->boss.hp <= 0) return;
    g->boss.hp = (int16_t)(g->boss.hp - dmg);
    if (g->boss.hp < 0) g->boss.hp = 0;
    spawn_particles(g, hit_x, hit_y, 3, COL_ORANGE, COL_YELLOW);
    add_ult_energy(g, 4);
    if ((rand16() & 0x0F) == 0) {
        spawn_powerup(g, g->boss.x + 8, g->boss.y + BOSS_H);
    }
}

static void update_ultimate_effects(game_t *g) {
    int i, j;
    uint32_t fc = frame_count();

    if (g->ult_timer > 0) {
        g->ult_timer--;
        if ((g->ult_timer & 7) == 0) g->hud_dirty = 1;
        update_leds(g);

        if (g->ship_model == 0 || g->ship_model == 3) {
            if (g->ult_spawn_cd > 0) {
                g->ult_spawn_cd--;
            } else {
                spawn_ult_proj(g, g->px - 1, g->py - 6, -1, -3, UPROJ_FIREBALL);
                spawn_ult_proj(g, g->px + 1, g->py - 7,  0, -3, UPROJ_FIREBALL);
                spawn_ult_proj(g, g->px + 3, g->py - 6,  1, -3, UPROJ_FIREBALL);
                g->ult_spawn_cd = (g->ship_model == 3) ? 11 : 14;
            }
        } else if (g->ship_model == 1) {
            if (g->ult_spawn_cd > 0) {
                g->ult_spawn_cd--;
            } else {
                uint16_t r = rand16();
                int mx = 12 + (int)(r & 0x7F);
                int mvx = (mx < 30) ? 1 : (mx > 125) ? -1 : (((r >> 8) & 1) ? 1 : -1);
                spawn_ult_proj(g, mx, ARENA_TOP + 2, mvx, 3, UPROJ_METEOR);
                g->ult_spawn_cd = 11;
            }
        } else {
            if (g->beam_active) {
                g->beam_old_x = g->beam_x;
                g->beam_old_top = g->beam_top;
                g->beam_old_bot = g->beam_bot;
                g->beam_need_erase = 1;
            }
            g->beam_active = 1;
            g->beam_x = (int16_t)(g->px - 1);
            if (g->beam_x < 2) g->beam_x = 2;
            if (g->beam_x > SCREEN_W - 12) g->beam_x = SCREEN_W - 12;
            g->beam_bot = (int16_t)(g->py - 1);
            g->beam_top = (int16_t)(g->boss.active ? (ARENA_TOP + 8) : (ARENA_TOP + 2));

            if (g->boss.active &&
                g->beam_x + 10 >= g->boss.x && g->beam_x <= g->boss.x + BOSS_W) {
                g->beam_top = (int16_t)(g->boss.y + BOSS_H - 2);
                if ((fc & 3) == 0) {
                    damage_boss(g, 2, g->beam_x + 4, g->beam_top + 1);
                }
            }

            for (j = 0; j < ENEMY_TOTAL; j++) {
                if (!g->enemies[j].alive) continue;
                if (g->beam_x + 10 >= g->enemies[j].x &&
                    g->beam_x <= g->enemies[j].x + ENEMY_W &&
                    g->enemies[j].y + ENEMY_H >= g->beam_top &&
                    g->enemies[j].y <= g->beam_bot) {
                    kill_enemy(g, j);
                }
            }
            for (j = 0; j < MAX_ROCKS; j++) {
                if (!g->rocks[j].active) continue;
                if (g->beam_x + 10 >= g->rocks[j].x &&
                    g->beam_x <= g->rocks[j].x + ROCK_W &&
                    g->rocks[j].y <= g->beam_bot) {
                    spawn_particles(g, g->rocks[j].x + 3, g->rocks[j].y + 2, 3, COL_ORANGE, COL_YELLOW);
                    g->rocks[j].old_x = g->rocks[j].x;
                    g->rocks[j].old_y = g->rocks[j].y;
                    g->rocks[j].need_erase = 1;
                    g->rocks[j].active = 0;
                    g->score += 1;
                    update_score_display(g);
                }
            }
            for (j = 0; j < MAX_E_BULLETS; j++) {
                if (!g->e_bullets[j].active) continue;
                if (g->beam_x + 10 >= g->e_bullets[j].x &&
                    g->beam_x <= g->e_bullets[j].x + 3 &&
                    g->e_bullets[j].y <= g->beam_bot) {
                    g->e_bullets[j].old_x = g->e_bullets[j].x;
                    g->e_bullets[j].old_y = g->e_bullets[j].y;
                    g->e_bullets[j].need_erase = 1;
                    g->e_bullets[j].active = 0;
                }
            }
        }

        if (g->ult_timer == 0 && g->beam_active) {
            g->beam_old_x = g->beam_x;
            g->beam_old_top = g->beam_top;
            g->beam_old_bot = g->beam_bot;
            g->beam_need_erase = 1;
            g->beam_active = 0;
        }
    } else if (g->ult_energy >= ULT_MAX) {
        update_leds(g);
    }

    for (i = 0; i < MAX_ULT_PROJS; i++) {
        if (!g->ult_projs[i].active) continue;

        g->ult_projs[i].old_x = g->ult_projs[i].x;
        g->ult_projs[i].old_y = g->ult_projs[i].y;
        g->ult_projs[i].need_erase = 1;

        g->ult_projs[i].x = (int16_t)(g->ult_projs[i].x + g->ult_projs[i].vx);
        g->ult_projs[i].y = (int16_t)(g->ult_projs[i].y + g->ult_projs[i].vy);

        int pw = (g->ult_projs[i].type == UPROJ_METEOR) ? 8 : 6;
        int ph = 6;

        if ((fc & 1) == 0) {
            spawn_particles(g, g->ult_projs[i].x + 2, g->ult_projs[i].y + 2,
                            1, COL_ORANGE, COL_RED);
        }

        if (g->ult_projs[i].y <= ARENA_TOP + 1 ||
            g->ult_projs[i].y + ph >= ARENA_BOT - 1 ||
            g->ult_projs[i].x <= 2 ||
            g->ult_projs[i].x + pw >= SCREEN_W - 2) {
            g->ult_projs[i].active = 0;
            continue;
        }

        if (g->boss.active &&
            g->ult_projs[i].x + pw >= g->boss.x &&
            g->ult_projs[i].x <= g->boss.x + BOSS_W &&
            g->ult_projs[i].y + ph >= g->boss.y &&
            g->ult_projs[i].y <= g->boss.y + BOSS_H) {
            damage_boss(g, (g->ult_projs[i].type == UPROJ_METEOR) ? 4 : 3,
                        g->ult_projs[i].x + 3, g->ult_projs[i].y + 3);
            g->ult_projs[i].active = 0;
            continue;
        }

        for (j = 0; j < ENEMY_TOTAL; j++) {
            if (!g->enemies[j].alive) continue;
            if (g->ult_projs[i].x + pw >= g->enemies[j].x &&
                g->ult_projs[i].x <= g->enemies[j].x + ENEMY_W &&
                g->ult_projs[i].y + ph >= g->enemies[j].y &&
                g->ult_projs[i].y <= g->enemies[j].y + ENEMY_H) {
                kill_enemy(g, j);
                if (g->ult_projs[i].type == UPROJ_FIREBALL) {
                    g->ult_projs[i].active = 0;
                    break;
                }
            }
        }
        if (!g->ult_projs[i].active) continue;

        for (j = 0; j < MAX_ROCKS; j++) {
            if (!g->rocks[j].active) continue;
            if (g->ult_projs[i].x + pw >= g->rocks[j].x &&
                g->ult_projs[i].x <= g->rocks[j].x + ROCK_W &&
                g->ult_projs[i].y + ph >= g->rocks[j].y &&
                g->ult_projs[i].y <= g->rocks[j].y + ROCK_H) {
                spawn_particles(g, g->rocks[j].x + 3, g->rocks[j].y + 2, 4, COL_ORANGE, COL_YELLOW);
                g->rocks[j].old_x = g->rocks[j].x;
                g->rocks[j].old_y = g->rocks[j].y;
                g->rocks[j].need_erase = 1;
                g->rocks[j].active = 0;
                g->score += 1;
                update_score_display(g);
            }
        }
    }
}

static void rock_try_spawn(game_t *g) {
    int i;
    int interval = (g->difficulty == 0) ? 68 :
                   (g->difficulty == 1) ? 48 : 32;
    if (g->game_mode == MODE_SURVIVAL) interval >>= 1;

    if (g->rock_spawn_timer > 0) {
        g->rock_spawn_timer--;
        return;
    }
    g->rock_spawn_timer = (uint8_t)interval;

    int max_active = (g->game_mode == MODE_SURVIVAL) ? MAX_ROCKS : 3;
    for (i = 0; i < max_active; i++) {
        if (!g->rocks[i].active && !g->rocks[i].need_erase) {
            uint16_t r = rand16();
            g->rocks[i].active = 1;
            g->rocks[i].need_erase = 0;
            g->rocks[i].x = (int16_t)(12 + (int)(r & 0x7F));
            g->rocks[i].y = ARENA_TOP + 2;
            g->rocks[i].old_x = g->rocks[i].x;
            g->rocks[i].old_y = g->rocks[i].y;
            int vy = 1 + (int)((r >> 6) & 1) + (g->wave >> 2);
            if (g->game_mode == MODE_SURVIVAL) vy += 1;
            if (vy > 3) vy = 3;
            g->rocks[i].vy = (int8_t)vy;
            return;
        }
    }
}

static void damage_player(game_t *g) {
    g->lives--;
    g->invuln_timer = 60;
    g->double_shot_timer = 0;
    g->rapid_fire_timer = 0;
    g->combo = 0;
    g->combo_timer = 0;
    g->hud_dirty = 1;
    spawn_particles(g, g->px + 3, g->py + 2, 6, COL_RED, COL_YELLOW);
    update_leds(g);

    if (g->lives <= 0) {
        g->victory = 0;
        g->state = ST_GAMEOVER;
        g->need_full_redraw = 1;
        led_set(0xAAAA);
    }
}

static void spawn_enemy_bullet(game_t *g, int x, int y, int vx, int vy, uint8_t is_boss) {
    int i;
    for (i = 0; i < MAX_E_BULLETS; i++) {
        if (!g->e_bullets[i].active && !g->e_bullets[i].need_erase) {
            g->e_bullets[i].active = 1;
            g->e_bullets[i].need_erase = 0;
            g->e_bullets[i].is_boss = is_boss;
            g->e_bullets[i].x = (int16_t)x;
            g->e_bullets[i].y = (int16_t)y;
            g->e_bullets[i].old_x = g->e_bullets[i].x;
            g->e_bullets[i].old_y = g->e_bullets[i].y;
            g->e_bullets[i].vx = (int8_t)vx;
            g->e_bullets[i].vy = (int8_t)vy;
            return;
        }
    }
}

static void enemy_try_shoot(game_t *g) {
    int i;
    uint16_t r = rand16();
    uint16_t threshold = (g->difficulty == 0) ? 1600 :
                         (g->difficulty == 1) ? 2800 : 4400;
    if (r > threshold) return;

    int start_idx = (int)((r >> 3) & 0x1F);
    if (start_idx >= ENEMY_TOTAL) start_idx -= ENEMY_TOTAL;

    for (i = 0; i < ENEMY_TOTAL; i++) {
        int idx = start_idx + i;
        if (idx >= ENEMY_TOTAL) idx -= ENEMY_TOTAL;
        if (g->enemies[idx].alive) {
            spawn_enemy_bullet(g, g->enemies[idx].x + 3, g->enemies[idx].y + ENEMY_H, 0, 2, 0);
            return;
        }
    }
}

static void game_update(game_t *g) {
    int i, j, k;
    if (g->state != ST_PLAY) return;

    update_background(g);
    update_particles(g);
    update_mystery_ufo(g);
    rock_try_spawn(g);
    powerup_try_spawn_top(g);

    if (g->combo_timer > 0) {
        g->combo_timer--;
        if (g->combo_timer == 0 && g->combo > 0) {
            g->combo = 0;
            g->hud_dirty = 1;
        }
    }
    if (g->double_shot_timer > 0) {
        g->double_shot_timer--;
        if (g->double_shot_timer == 0) update_leds(g);
    }
    if (g->rapid_fire_timer > 0) {
        g->rapid_fire_timer--;
        if (g->rapid_fire_timer == 0) update_leds(g);
    }
    if (g->invuln_timer > 0) g->invuln_timer--;

    update_ultimate_effects(g);

    /* 1. Update Peluru Pemain */
    for (i = 0; i < MAX_P_BULLETS; i++) {
        if (!g->p_bullets[i].active) continue;
        g->p_bullets[i].old_x = g->p_bullets[i].x;
        g->p_bullets[i].old_y = g->p_bullets[i].y;
        g->p_bullets[i].need_erase = 1;

        g->p_bullets[i].x = (int16_t)(g->p_bullets[i].x + g->p_bullets[i].vx);
        g->p_bullets[i].y = (int16_t)(g->p_bullets[i].y + g->p_bullets[i].vy);

        if (g->p_bullets[i].y <= ARENA_TOP + 1 ||
            g->p_bullets[i].x <= 2 || g->p_bullets[i].x >= SCREEN_W - 4) {
            g->p_bullets[i].active = 0;
            continue;
        }

        /* Tabrakan dengan Mystery Red UFO (Easter Egg Jadul!) */
        if (g->ufo_active &&
            g->p_bullets[i].x + 2 >= g->ufo_x &&
            g->p_bullets[i].x <= g->ufo_x + 8 &&
            g->p_bullets[i].y <= g->ufo_y + 5 &&
            g->p_bullets[i].y + 5 >= g->ufo_y) {
            g->p_bullets[i].active = 0;
            g->ufo_old_x = g->ufo_x;
            g->ufo_old_y = g->ufo_y;
            g->ufo_need_erase = 1;
            g->ufo_active = 0;
            spawn_particles(g, g->ufo_x + 4, g->ufo_y + 2, 8, COL_YELLOW, COL_MAGENTA);
            spawn_powerup(g, g->ufo_x, g->ufo_y + 2);
            g->score = (uint16_t)(g->score + 20);
            add_ult_energy(g, 25);
            update_score_display(g);
            continue;
        }

        for (j = 0; j < NUM_SHIELDS; j++) {
            if (g->shields[j].hp > 0 &&
                g->p_bullets[i].x + 2 >= g->shields[j].x &&
                g->p_bullets[i].x <= g->shields[j].x + SHIELD_W &&
                g->p_bullets[i].y <= SHIELD_Y + SHIELD_H &&
                g->p_bullets[i].y + 5 >= SHIELD_Y) {
                g->p_bullets[i].active = 0;
                g->shields[j].hp--;
                g->shields[j].dirty = 1;
                break;
            }
        }
        if (!g->p_bullets[i].active) continue;

        for (k = 0; k < MAX_ROCKS; k++) {
            if (!g->rocks[k].active) continue;
            if (g->p_bullets[i].x + 2 >= g->rocks[k].x &&
                g->p_bullets[i].x <= g->rocks[k].x + ROCK_W &&
                g->p_bullets[i].y <= g->rocks[k].y + ROCK_H &&
                g->p_bullets[i].y + 5 >= g->rocks[k].y) {
                g->p_bullets[i].active = 0;
                g->rocks[k].old_x = g->rocks[k].x;
                g->rocks[k].old_y = g->rocks[k].y;
                g->rocks[k].need_erase = 1;
                g->rocks[k].active = 0;
                spawn_particles(g, g->rocks[k].x + 3, g->rocks[k].y + 2, 4, COL_GRAY, COL_ORANGE);
                g->score += 1;
                add_ult_energy(g, 8);
                update_score_display(g);
                break;
            }
        }
        if (!g->p_bullets[i].active) continue;

        if (g->boss.active) {
            if (g->p_bullets[i].x + 2 >= g->boss.x &&
                g->p_bullets[i].x <= g->boss.x + BOSS_W &&
                g->p_bullets[i].y <= g->boss.y + BOSS_H &&
                g->p_bullets[i].y + 5 >= g->boss.y) {
                g->p_bullets[i].active = 0;
                damage_boss(g, 1, g->p_bullets[i].x, g->boss.y + BOSS_H - 2);
                continue;
            }
        }

        for (j = 0; j < ENEMY_TOTAL; j++) {
            if (!g->enemies[j].alive) continue;
            if (g->p_bullets[i].x + 2 >= g->enemies[j].x &&
                g->p_bullets[i].x <= g->enemies[j].x + ENEMY_W &&
                g->p_bullets[i].y <= g->enemies[j].y + ENEMY_H &&
                g->p_bullets[i].y + 5 >= g->enemies[j].y) {
                g->p_bullets[i].active = 0;
                kill_enemy(g, j);
                break;
            }
        }
    }

    /* 2. Logika Boss atau Formasi Musuh */
    if (g->boss.active) {
        if (g->boss.hp <= 0) {
            g->score += 25;
            update_score_display(g);
            if (g->wave >= 3) {
                g->victory = 1;
                g->state = ST_GAMEOVER;
                g->need_full_redraw = 1;
                led_set(0xFFFF);
                return;
            }
            g->wave++;
            spawn_wave(g);
            g->need_full_redraw = 1;
            return;
        }

        g->boss.old_x = g->boss.x;
        g->boss.old_y = g->boss.y;
        g->boss.x = (int16_t)(g->boss.x + g->boss.vx);
        if (g->boss.x <= 6 || g->boss.x + BOSS_W >= SCREEN_W - 6) {
            g->boss.vx = (int8_t)(-g->boss.vx);
        }

        if (g->boss.shoot_timer > 0) {
            g->boss.shoot_timer--;
        } else {
            int cx = g->boss.x + (BOSS_W >> 1) - 1;
            int cy = g->boss.y + BOSS_H;
            spawn_enemy_bullet(g, cx, cy, -1, 2, 1);
            spawn_enemy_bullet(g, cx, cy,  0, 2, 1);
            spawn_enemy_bullet(g, cx, cy,  1, 2, 1);
            int cd = 46 - (g->wave << 3) - (g->difficulty << 2);
            if (cd < 18) cd = 18;
            g->boss.shoot_timer = (int16_t)cd;
        }
    } else {
        if (g->enemies_alive == 0) {
            if (g->game_mode == MODE_CLASSIC && g->wave >= 5) {
                g->victory = 1;
                g->state = ST_GAMEOVER;
                g->need_full_redraw = 1;
                led_set(0xFFFF);
                return;
            }
            g->wave++;
            update_score_display(g);
            spawn_wave(g);
            g->need_full_redraw = 1;
            return;
        }

        if (g->enemy_move_timer > 0) {
            g->enemy_move_timer--;
        } else {
            g->enemy_move_timer = g->enemy_move_delay;
            g->enemy_anim ^= 1; /* Toggle animasi kaki/sayap alien ala Space Invaders */
            int hit_edge = 0;

            for (i = 0; i < ENEMY_TOTAL; i++) {
                if (!g->enemies[i].alive) continue;
                if (g->enemy_dir > 0 && g->enemies[i].x + ENEMY_W >= SCREEN_W - 6) {
                    hit_edge = 1;
                    break;
                }
                if (g->enemy_dir < 0 && g->enemies[i].x <= 6) {
                    hit_edge = 1;
                    break;
                }
            }

            for (i = 0; i < ENEMY_TOTAL; i++) {
                if (!g->enemies[i].alive) continue;
                g->enemies[i].old_x = g->enemies[i].x;
                g->enemies[i].old_y = g->enemies[i].y;
                g->enemies[i].need_erase = 1;

                if (hit_edge) {
                    g->enemies[i].y = (int16_t)(g->enemies[i].y + 4);
                } else {
                    g->enemies[i].x = (int16_t)(g->enemies[i].x + (g->enemy_dir << 1));
                }

                if (g->enemies[i].y + ENEMY_H >= SHIELD_Y) {
                    g->victory = 0;
                    g->state = ST_GAMEOVER;
                    g->need_full_redraw = 1;
                    led_set(0xAAAA);
                    return;
                }

                if (g->invuln_timer == 0 &&
                    g->px + PLAYER_W >= g->enemies[i].x &&
                    g->px <= g->enemies[i].x + ENEMY_W &&
                    g->py + PLAYER_H >= g->enemies[i].y &&
                    g->py <= g->enemies[i].y + ENEMY_H) {
                    damage_player(g);
                    if (g->state != ST_PLAY) return;
                }
            }

            if (hit_edge) g->enemy_dir = (int8_t)(-g->enemy_dir);
        }

        enemy_try_shoot(g);
    }

    /* 3. Update Peluru Musuh / Boss */
    for (i = 0; i < MAX_E_BULLETS; i++) {
        if (!g->e_bullets[i].active) continue;
        g->e_bullets[i].old_x = g->e_bullets[i].x;
        g->e_bullets[i].old_y = g->e_bullets[i].y;
        g->e_bullets[i].need_erase = 1;

        g->e_bullets[i].x = (int16_t)(g->e_bullets[i].x + g->e_bullets[i].vx);
        g->e_bullets[i].y = (int16_t)(g->e_bullets[i].y + g->e_bullets[i].vy);

        if (g->e_bullets[i].y + 5 >= ARENA_BOT - 1 ||
            g->e_bullets[i].x <= 2 || g->e_bullets[i].x >= SCREEN_W - 5) {
            g->e_bullets[i].active = 0;
            continue;
        }

        for (j = 0; j < NUM_SHIELDS; j++) {
            if (g->shields[j].hp > 0 &&
                g->e_bullets[i].x + 3 >= g->shields[j].x &&
                g->e_bullets[i].x <= g->shields[j].x + SHIELD_W &&
                g->e_bullets[i].y + 5 >= SHIELD_Y &&
                g->e_bullets[i].y <= SHIELD_Y + SHIELD_H) {
                g->e_bullets[i].active = 0;
                g->shields[j].hp--;
                g->shields[j].dirty = 1;
                spawn_particles(g, g->e_bullets[i].x, SHIELD_Y, 2, COL_CYAN, COL_WHITE);
                break;
            }
        }
        if (!g->e_bullets[i].active) continue;

        if (g->invuln_timer == 0 &&
            g->e_bullets[i].x + 3 >= g->px &&
            g->e_bullets[i].x <= g->px + PLAYER_W &&
            g->e_bullets[i].y + 5 >= g->py &&
            g->e_bullets[i].y <= g->py + PLAYER_H) {
            g->e_bullets[i].active = 0;
            damage_player(g);
            if (g->state != ST_PLAY) return;
        }
    }

    /* 4. Update Batu Meteor */
    for (i = 0; i < MAX_ROCKS; i++) {
        if (!g->rocks[i].active) continue;
        g->rocks[i].old_x = g->rocks[i].x;
        g->rocks[i].old_y = g->rocks[i].y;
        g->rocks[i].need_erase = 1;

        g->rocks[i].y = (int16_t)(g->rocks[i].y + g->rocks[i].vy);

        if (g->rocks[i].y + ROCK_H >= ARENA_BOT - 1) {
            g->rocks[i].active = 0;
            continue;
        }

        for (j = 0; j < NUM_SHIELDS; j++) {
            if (g->shields[j].hp > 0 &&
                g->rocks[i].x + ROCK_W >= g->shields[j].x &&
                g->rocks[i].x <= g->shields[j].x + SHIELD_W &&
                g->rocks[i].y + ROCK_H >= SHIELD_Y &&
                g->rocks[i].y <= SHIELD_Y + SHIELD_H) {
                g->rocks[i].active = 0;
                spawn_particles(g, g->rocks[i].x + 3, SHIELD_Y, 3, COL_GRAY, COL_YELLOW);
                g->shields[j].hp = (g->shields[j].hp > 2) ? (uint8_t)(g->shields[j].hp - 2) : 0;
                g->shields[j].dirty = 1;
                break;
            }
        }
        if (!g->rocks[i].active) continue;

        if (g->invuln_timer == 0 &&
            g->rocks[i].x + ROCK_W >= g->px &&
            g->rocks[i].x <= g->px + PLAYER_W &&
            g->rocks[i].y + ROCK_H >= g->py &&
            g->rocks[i].y <= g->py + PLAYER_H) {
            g->rocks[i].active = 0;
            damage_player(g);
            if (g->state != ST_PLAY) return;
        }
    }

    /* 5. Update Power-Up Jatuh (turun dari atas ke bawah, hilang bersih di bawah) */
    for (i = 0; i < MAX_POWERUPS; i++) {
        if (!g->powerups[i].active) continue;

        g->powerups[i].old_x = g->powerups[i].x;
        g->powerups[i].old_y = g->powerups[i].y;
        g->powerups[i].need_erase = 1;
        g->powerups[i].y = (int16_t)(g->powerups[i].y + 1);

        for (j = 0; j < NUM_SHIELDS; j++) {
            if (g->shields[j].hp > 0 &&
                g->powerups[i].x + PU_W >= g->shields[j].x &&
                g->powerups[i].x <= g->shields[j].x + SHIELD_W &&
                g->powerups[i].y + PU_H >= SHIELD_Y - 1 &&
                g->powerups[i].y <= SHIELD_Y + SHIELD_H + 1) {
                g->shields[j].dirty = 1;
            }
        }

        if (g->powerups[i].y + PU_H >= ARENA_BOT - 1) {
            g->powerups[i].active = 0;
            continue;
        }

        if (g->powerups[i].x + PU_W >= g->px &&
            g->powerups[i].x <= g->px + PLAYER_W &&
            g->powerups[i].y + PU_H >= g->py &&
            g->powerups[i].y <= g->py + PLAYER_H) {
            g->powerups[i].active = 0;
            apply_powerup(g, g->powerups[i].type);
        }
    }
}

/* =========================================================================
 * 6. RENDER UI RETRO ARCADE 80-AN & GAMEPLAY
 * ========================================================================= */
static void draw_stat_bar(int x, int y, const char *lbl, int val, uint8_t col) {
    int i;
    fb_text(x, y, lbl, COL_GRAY);
    int bx = x + 22;
    for (i = 0; i < 4; i++) {
        fb_rect(bx, y, 11, 5, (i < val) ? col : COL_DARKBLUE);
        bx += 14;
    }
}

static void draw_menu(const game_t *g) {
    int i;
    fb_clear(COL_BLACK);
    for (i = 0; i < NUM_STARS; i++) {
        fb_pixel(g->star_x[i], g->star_y[i], g->star_col[i]);
    }
    draw_retro_cabinet_frame(g->retro_secret ? COL_YELLOW : COL_CYAN, COL_BLUE);

    /* Marquee Judul Retro + Garis Scanline CRT */
    fb_rect(5, 5, SCREEN_W - 10, 20, COL_DARKBLUE);
    for (i = 6; i < 24; i += 2) {
        fb_rect(5, i, SCREEN_W - 10, 1, COL_BLACK);
    }
    int tw = fb_text_width("SPACE RV32", 2);
    fb_text_big(((SCREEN_W - tw) >> 1) + 1, 8, "SPACE RV32", COL_RED, 2);
    fb_text_big((SCREEN_W - tw) >> 1, 7, "SPACE RV32", COL_YELLOW, 2);

    /* Status Arcade / Easter Egg Banner */
    if (g->retro_secret) {
        fb_text_center(27, "* 1981 RETRO MODE *", COL_YELLOW);
    } else {
        fb_text(44, 27, "HI-SCORE:", COL_GRAY);
        fb_number(44 + fb_text_width("HI-SCORE: ", 1), 27, g->high_score, COL_YELLOW);
    }

    fb_frame(7, 36, SCREEN_W - 14, 43, COL_DARKBLUE);
    int vx = 11 + fb_text_width("[A/D] MODE: ", 1);

    fb_text(11, 39, "[A/D] MODE:", COL_WHITE);
    fb_text(vx, 39, mode_name(g->game_mode),
            (g->game_mode == MODE_CLASSIC) ? COL_CYAN :
            (g->game_mode == MODE_BOSS)    ? COL_MAGENTA : COL_ORANGE);

    fb_text(11, 49, "[W/S] LVL :", COL_WHITE);
    fb_text(vx, 49,
            (g->difficulty == 0) ? "SANTAI" : (g->difficulty == 1) ? "NORMAL" : "GANAS",
            (g->difficulty == 0) ? COL_GREEN : (g->difficulty == 1) ? COL_YELLOW : COL_RED);

    fb_text(11, 59, "[C] HANGAR:", COL_WHITE);
    fb_sprite(vx, 58, SPR_SHIPS[g->ship_model], 8, 6,
              g->retro_secret && g->ship_model == 3 ? COL_YELLOW : SHIP_COLORS[g->ship_color_idx]);
    fb_text(vx + 11, 59, ship_name(g->ship_model),
            g->retro_secret && g->ship_model == 3 ? COL_YELLOW : SHIP_COLORS[g->ship_color_idx]);

    fb_text(11, 69, "ULTI SKILL:", COL_GRAY);
    fb_text(vx, 69, ship_ult_name(g->ship_model), COL_ORANGE);

    fb_text_center(82, "WASD:GERAK  SPC:TEMBAK", COL_GRAY);
    fb_text_center(91, "SPC+ENT:ULTI  P:JEDA", COL_YELLOW);

    fb_rect(26, 102, 108, 11, g->retro_secret ? COL_YELLOW : COL_CYAN);
    fb_text_center(105, "ENTER : INSERT COIN", COL_BLACK);
}

static void draw_custom_hangar(const game_t *g) {
    int i;
    fb_clear(COL_BLACK);
    draw_retro_cabinet_frame(COL_YELLOW, COL_ORANGE);

    fb_rect(5, 5, SCREEN_W - 10, 11, COL_DARKBLUE);
    fb_text_center(8, "HANGAR SPESIFIKASI", COL_YELLOW);

    fb_frame(8, 19, 52, 46, COL_CYAN);
    fb_text(12, 30, "<", COL_YELLOW);
    fb_text(53, 30, ">", COL_YELLOW);
    uint8_t scol = (g->ship_model == 3) ? COL_YELLOW : SHIP_COLORS[g->ship_color_idx];
    fb_sprite(30, 28, SPR_SHIPS[g->ship_model], 8, 6, scol);

    int nw = fb_text_width(ship_name(g->ship_model), 1);
    fb_text(8 + ((52 - nw) >> 1), 45, ship_name(g->ship_model), scol);

    int sx = 13;
    for (i = 0; i < 4; i++) {
        fb_rect(sx, 55, 8, 5, SHIP_COLORS[i]);
        if (i == g->ship_color_idx) fb_frame(sx - 1, 54, 10, 7, COL_WHITE);
        sx += 11;
    }

    fb_frame(64, 19, 88, 46, COL_DARKBLUE);
    draw_stat_bar(68, 23, "HP ", (g->ship_model >= 2) ? 4 : 3, COL_RED);
    draw_stat_bar(68, 33, "SPD", (g->ship_model == 1 || g->ship_model == 3) ? 4 : (g->ship_model == 0) ? 3 : 2, COL_CYAN);
    draw_stat_bar(68, 43, "FIR", (g->ship_model == 1 || g->ship_model == 3) ? 4 : (g->ship_model == 0) ? 3 : 2, COL_YELLOW);
    draw_stat_bar(68, 53, "SHD", (g->ship_model == 2) ? 4 : 3, COL_GREEN);

    fb_frame(8, 69, 144, 24, COL_ORANGE);
    fb_text(13, 73, "ULTI:", COL_ORANGE);
    fb_text(13 + fb_text_width("ULTI: ", 1), 73, ship_ult_name(g->ship_model), COL_YELLOW);

    fb_text(13, 83,
            (g->ship_model == 0) ? "3 BOLA API + OVERDRIVE" :
            (g->ship_model == 1) ? "HUJAN METEOR BERAPI" :
            (g->ship_model == 2) ? "SEMBURAN API + PERISAI" :
                                   "5 GALAXY SWARM + TWIN",
            COL_WHITE);

    fb_text_center(96,  "[A/D] MODEL  [W/S] WARNA", COL_GRAY);
    fb_text_center(105, "ENT:TERBANG  ESC:MENU", COL_GREEN);
}

static void draw_gameover(const game_t *g) {
    fb_clear(COL_BLACK);
    uint8_t bcol = g->victory ? COL_GREEN : COL_RED;
    draw_retro_cabinet_frame(bcol, COL_YELLOW);

    const char *title = g->victory ? "VICTORY!" : "GAME OVER";
    int tw = fb_text_width(title, 2);
    fb_text_big(((SCREEN_W - tw) >> 1) + 1, 12, title, COL_DARKBLUE, 2);
    fb_text_big((SCREEN_W - tw) >> 1, 11, title, bcol, 2);

    fb_text_center(31,
                   g->victory ? "GALAKSI BERHASIL AMAN!" : "ARMADA MUSUH MENANG",
                   g->victory ? COL_CYAN : COL_ORANGE);

    fb_frame(16, 42, 128, 46, COL_DARKBLUE);
    int vx = 22 + fb_text_width("HIGH SCORE: ", 1);

    fb_text(22, 46, "MODE      :", COL_GRAY);
    fb_text(vx, 46, mode_name(g->game_mode), COL_CYAN);

    fb_text(22, 56, "STAGE/WAVE:", COL_GRAY);
    fb_number(vx, 56, g->wave, COL_WHITE);

    fb_text(22, 66, "SKOR AKHIR:", COL_GRAY);
    fb_number(vx, 66, g->score, COL_YELLOW);

    fb_text(22, 76, "HIGH SCORE:", COL_GRAY);
    fb_number(vx, 76, g->high_score, g->new_hi ? COL_GREEN : COL_WHITE);

    fb_text_center(94,  "ENTER : CONTINUE", COL_GREEN);
    fb_text_center(104, "ESC   : TITLE SCREEN", COL_CYAN);
}

static void draw_boss_hp_bar(const boss_t *b) {
    fb_frame(47, ARENA_TOP + 1, 66, 6, COL_WHITE);
    fb_rect(48, ARENA_TOP + 2, 64, 4, COL_BLACK);

    int bw = (b->max_hp == 32) ? (b->hp << 1) :
             (b->max_hp == 64) ? b->hp : (b->hp >> 1);
    if (b->hp > 0 && bw < 2) bw = 2;
    if (bw > 64) bw = 64;

    uint8_t hpcol = (bw > 36) ? COL_GREEN : (bw > 18) ? COL_YELLOW : COL_RED;
    if (bw > 0) fb_rect(48, ARENA_TOP + 2, bw, 4, hpcol);
}

static void draw_powerup_capsule(const powerup_t *p, uint32_t fc) {
    uint8_t col;
    const char *tag;

    if (p->type == PU_DOUBLE) {
        col = COL_YELLOW;
        tag = "D";
    } else if (p->type == PU_RAPID) {
        col = COL_ORANGE;
        tag = "R";
    } else if (p->type == PU_SHIELD) {
        col = COL_CYAN;
        tag = "S";
    } else if (p->type == PU_HEAL) {
        col = COL_GREEN;
        tag = "H";
    } else {
        col = COL_MAGENTA;
        tag = "U";
    }

    fb_rect(p->x, p->y, PU_W, PU_H, COL_BLACK);
    fb_frame(p->x, p->y, PU_W, PU_H, (fc & 4) ? COL_WHITE : col);
    fb_text(p->x + 2, p->y + 1, tag, col);
}

static void game_draw(game_t *g) {
    int i;
    uint32_t fc = frame_count();

    if (g->state == ST_MENU) {
        if (g->need_full_redraw) {
            draw_menu(g);
            g->need_full_redraw = 0;
        }
        return;
    }

    if (g->state == ST_CUSTOM) {
        if (g->need_full_redraw) {
            draw_custom_hangar(g);
            g->need_full_redraw = 0;
        }
        fb_rect(32, 34, 4, 4, COL_BLACK);
        fb_rect(33, 34, 2, (fc & 4) ? 3 : 2, (fc & 4) ? COL_ORANGE : COL_YELLOW);
        return;
    }

    if (g->state == ST_PAUSE) {
        if (g->need_full_redraw) {
            fb_rect(28, 38, 104, 44, COL_DARKBLUE);
            fb_frame(28, 38, 104, 44, COL_YELLOW);
            fb_frame(30, 40, 100, 40, COL_BLUE);
            fb_text_center(46, "PAUSE", COL_YELLOW);
            fb_text_center(59, "P / ENT : RESUME", COL_WHITE);
            fb_text_center(69, "ESC     : TITLE", COL_CYAN);
            g->need_full_redraw = 0;
        }
        return;
    }

    if (g->state == ST_GAMEOVER) {
        if (g->need_full_redraw) {
            draw_gameover(g);
            g->need_full_redraw = 0;
        }
        return;
    }

    /* ======================== STATE ST_PLAY ======================== */
    if (g->need_full_redraw) {
        fb_clear(COL_BLACK);
        draw_hud(g);
        g->hud_dirty = 0;
        for (i = 0; i < NUM_SHIELDS; i++) g->shields[i].dirty = 1;
        g->need_full_redraw = 0;
    }

    /* --- TAHAP 1: HAPUS POSISI LAMA (DIRTY-RECTANGLE BERSIH) --- */
    for (i = 0; i < NUM_STARS; i++) {
        fb_pixel(g->star_old_x[i], g->star_old_y[i], COL_BLACK);
    }
    for (i = 0; i < MAX_PARTICLES; i++) {
        if (g->particles[i].need_erase) {
            erase_box(g->particles[i].old_x, g->particles[i].old_y, 2, 2);
            g->particles[i].need_erase = 0;
        }
    }
    for (i = 0; i < MAX_P_BULLETS; i++) {
        if (g->p_bullets[i].need_erase) {
            erase_box(g->p_bullets[i].old_x, g->p_bullets[i].old_y, 2, 5);
            g->p_bullets[i].need_erase = 0;
        }
    }
    for (i = 0; i < MAX_E_BULLETS; i++) {
        if (g->e_bullets[i].need_erase) {
            erase_box(g->e_bullets[i].old_x, g->e_bullets[i].old_y, 3, 5);
            g->e_bullets[i].need_erase = 0;
        }
    }
    for (i = 0; i < MAX_ROCKS; i++) {
        if (g->rocks[i].need_erase) {
            erase_box(g->rocks[i].old_x, g->rocks[i].old_y, ROCK_W, ROCK_H);
            g->rocks[i].need_erase = 0;
        }
    }
    for (i = 0; i < MAX_POWERUPS; i++) {
        if (g->powerups[i].need_erase) {
            erase_box(g->powerups[i].old_x, g->powerups[i].old_y, PU_W, PU_H);
            g->powerups[i].need_erase = 0;
        }
    }
    for (i = 0; i < MAX_ULT_PROJS; i++) {
        if (g->ult_projs[i].need_erase) {
            int pw = (g->ult_projs[i].type == UPROJ_METEOR) ? 8 : 6;
            erase_box(g->ult_projs[i].old_x, g->ult_projs[i].old_y, pw, 6);
            g->ult_projs[i].need_erase = 0;
        }
    }
    if (g->beam_need_erase) {
        int bh = g->beam_old_bot - g->beam_old_top;
        if (bh > 0) erase_box(g->beam_old_x, g->beam_old_top, 10, bh);
        g->beam_need_erase = 0;
    }
    if (g->ufo_need_erase) {
        erase_box(g->ufo_old_x, g->ufo_old_y, 8, 5);
        g->ufo_need_erase = 0;
    }
    for (i = 0; i < ENEMY_TOTAL; i++) {
        if (g->enemies[i].need_erase) {
            erase_box(g->enemies[i].old_x, g->enemies[i].old_y, ENEMY_W, ENEMY_H);
            g->enemies[i].need_erase = 0;
        }
    }
    if (g->boss.active && g->boss.old_x != g->boss.x) {
        erase_box(g->boss.old_x, g->boss.old_y, BOSS_W, BOSS_H);
    }
    erase_box(g->old_px, g->old_py, PLAYER_W, PLAYER_H + 3);

    /* --- TAHAP 2: GAMBAR ULANG ENTITAS AKTIF --- */

    /* 1. Retro Side Rails & Background Bintang */
    fb_rect(0, ARENA_TOP + 1, 1, ARENA_BOT - ARENA_TOP - 1, COL_DARKBLUE);
    fb_rect(SCREEN_W - 1, ARENA_TOP + 1, 1, ARENA_BOT - ARENA_TOP - 1, COL_DARKBLUE);
    for (i = 0; i < NUM_STARS; i++) {
        fb_pixel(g->star_x[i], g->star_y[i], g->star_col[i]);
    }

    /* 2. Perisai Pelindung */
    for (i = 0; i < NUM_SHIELDS; i++) {
        if (g->shields[i].dirty) {
            fb_rect(g->shields[i].x, SHIELD_Y, SHIELD_W, SHIELD_H, COL_BLACK);
            g->shields[i].dirty = 0;
        }
        if (g->shields[i].hp > 0) {
            uint8_t scol = (g->shields[i].hp >= 5) ? COL_CYAN :
                           (g->shields[i].hp >= 3) ? COL_YELLOW : COL_RED;
            int h_draw = (g->shields[i].hp > 3) ? SHIELD_H : 3;
            fb_rect(g->shields[i].x, SHIELD_Y + (SHIELD_H - h_draw),
                    SHIELD_W, h_draw, scol);
        }
    }

    /* 3. TITAN Inferno Beam */
    if (g->beam_active) {
        int bh = g->beam_bot - g->beam_top;
        if (bh > 0) {
            uint8_t c_out = (fc & 2) ? COL_RED : COL_ORANGE;
            uint8_t c_mid = (fc & 2) ? COL_ORANGE : COL_YELLOW;
            uint8_t c_in  = (fc & 2) ? COL_YELLOW : COL_WHITE;
            fb_rect(g->beam_x,     g->beam_top, 10, bh, c_out);
            fb_rect(g->beam_x + 2, g->beam_top,  6, bh, c_mid);
            fb_rect(g->beam_x + 4, g->beam_top,  2, bh, c_in);
        }
    }

    /* 4. Easter Egg: Mystery Red UFO di Puncak Arena */
    if (g->ufo_active) {
        fb_sprite(g->ufo_x, g->ufo_y, SPR_MYSTERY, 8, 5, (fc & 4) ? COL_RED : COL_YELLOW);
    }

    /* 5. Boss Mothership & Health Bar */
    if (g->boss.active) {
        draw_boss_hp_bar(&g->boss);
        fb_sprite(g->boss.x,      g->boss.y, SPR_BOSS_L, 8, 6, COL_MAGENTA);
        fb_sprite(g->boss.x + 8,  g->boss.y, SPR_BOSS_C, 8, 6, COL_RED);
        fb_sprite(g->boss.x + 16, g->boss.y, SPR_BOSS_R, 8, 6, COL_MAGENTA);
        fb_rect(g->boss.x + 4, g->boss.y + 6, 16, 2, COL_ORANGE);
        fb_rect(g->boss.x + 10, g->boss.y + 8, 4, 2, (fc & 4) ? COL_YELLOW : COL_RED);
    }

    /* 6. Formasi Musuh (Animasi 2-Frame ala Space Invaders) */
    for (i = 0; i < ENEMY_TOTAL; i++) {
        if (!g->enemies[i].alive) continue;
        const uint8_t *spr = (g->enemies[i].row_type == 0) ? SPR_UFO[g->enemy_anim] :
                             (g->enemies[i].row_type == 1) ? SPR_CRAB[g->enemy_anim] :
                                                             SPR_DRONE[g->enemy_anim];
        uint8_t ecol = (g->enemies[i].row_type == 0) ? COL_MAGENTA :
                       (g->enemies[i].row_type == 1) ? COL_CYAN : COL_GREEN;
        fb_sprite(g->enemies[i].x, g->enemies[i].y, spr, 8, 6, ecol);
    }

    /* 7. Batu Meteor */
    for (i = 0; i < MAX_ROCKS; i++) {
        if (!g->rocks[i].active) continue;
        fb_sprite(g->rocks[i].x, g->rocks[i].y, SPR_ROCK, 8, ROCK_H, COL_GRAY);
    }

    /* 8. Kapsul Power-Up Jatuh */
    for (i = 0; i < MAX_POWERUPS; i++) {
        if (!g->powerups[i].active) continue;
        draw_powerup_capsule(&g->powerups[i], fc);
    }

    /* 9. Peluru Pemain */
    for (i = 0; i < MAX_P_BULLETS; i++) {
        if (!g->p_bullets[i].active) continue;
        uint8_t bcol = (g->rapid_fire_timer > 0)  ? COL_ORANGE :
                       (g->double_shot_timer > 0) ? COL_CYAN : COL_YELLOW;
        fb_rect(g->p_bullets[i].x, g->p_bullets[i].y, 2, 5, bcol);
        fb_rect(g->p_bullets[i].x, g->p_bullets[i].y, 2, 2, COL_WHITE);
    }

    /* 10. Peluru Musuh & Boss */
    for (i = 0; i < MAX_E_BULLETS; i++) {
        if (!g->e_bullets[i].active) continue;
        uint8_t outer = g->e_bullets[i].is_boss ? COL_MAGENTA : COL_RED;
        uint8_t core  = (fc & 2) ? COL_WHITE : COL_YELLOW;
        fb_rect(g->e_bullets[i].x, g->e_bullets[i].y, 3, 5, outer);
        fb_rect(g->e_bullets[i].x + 1, g->e_bullets[i].y + 1, 1, 3, core);
    }

    /* 11. Proyektil Ulti */
    for (i = 0; i < MAX_ULT_PROJS; i++) {
        if (!g->ult_projs[i].active) continue;
        if (g->ult_projs[i].type == UPROJ_FIREBALL) {
            fb_sprite(g->ult_projs[i].x, g->ult_projs[i].y, SPR_FIREBALL, 6, 6,
                      (fc & 2) ? COL_ORANGE : COL_RED);
            fb_rect(g->ult_projs[i].x + 2, g->ult_projs[i].y + 2, 2, 2, COL_WHITE);
        } else {
            fb_sprite(g->ult_projs[i].x, g->ult_projs[i].y, SPR_FMETEOR, 8, 6,
                      (fc & 2) ? COL_RED : COL_ORANGE);
            fb_rect(g->ult_projs[i].x + 1, g->ult_projs[i].y + 3, 2, 2, COL_YELLOW);
        }
    }

    /* 12. Partikel Luar Angkasa Jatuh */
    for (i = 0; i < MAX_PARTICLES; i++) {
        if (!g->particles[i].active) continue;
        fb_rect(g->particles[i].x, g->particles[i].y, 2, 2, g->particles[i].col);
    }

    /* 13. Pesawat Pemain + Api Pendorong */
    if (g->ult_timer > 0 || (g->invuln_timer & 4) == 0) {
        uint8_t ship_col = (g->ult_timer > 0) ? ((fc & 2) ? COL_YELLOW : COL_ORANGE) :
                           (g->double_shot_timer > 0) ? COL_CYAN :
                           (g->ship_model == 3) ? COL_YELLOW :
                           SHIP_COLORS[g->ship_color_idx];
        fb_sprite(g->px, g->py, SPR_SHIPS[g->ship_model], 8, 6, ship_col);

        if (g->ult_timer > 0) {
            fb_rect(g->px + 2, g->py + 6, 4, 3, (fc & 2) ? COL_ORANGE : COL_YELLOW);
            fb_rect(g->px + 3, g->py + 6, 2, 2, COL_WHITE);
        } else {
            fb_rect(g->px + 3, g->py + 6, 2, (fc & 4) ? 2 : 1,
                    (fc & 4) ? COL_ORANGE : COL_RED);
        }
    }

    if (g->hud_dirty) {
        draw_hud(g);
        g->hud_dirty = 0;
    }
}

/* =========================================================================
 * FUNGSI UTAMA (60 FPS LOOP)
 * ========================================================================= */
int main(void) {
    hal_init();
    game_init(&g_game);

    for (;;) {
        wait_vsync();
        game_input(&g_game);
        game_update(&g_game);
        game_draw(&g_game);
    }
    return 0;
}