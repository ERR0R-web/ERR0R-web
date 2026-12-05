/* Clawd Catch - application NumWorks (.nwa)
 * Fleches gauche/droite : bouger
 * Attrape les {} (+1) et les etoiles (+5), evite les bugs (3 vies)
 * Bonus : bouclier (8 s), ralenti (6 s), AK-47 tir auto (8 s)
 * OK / EXE : jouer, puis pause en jeu. Retour : quitter
 */
#include <eadk.h>
#include <stdio.h>

const char eadk_app_name[] __attribute__((section(".rodata.eadk_app_name"))) = "Clawd Catch";
const uint32_t eadk_api_level __attribute__((section(".rodata.eadk_api_level"))) = 0;

#define RGB(r, g, b) ((eadk_color_t)((((r) >> 3) << 11) | (((g) >> 2) << 5) | ((b) >> 3)))

#define W 320
#define H 240
#define TOP 22
#define SPY (TOP + 5)
#define S 3
#define PW 33
#define PH 18
#define PY (H - PH - 2)
#define SHT 8000
#define SLT 6000
#define GNT 8000
#define MAXI 48
#define MAXS 32
#define FRAME 30

static const eadk_color_t BG = RGB(24, 24, 32);
static const eadk_color_t OR = RGB(217, 119, 87);
static const eadk_color_t RD = RGB(230, 60, 60);
static const eadk_color_t BK = RGB(20, 20, 20);
static const eadk_color_t GR = RGB(90, 220, 120);
static const eadk_color_t YL = RGB(255, 210, 60);
static const eadk_color_t WH = RGB(240, 240, 240);
static const eadk_color_t BL = RGB(70, 130, 255);
static const eadk_color_t CY = RGB(60, 220, 230);
static const eadk_color_t GY = RGB(150, 150, 160);
static const eadk_color_t BR = RGB(150, 90, 40);

/* Clawd : O = orange, K = yeux, . = fond */
static const char *BODY[5] = {
  ".OOOOOOOOO.",
  ".OKOOOOOKO.",
  "OOOOOOOOOOO",
  "OOOOOOOOOOO",
  ".OOOOOOOOO.",
};
static const char *LEGS[2] = {".O.O...O.O.", "O.O.....O.O"};

enum { T_TOKEN, T_BUG, T_STAR, T_SHIELD, T_SLOW, T_GUN };

typedef struct { int ty, x, y, fr; } item_t;
typedef struct { int x, y; } shot_t;

static eadk_keyboard_state_t kb;

static void fill(int x, int y, int w, int h, eadk_color_t c) {
  if (x < 0) { w += x; x = 0; }
  if (y < 0) { h += y; y = 0; }
  if (x + w > W) w = W - x;
  if (y + h > H) h = H - y;
  if (w <= 0 || h <= 0) return;
  eadk_display_push_rect_uniform((eadk_rect_t){x, y, w, h}, c);
}

static void text(const char *s, int x, int y, eadk_color_t fg, eadk_color_t bg) {
  eadk_display_draw_string(s, (eadk_point_t){x, y}, true, fg, bg);
}

static void scan(void) { kb = eadk_keyboard_scan(); }
static bool key(eadk_key_t k) { return eadk_keyboard_key_down(kb, k); }
static bool ok_down(void) { return key(eadk_key_ok) || key(eadk_key_exe); }
static int rnd(int a, int b) { return a + (int)(eadk_random() % (uint32_t)(b - a + 1)); }
static int32_t now(void) { return (int32_t)eadk_timing_millis(); }
static int imax(int a, int b) { return a > b ? a : b; }
static int imin(int a, int b) { return a < b ? a : b; }

static void sprite(int x, int y, int s, int leg, eadk_color_t col) {
  for (int j = 0; j < 6; j++) {
    const char *row = j < 5 ? BODY[j] : LEGS[leg];
    int i = 0;
    while (i < 11) {
      char c = row[i];
      int k = i;
      while (k < 11 && row[k] == c) k++;
      fill(x + i * s, y + j * s, (k - i) * s, s, c == 'O' ? col : (c == 'K' ? BK : BG));
      i = k;
    }
  }
}

