/* Ecran de chargement commun aux jeux de error-404 :
 * logo, nom du jeu en gros pixels, une astuce au hasard, barre de chargement
 * et une signature ("by ERROR-404"). OK / EXE passe directement au jeu.
 *
 *   sp_splash("CLAWD CATCH", "by ERROR-404", fond, couleur, tips, ntips, dessine_logo);
 */
#ifndef SPLASH_H
#define SPLASH_H

#include <eadk.h>

#define SP_W 320
#define SP_H 240
#define SP_MS 1800 /* duree du chargement */

static const char SP_FC[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789!?-'";
static const char *const SP_FG[] = {
  ".#.#.#####.##.#", "##.#.###.#.###.", ".###..#..#...##", "##.#.##.##.###.",
  "####..##.#..###", "####..##.#..#..", ".###..#.##.#.##", "#.##.#####.##.#",
  "###.#..#..#.###", "..#..#..##.#.#.", "#.##.###.#.##.#", "#..#..#..#..###",
  "#.########.##.#", "##.#.##.##.##.#", ".#.#.##.##.#.#.", "##.#.###.#..#..",
  ".#.#.##.###..##", "##.#.###.#.##.#", ".###...#...###.", "###.#..#..#..#.",
  "#.##.##.##.####", "#.##.##.##.#.#.", "#.##.########.#", "#.##.#.#.#.##.#",
  "#.##.#.#..#..#.", "###..#.#.#..###", "####.##.##.####", ".#.##..#..#.###",
  "##...#.#.#..###", "##...#.#...###.", "#.##.####..#..#", "####..##...###.",
  ".###..####.####", "###..#.#..#..#.", "####.#####.####", "####.####..###.",
  ".#..#..#.....#.", "##...#.#.....#.", "......###......", ".#..#..........",
};

static void sp_fill(int x, int y, int w, int h, eadk_color_t c) {
  if (w > 0 && h > 0) eadk_display_push_rect_uniform((eadk_rect_t){x, y, w, h}, c);
}

static int sp_len(const char *s) {
  int n = 0;
  while (s[n]) n++;
  return n;
}

/* texte en gros pixels (3 x 5 par lettre, s pixels par case), centre */
static void sp_big(const char *t, int y, int s, eadk_color_t c) {
  int x = (SP_W - (4 * sp_len(t) - 1) * s) / 2;
  for (; *t; t++, x += 4 * s) {
    for (int i = 0; SP_FC[i]; i++) {
      if (SP_FC[i] != *t) continue;
      const char *g = SP_FG[i];
      for (int k = 0; k < 15; k++) {
        if (g[k] == '#') sp_fill(x + (k % 3) * s, y + (k / 3) * s, s, s, c);
      }
    }
  }
}

static void sp_text(const char *t, int y, bool large, eadk_color_t fg, eadk_color_t bg) {
  int cw = large ? 10 : 7;
  eadk_display_draw_string(t, (eadk_point_t){(SP_W - cw * sp_len(t)) / 2, y}, large, fg, bg);
}

/* l'astuce, coupee en lignes de 30 caracteres au plus (2 lignes) */
static void sp_tip(const char *t, int y, eadk_color_t fg, eadk_color_t bg) {
  char line[31];
  for (int l = 0; l < 2 && *t; l++) {
    int n = sp_len(t), cut = n;
    if (n > 30) {
      cut = 30;
      while (cut > 0 && t[cut] != ' ') cut--;
      if (cut == 0) cut = 30;
    }
    for (int i = 0; i < cut; i++) line[i] = t[i];
    line[cut] = 0;
    sp_text(line, y + 20 * l, true, fg, bg);
    t += cut;
    while (*t == ' ') t++;
  }
}

static bool sp_ok(void) {
  eadk_keyboard_state_t s = eadk_keyboard_scan();
  return eadk_keyboard_key_down(s, eadk_key_ok) || eadk_keyboard_key_down(s, eadk_key_exe);
}

static void sp_splash(const char *name, const char *sig, eadk_color_t bg, eadk_color_t accent,
                      const char *const *tips, int ntips, void (*logo)(void)) {
  const eadk_color_t gray = 0x9CF3, white = 0xF79E, shade = 0x2945;
  sp_fill(0, 0, SP_W, SP_H, bg);
  if (logo) logo();
  int s = sp_len(name) <= 11 ? 5 : 4;
  sp_big(name, 98 + 1 + s / 2, s, shade);
  sp_big(name, 98, s, accent);
  sp_text("ASTUCE", 134, false, accent, bg);
  sp_tip(tips[eadk_random() % (uint32_t)ntips], 150, white, bg);
  sp_text(sig, 222, false, gray, bg);
  /* la touche qui a lance le jeu est peut-etre encore enfoncee */
  bool held = sp_ok();
  const int bx = 60, by = 200, bw = 200, bh = 8;
  sp_fill(bx - 2, by - 2, bw + 4, bh + 4, gray);
  sp_fill(bx, by, bw, bh, bg);
  uint64_t t0 = eadk_timing_millis();
  while (true) {
    int el = (int)(eadk_timing_millis() - t0);
    if (el > SP_MS) el = SP_MS;
    sp_fill(bx, by, bw * el / SP_MS, bh, accent);
    if (el >= SP_MS) break;
    bool ok = sp_ok();
    if (ok && !held) break;
    if (!ok) held = false;
    eadk_timing_msleep(20);
  }
  while (sp_ok()) eadk_timing_msleep(20);
}

#endif
