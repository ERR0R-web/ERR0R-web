/* Main loop: fixed TICK_HZ game logic, one frame rendered per iteration in
 * horizontal strips sent straight to the LCD (no full framebuffer).
 * Nothing in here is game-specific. */
#include "game.h"
#include "platform.h"

int g_sy;
int g_fps;
int g_prof_prepare, g_prof_draw, g_prof_push;
uint32_t g_rng = 0x9E3779B9u;

static GameRam ram;
GameRam *g_ram = &ram;

static bool started;

bool loop_step(void) {
  static uint32_t prev, acc, pending, fps_start, frames, t_prep, t_draw, t_push;
  uint32_t now = platform_millis();
  if (!started) {
    started = true;
    prev = fps_start = now;
    acc = pending = frames = t_prep = t_draw = t_push = 0;
  }
  uint32_t elapsed = now - prev;
  prev = now;
  if (elapsed > 100) elapsed = 100; /* never jump further than the player could see */
  acc += elapsed * TICK_HZ;
  uint32_t keys = platform_keys();
  if (acc < 1000) {
    pending |= keys; /* no tick owed yet: keep taps for the next one */
  } else {
    keys |= pending;
    pending = 0;
    int n = 0;
    while (acc >= 1000) {
      if (!app_tick(keys)) return false;
      acc -= 1000;
      if (++n >= 6) { acc = 0; break; } /* slow frame: drop time rather than spiral */
    }
  }
  uint32_t t0 = platform_millis();
  app_prepare();
  t_prep += platform_millis() - t0;
  platform_frame_begin();
  for (int s = 0; s < STRIPS; s++) {
    g_sy = s * STRIP_H;
    uint32_t a = platform_millis();
    app_draw_strip();
    uint32_t b = platform_millis();
    platform_strip(g_sy, STRIP_H, g_strip);
    t_draw += b - a;
    t_push += platform_millis() - b;
  }
  platform_frame_end();
  frames++;
  if (now - fps_start >= 1000) {
    g_fps = (int)(frames * 1000 / (now - fps_start));
    g_prof_prepare = (int)((t_prep + frames / 2) / frames);
    g_prof_draw = (int)((t_draw + frames / 2) / frames);
    g_prof_push = (int)((t_push + frames / 2) / frames);
    t_prep = t_draw = t_push = 0;
    frames = 0;
    fps_start = now;
  }
  return true;
}

/* Runs the game until it quits (Home). */
int game_run(void) {
  memset(g_ram, 0, sizeof *g_ram);
  started = false;
  platform_init();
  g_rng = platform_seed();
  app_init();
  while (loop_step()) {
  }
  return 0;
}

#if PLATFORM_DEVICE
#include <eadk.h>
#include "../../common/numgames_brand.h"
/* Modifie par ERROR-404 (decembre 2026) : ecran de chargement ajoute ci-dessous,
 * voir MODIFICATIONS.txt a la racine de ces sources. */
#include "../../../../../common/splash.h"

static const char *const SP_TIPS[] = {
  "Pose l'anneau sur une vis vide ou de la meme couleur.",
  "But : chaque vis pleine d'une seule couleur, ou vide.",
  "Les numeros graves aident a reconnaitre les couleurs.",
  "EXE pendant un niveau : annuler un coup.",
  "Boite a outils : affiche le prochain coup.",
  "Chaque niveau a une cible de coups a battre.",
  "Tes niveaux et tes records sont sauvegardes.",
};

static void sp_logo(void) {
  static const uint16_t cols[] = {0xF8A6, 0xFE60, 0x2E6C, 0x3B3F};
  for (int v = 0; v < 3; v++) {
    int x = 112 + 40 * v;
    sp_fill(x + 7, 22, 4, 66, 0x9CF3);
    for (int r = 0; r < 3 - (v == 1); r++) sp_fill(x, 76 - 14 * r, 18, 11, cols[(v + r * 3) % 4]);
  }
  sp_fill(100, 88, 120, 5, 0x6B4D);
}
const char eadk_app_name[] __attribute__((section(".rodata.eadk_app_name"))) = GAME_TITLE;
const uint32_t eadk_api_level __attribute__((section(".rodata.eadk_api_level"))) = 0;

int main(int argc, char **argv) {
  (void)argc;
  (void)argv;
  platform_begin(); /* Home guard and RAM clean-up at the end: games/common/epsilon_app.h */
  numgames_intro(); /* Num Games intro card, brand/BRAND.md */
  sp_splash("ATELIER SPIRALE", "version ERROR-404", 0x0904, 0xFE60, SP_TIPS,
            (int)(sizeof(SP_TIPS) / sizeof(SP_TIPS[0])), sp_logo);
  game_run();
  return platform_end();
}
#endif