static void draw_item(int t, int x, int y) {
  switch (t) {
    case T_TOKEN:
      text("{}", x, y, GR, BG);
      break;
    case T_BUG:
      fill(x + 4, y + 4, 12, 10, RD);
      fill(x, y + 6, 20, 2, RD);
      fill(x, y + 11, 20, 2, RD);
      fill(x + 6, y + 6, 2, 2, WH);
      fill(x + 12, y + 6, 2, 2, WH);
      break;
    case T_STAR:
      text("*", x + 5, y, YL, BG);
      break;
    case T_SHIELD:
      fill(x + 3, y + 2, 14, 9, BL);
      fill(x + 5, y + 11, 10, 3, BL);
      fill(x + 8, y + 14, 4, 2, BL);
      fill(x + 9, y + 4, 2, 8, WH);
      fill(x + 6, y + 6, 8, 2, WH);
      break;
    case T_SLOW:
      fill(x + 3, y + 1, 14, 2, CY);
      fill(x + 5, y + 3, 10, 3, CY);
      fill(x + 8, y + 6, 4, 6, CY);
      fill(x + 5, y + 12, 10, 3, CY);
      fill(x + 3, y + 15, 14, 2, CY);
      break;
    default: /* AK-47 */
      fill(x, y + 5, 5, 6, BR);
      fill(x + 4, y + 5, 10, 4, GY);
      fill(x + 13, y + 6, 7, 2, GY);
      fill(x + 13, y + 8, 4, 2, BR);
      fill(x + 8, y + 9, 3, 3, GY);
      fill(x + 10, y + 11, 3, 3, GY);
      break;
  }
}

static void bar(int x, int32_t left, int32_t total, eadk_color_t col) {
  int n = left > 0 ? (int)(100 * left / total) : 0;
  if (n > 100) n = 100;
  fill(x, TOP + 1, n, 3, col);
  fill(x + n, TOP + 1, 100 - n, 3, BG);
}

static void hud(int sc, int lv, int best) {
  char buf[24];
  fill(0, 0, W, TOP - 1, BG);
  snprintf(buf, sizeof(buf), "Score %d", sc);
  text(buf, 4, 1, WH, BG);
  snprintf(buf, sizeof(buf), "Best %d", best);
  text(buf, 130, 1, OR, BG);
  buf[0] = 0;
  for (int i = 0; i < lv && i < 5; i++) {
    buf[2 * i] = '<';
    buf[2 * i + 1] = '3';
    buf[2 * i + 2] = 0;
  }
  text(buf, 316 - 20 * lv, 1, RD, BG);
  fill(0, TOP - 1, W, 1, OR);
}

/* Attend OK/EXE (true) ou Retour (false) */
static bool wait_start(void) {
  do { scan(); eadk_timing_msleep(20); } while (ok_down());
  while (true) {
    scan();
    if (ok_down()) return true;
    if (key(eadk_key_back)) return false;
    eadk_timing_msleep(20);
  }
}

static void wait_release(void) {
  do { scan(); eadk_timing_msleep(20); } while (ok_down());
}

/* Renvoie la duree de la pause en ms, ou -1 pour quitter */
static int32_t pause_menu(void) {
  int32_t t0 = now();
  fill(90, 95, 140, 50, BK);
  fill(90, 95, 140, 2, OR);
  fill(90, 143, 140, 2, OR);
  text("PAUSE", 135, 102, OR, BK);
  text("OK : reprendre", 90, 120, WH, BK);
  bool ok = wait_start();
  fill(90, 95, 140, 50, BG);
  wait_release();
  return ok ? now() - t0 : -1;
}

static void title(void) {
  fill(0, 0, W, H, BG);
  text("CLAWD CATCH", 105, 18, OR, BG);
  sprite(127, 60, 6, 0, OR);
  text("Attrape les {} et les *", 45, 112, GR, BG);
  text("Evite les bugs !", 80, 132, RD, BG);
  draw_item(T_SHIELD, 40, 156);
  text("bouclier", 65, 156, BL, BG);
  draw_item(T_SLOW, 170, 156);
  text("ralenti", 195, 156, CY, BG);
  draw_item(T_GUN, 40, 180);
  text("AK-47 : tir auto", 65, 180, GY, BG);
  text("OK pour jouer", 95, 212, WH, BG);
}

