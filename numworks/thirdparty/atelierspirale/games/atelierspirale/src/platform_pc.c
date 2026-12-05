/* Headless PC simulator. Runs the real game loop with simulated time, driven
 * by a script file, and saves chosen frames as PPM screenshots.
 * Usage: sim script.txt [outdir]
 *
 * Script commands (one per line, '#' comments):
 *   hold KEY...      keys held from now on (LEFT RIGHT UP DOWN OK EXE BACK HOME
 *                    SHIFT ALPHA VAR ERASE TOOL 0-9, or NONE)
 *   tap KEY...       press for one frame then release for one frame
 *   run N            run N frames (1/30 s each)
 *   shot NAME        save outdir/NAME.ppm
 *   level N          start level N directly (0-based), already playing
 *   status           print game state (debug_status in game.c)
 *   monkey N SEED    N frames of random input
 *   play_random N SEED  the same, stopped at game over (HIGHSCORES.md)
 *   expect_quit      fail unless the app has quit
 *   anything else    passed to debug_command() in game.c (game-specific cheats/checks)
 * The script fails (exit 1) on an unknown command or a failed check. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "game.h"
#include "platform.h"

static uint16_t fb[SCREEN_W * SCREEN_H];
static uint32_t sim_ms, cur_keys;
static const char *outdir = ".";
static bool quit;
static uint32_t monkey_rng = 1;
static uint32_t monkey_next(void) {
  monkey_rng ^= monkey_rng << 13;
  monkey_rng ^= monkey_rng >> 17;
  monkey_rng ^= monkey_rng << 5;
  return monkey_rng;
}

void platform_init(void) {}
void platform_begin(void) {}
int platform_end(void) { return 0; }
uint32_t platform_millis(void) { return sim_ms; }
uint32_t platform_seed(void) { return 12345; } /* deterministic runs */
uint32_t platform_keys(void) { return cur_keys; }
void platform_frame_begin(void) {}
void platform_strip(int y, int h, const uint16_t *px) {
  ASSERT(y >= 0 && y + h <= SCREEN_H);
  memcpy(fb + y * SCREEN_W, px, (size_t)h * SCREEN_W * 2);
}
void platform_frame_end(void) {}

/* Files live in memory, so a `reload` in a script acts like a restart. The lite build has no storage at all. */
#ifdef SAVE_LITE
bool platform_file_save(const char *name, const void *data, uint32_t len) { (void)name, (void)data, (void)len; return false; }
bool platform_file_load(const char *name, void *data, uint32_t len) { (void)name, (void)data, (void)len; return false; }
void platform_pc_corrupt(const char *name) { (void)name; }
#else
#define STORE_FILES 4
#define STORE_BYTES 16384 /* the input log is about 12 KB */
static struct { bool used; char name[32]; uint32_t len; uint8_t data[STORE_BYTES]; } store[STORE_FILES];

static int store_find(const char *name, bool create) {
  for (int i = 0; i < STORE_FILES; i++)
    if (store[i].used && !strcmp(store[i].name, name)) return i;
  if (!create) return -1;
  for (int i = 0; i < STORE_FILES; i++) {
    if (store[i].used) continue;
    store[i].used = true;
    strncpy(store[i].name, name, sizeof store[i].name - 1);
    store[i].name[sizeof store[i].name - 1] = 0;
    return i;
  }
  return -1;
}

bool platform_file_save(const char *name, const void *data, uint32_t len) {
  if (len > STORE_BYTES) return false;
  int i = store_find(name, true);
  if (i < 0) return false;
  memcpy(store[i].data, data, len);
  store[i].len = len;
  return true;
}

bool platform_file_load(const char *name, void *data, uint32_t len) {
  int i = store_find(name, false);
  if (i < 0 || store[i].len != len) return false;
  memcpy(data, store[i].data, len);
  return true;
}

void platform_pc_corrupt(const char *name) {
  int i = store_find(name, false);
  if (i >= 0 && store[i].len) store[i].data[store[i].len / 2] ^= 0x5A;
}
#endif