static int game(int best) {
  static item_t items[MAXI];
  static shot_t shots[MAXS];
  int ni = 0, ns = 0;
  int px = (W - PW) / 2;
  int sc = 0, lv = 3, t = 0, leg = 0, hurt = 0;
  int32_t shield = 0, slow = 0, gun = 0;
  int nxt = 20;

  fill(0, 0, W, H, BG);
  hud(sc, lv, best);
  wait_release();

  while (lv > 0) {
    int32_t t0 = now();
    scan();
    t++;
    /* difficulte progressive et plafonnee (vitesse en 1/16 de pixel) */
    int sp16 = 32 + 80 * sc / (sc + 150);
    if (slow > t0) sp16 /= 2;
    int ps = 6 + imin(2, sc / 120);

    /* deplacement */
    int nx = px;
    if (key(eadk_key_left)) nx = imax(0, px - ps);
    if (key(eadk_key_right)) nx = imin(W - PW, px + ps);
    if (nx != px) {
      fill(px, PY - 8, PW, 6, BG);
      if (nx > px) fill(px, PY - 8, nx - px, PH + 8, BG);
      else fill(nx + PW, PY - 8, px - nx, PH + 8, BG);
      px = nx;
      if (t % 3 == 0) leg ^= 1;
    }

    /* apparition */
    if (t >= nxt && ni < MAXI) {
      nxt = t + 10 + 1080 / (sc + 60);
      int r = rnd(0, 39), ty;
      if (r < 2) ty = T_STAR;
      else if (r == 2) ty = T_SHIELD;
      else if (r == 3) ty = T_SLOW;
      else if (r == 4) ty = T_GUN;
      else if (r < 17 + imin(6, sc / 40)) ty = T_BUG;
      else ty = T_TOKEN;
      items[ni++] = (item_t){ty, rnd(0, W - 20), SPY, 0};
    }

    /* tirs : effacer, avancer, toucher les bugs */
    if (gun > t0 && t % 4 == 0 && ns < MAXS) {
      shots[ns++] = (shot_t){px + PW / 2 - 1, PY - 14};
    }
    int keep = 0;
    for (int b = 0; b < ns; b++) {
      shot_t s = shots[b];
      fill(s.x, s.y, 2, 6, BG);
      s.y -= 8;
      int hit = -1;
      for (int i = 0; i < ni; i++) {
        item_t *it = &items[i];
        if (it->ty == T_BUG && it->x <= s.x + 2 && s.x < it->x + 20 &&
            it->y <= s.y + 6 && s.y < it->y + 18) {
          hit = i;
          break;
        }
      }
      if (hit >= 0) {
        fill(items[hit].x, items[hit].y, 20, 18, BG);
        items[hit] = items[--ni];
        sc += 2;
        hud(sc, lv, imax(sc, best));
      } else if (s.y > SPY) {
        shots[keep++] = s;
      }
    }
    ns = keep;

    /* chute */
    keep = 0;
    for (int i = 0; i < ni; i++) {
      item_t it = items[i];
      fill(it.x, it.y, 20, 18, BG);
      it.fr += sp16;
      it.y += it.fr >> 4;
      it.fr &= 15;
      if (it.y + 16 > PY && it.y < PY + PH && it.x + 18 > px && it.x + 2 < px + PW) {
        switch (it.ty) {
          case T_BUG:
            if (shield > t0) sc += 1;
            else { lv--; hurt = 10; }
            break;
          case T_SHIELD: shield = t0 + SHT; break;
          case T_SLOW: slow = t0 + SLT; break;
          case T_GUN: gun = t0 + GNT; break;
          case T_STAR: sc += 5; break;
          default: sc += 1; break;
        }
        hud(sc, lv, imax(sc, best));
      } else if (it.y + 18 <= H) {
        draw_item(it.ty, it.x, it.y);
        items[keep++] = it;
      }
    }
    ni = keep;

    for (int b = 0; b < ns; b++) fill(shots[b].x, shots[b].y, 2, 6, YL);
    if (hurt) hurt--;
    sprite(px, PY, S, leg, (hurt && t % 2) ? RD : OR);
    bool on = shield > t0 && (shield - t0 > 2000 || t % 4 < 2);
    fill(px + 2, PY - 4, PW - 4, 2, on ? BL : BG);
    fill(px + 15, PY - 8, 3, 4, gun > t0 ? GY : BG);
    bar(4, shield - t0, SHT, BL);
    bar(110, slow - t0, SLT, CY);
    bar(216, gun - t0, GNT, GY);

    if (key(eadk_key_back)) break;
    if (ok_down()) {
      int32_t pd = pause_menu();
      if (pd < 0) break;
      shield += pd;
      slow += pd;
      gun += pd;
      continue;
    }
    int32_t dt = FRAME - (now() - t0);
    if (dt > 0) eadk_timing_msleep(dt);
  }
  return sc;
}

int main(int argc, char *argv[]) {
  int best = 0;
  char buf[24];
  title();
  if (!wait_start()) return 0;
  while (true) {
    int sc = game(best);
    best = imax(best, sc);
    fill(60, 80, 200, 90, BK);
    fill(60, 80, 200, 2, OR);
    fill(60, 168, 200, 2, OR);
    text("GAME OVER", 115, 90, RD, BK);
    snprintf(buf, sizeof(buf), "Score : %d", sc);
    text(buf, 100, 115, WH, BK);
    text("OK : rejouer", 100, 140, OR, BK);
    eadk_timing_msleep(500);
    if (!wait_start()) return 0;
  }
}