static void shot(const char *name) {
  char path[512];
  snprintf(path, sizeof path, "%s/%s.ppm", outdir, name);
  FILE *f = fopen(path, "wb");
  if (!f) { perror(path); exit(1); }
  fprintf(f, "P6 %d %d 255\n", SCREEN_W, SCREEN_H);
  for (int i = 0; i < SCREEN_W * SCREEN_H; i++) {
    uint16_t c = fb[i];
    unsigned char rgb[3] = {(unsigned char)((c >> 11) << 3), (unsigned char)(((c >> 5) & 63) << 2),
                            (unsigned char)((c & 31) << 3)};
    fwrite(rgb, 1, 3, f);
  }
  fclose(f);
}

static uint32_t key_bit(const char *k) {
  static const struct { const char *n; uint32_t b; } t[] = {
    {"LEFT", K_LEFT}, {"RIGHT", K_RIGHT}, {"UP", K_UP}, {"DOWN", K_DOWN}, {"OK", K_OK}, {"EXE", K_EXE},
    {"BACK", K_BACK}, {"HOME", K_HOME}, {"SHIFT", K_SHIFT}, {"ALPHA", K_ALPHA}, {"VAR", K_VAR},
    {"ERASE", K_ERASE}, {"TOOL", K_TOOL}, {"NONE", 0}};
  for (unsigned i = 0; i < sizeof t / sizeof t[0]; i++)
    if (!strcmp(k, t[i].n)) return t[i].b;
  if (k[0] >= '0' && k[0] <= '9' && !k[1]) return K_DIGIT(k[0] - '0');
  fprintf(stderr, "unknown key %s\n", k);
  exit(1);
}

static bool frame(void) {
  if (quit) return false;
  sim_ms += 33;
  if (!loop_step()) quit = true;
  return !quit;
}

static const char *next_tok(void) { return strtok(0, " \t\r\n"); }
static int next_int(void) {
  const char *t = next_tok();
  if (!t) { fprintf(stderr, "missing number\n"); exit(1); }
  return atoi(t);
}

int main(int argc, char **argv) {
  if (argc < 2) {
    fprintf(stderr, "usage: %s script.txt [outdir]\n", argv[0]);
    return 2;
  }
  if (argc > 2) outdir = argv[2];
  FILE *f = fopen(argv[1], "r");
  if (!f) { perror(argv[1]); return 1; }
  memset(g_ram, 0, sizeof *g_ram);
  platform_init();
  g_rng = platform_seed();
  app_init();
  char line[256];
  while (fgets(line, sizeof line, f)) {
    char *tok = strtok(line, " \t\r\n");
    if (!tok || tok[0] == '#') continue;
    if (!strcmp(tok, "hold") || !strcmp(tok, "tap")) {
      bool tap = tok[0] == 't';
      uint32_t k = 0;
      const char *a;
      while ((a = next_tok())) k |= key_bit(a);
      cur_keys = k;
      if (tap) { frame(); cur_keys = 0; frame(); }
    } else if (!strcmp(tok, "run")) {
      int n = next_int();
      for (int i = 0; i < n && frame(); i++) {
      }
    } else if (!strcmp(tok, "shot")) {
      shot(next_tok());
    } else if (!strcmp(tok, "level")) {
      debug_start_level(next_int());
      frame();
    } else if (!strcmp(tok, "status")) {
      debug_status();
    } else if (!strcmp(tok, "expect_quit")) {
      if (!quit) { printf("expected the app to have quit\n"); return 1; }
    } else if (!strcmp(tok, "monkey") || !strcmp(tok, "play_random")) {
      /* play_random stops as soon as the game is over (a run that can be logged and replayed) */
      bool to_end = tok[0] == 'p';
      int n = next_int();
      monkey_rng = (uint32_t)next_int() * 2654435761u | 1u; /* its own numbers: the game's rng must not see them */
      /* gameplay keys only: never HOME (would quit) nor BACK (pause -> quit to title) */
      static const uint32_t pool[] = {K_UP, K_DOWN, K_LEFT, K_RIGHT, K_UP | K_LEFT, K_DOWN | K_RIGHT,
                                      K_OK, K_OK, K_EXE, K_ERASE, K_DIGIT(1), K_DIGIT(5), 0};
      for (int i = 0; i < n; i++) {
        if (i % 7 == 0) cur_keys = pool[monkey_next() % (sizeof pool / sizeof pool[0])];
        if (!frame()) break;
        if (to_end && debug_run_over()) break;
      }
      cur_keys = 0;
      debug_status();
    } else if (!debug_command(tok, next_tok())) {
      fprintf(stderr, "unknown command %s\n", tok);
      return 1;
    }
  }
  fclose(f);
  return 0;
}
