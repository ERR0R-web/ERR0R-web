/* Clawd Catch - application NumWorks (.nwa)
 * Fleches gauche/droite : bouger
 * Attrape les {} (+1) et les etoiles (+5), evite les bugs (3 vies)
 * Bonus : bouclier (8 s), ralenti (6 s), AK-47 tir auto (8 s)
 * Combo : chaque {} ou * attrape d'affilee augmente le multiplicateur
 *   (x2 tous les 5, jusqu'a x5). Rater ou se faire toucher le remet a zero
 * Boss : un gros bug arrive a 50 points, puis de plus en plus espaces.
 *   Clawd tire tout seul. Victoire = +25 points et +1 vie (5 max)
 * OK / EXE : jouer, puis pause en jeu. Retour : menu, puis quitter
 * Record : garde tant que l'application reste ouverte
 */
#include <eadk.h>
#include <stdio.h>
#include "../../common/splash.h"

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
#define MAXB 16
#define BW 48
#define BH 28
#define BY (TOP + 10)
#define MSGY 110
#define MAXP 40
#define FRAME 20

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

/* Le boss : R = corps, W = yeux */
static const char *BOSS[7] = {
  "..R......R..",
  "...R....R...",
  "..RRRRRRRR..",
  ".RRWRRRRWRR.",
  "RRRRRRRRRRRR",
  ".RRRRRRRRRR.",
  "R.R.R..R.R.R",
};

enum { T_TOKEN, T_BUG, T_STAR, T_SHIELD, T_SLOW, T_GUN };

/* yq : position verticale en 1/256 de pixel */
typedef struct { int ty, x, y, yq; } item_t;
typedef struct { int x, y, yq; } shot_t;
typedef struct { int x, y, yq; } ball_t;
/* eclat d'explosion : position et vitesse en 1/256 de pixel */
typedef struct { int xq, yq, vx, vy, x, y; int32_t end; eadk_color_t col; } part_t;

static part_t parts[MAXP];
static int np = 0;

static eadk_keyboard_state_t kb;

/* fill0/text0 : dessin direct. fill/text : dessin du terrain, decale
 * de (ox, oy) pendant un tremblement d'ecran */
static int ox = 0, oy = 0;

static void fill0(int x, int y, int w, int h, eadk_color_t c) {
  if (x < 0) { w += x; x = 0; }
  if (y < 0) { h += y; y = 0; }
  if (x + w > W) w = W - x;
  if (y + h > H) h = H - y;
  if (w <= 0 || h <= 0) return;
  eadk_display_push_rect_uniform((eadk_rect_t){x, y, w, h}, c);
}

static void text0(const char *s, int x, int y, eadk_color_t fg, eadk_color_t bg) {
  if (x < 0 || y < 0 || x > W - 10 || y > H - 18) return;
  eadk_display_draw_string(s, (eadk_point_t){x, y}, true, fg, bg);
}

static void fill(int x, int y, int w, int h, eadk_color_t c) { fill0(x + ox, y + oy, w, h, c); }
static void text(const char *s, int x, int y, eadk_color_t fg, eadk_color_t bg) {
  text0(s, x + ox, y + oy, fg, bg);
}

static void scan(void) { kb = eadk_keyboard_scan(); }
static bool key(eadk_key_t k) { return eadk_keyboard_key_down(kb, k); }
static bool ok_down(void) { return key(eadk_key_ok) || key(eadk_key_exe); }
static int rnd(int a, int b) { return a + (int)(eadk_random() % (uint32_t)(b - a + 1)); }
static int32_t now(void) { return (int32_t)eadk_timing_millis(); }
static int imax(int a, int b) { return a > b ? a : b; }
static int imin(int a, int b) { return a < b ? a : b; }

/* Dessine une image en pixels : chaque lettre de rows a la couleur cols[lettre] */
static void pix(const char *const *rows, int nrows, int x, int y, int s,
                const char *keys, const eadk_color_t *cols) {
  for (int j = 0; j < nrows; j++) {
    const char *row = rows[j];
    int i = 0;
    while (row[i]) {
      char c = row[i];
      int k = i;
      while (row[k] == c) k++;
      int ci = 0;
      while (keys[ci] && keys[ci] != c) ci++;
      fill(x + i * s, y + j * s, (k - i) * s, s, cols[ci]);
      i = k;
    }
  }
}

static void sprite(int x, int y, int s, int leg, eadk_color_t col) {
  const char *rows[6] = {BODY[0], BODY[1], BODY[2], BODY[3], BODY[4], LEGS[leg]};
  const eadk_color_t cols[3] = {col, BK, BG};
  pix(rows, 6, x, y, s, "OK.", cols);
}

static void boss_draw(int x, bool flash) {
  const eadk_color_t normal[3] = {RD, YL, BG};
  const eadk_color_t white[3] = {WH, RD, BG};
  pix(BOSS, 7, x, BY, 4, "RW.", flash ? white : normal);
}

/* explosion : n eclats qui partent en gerbe et retombent (sp en dixiemes) */
static void boom(int x, int y, int n, const eadk_color_t *cols, int nc, int32_t t0, int sp) {
  for (int i = 0; i < n && np < MAXP; i++) {
    part_t *q = &parts[np++];
    q->xq = x * 256;
    q->yq = y * 256;
    q->vx = rnd(-120, 120) * sp / 10;
    q->vy = rnd(-200, 40) * sp / 10;
    q->x = x;
    q->y = y;
    q->end = t0 + 300 + 15 * sp + rnd(0, 250);
    q->col = cols[i % nc];
  }
}

static int mul(int combo) { return 1 + imin(4, combo / 5); }

static void msg(const char *t) {
  int n = 0;
  while (t[n]) n++;
  text0(t, (W - 10 * n) / 2, MSGY, YL, BG);
}

static void hpbar(int hp, int mx) {
  int n = 312 * hp / mx;
  fill0(4, TOP + 5, n, 3, RD);
  fill0(4 + n, TOP + 5, 312 - n, 3, BG);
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
  fill0(x, TOP + 1, n, 3, col);
  fill0(x + n, TOP + 1, 100 - n, 3, BG);
}

static void hud(int sc, int lv, int best, int m) {
  char buf[24];
  fill0(0, 0, W, TOP - 1, BG);
  snprintf(buf, sizeof(buf), "Score %d", sc);
  text0(buf, 4, 1, WH, BG);
  if (m > 1) {
    snprintf(buf, sizeof(buf), "x%d", m);
    text0(buf, 108, 1, YL, BG);
  }
  snprintf(buf, sizeof(buf), "Best %d", best);
  text0(buf, 140, 1, OR, BG);
  buf[0] = 0;
  for (int i = 0; i < lv && i < 5; i++) {
    buf[2 * i] = '<';
    buf[2 * i + 1] = '3';
    buf[2 * i + 2] = 0;
  }
  text0(buf, 316 - 20 * lv, 1, RD, BG);
  fill0(0, TOP - 1, W, 1, OR);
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
  fill0(90, 95, 140, 50, BK);
  fill0(90, 95, 140, 2, OR);
  fill0(90, 143, 140, 2, OR);
  text0("PAUSE", 135, 102, OR, BK);
  text0("OK : reprendre", 90, 120, WH, BK);
  bool ok = wait_start();
  fill0(90, 95, 140, 50, BG);
  wait_release();
  return ok ? now() - t0 : -1;
}

static void ctext(const char *t, int y, eadk_color_t fg, eadk_color_t bg) {
  int n = 0;
  while (t[n]) n++;
  text0(t, (W - 10 * n) / 2, y, fg, bg);
}

static void title(int best) {
  char buf[24];
  fill0(0, 0, W, H, BG);
  text0("CLAWD CATCH", 105, 18, OR, BG);
  if (best) {
    snprintf(buf, sizeof(buf), "Record : %d", best);
    ctext(buf, 38, YL, BG);
  }
  sprite(127, 60, 6, 0, OR);
  text0("Attrape les {} et les *", 45, 112, GR, BG);
  text0("Evite les bugs et les boss", 30, 132, RD, BG);
  draw_item(T_SHIELD, 40, 156);
  text0("bouclier", 65, 156, BL, BG);
  draw_item(T_SLOW, 170, 156);
  text0("ralenti", 195, 156, CY, BG);
  draw_item(T_GUN, 40, 180);
  text0("AK-47 : tir auto", 65, 180, GY, BG);
  text0("OK pour jouer", 95, 212, WH, BG);
}

static int game(int best) {
  static item_t items[MAXI];
  static shot_t shots[MAXS];
  static ball_t balls[MAXB];
  int ni = 0, ns = 0, nballs = 0;
  int fxq = (W - PW) / 2 * 256;
  int px = fxq >> 8;
  int sc = 0, lv = 3, leg = 0, combo = 0;
  int32_t shield = 0, slow = 0, gun = 0, hurt = 0;
  /* boss */
  bool boss = false;
  int nb = 50, bk = 0, bxq = 0, bix = 0, bhp = 0, bmax = 1, bdir = 1;
  int32_t bflash = 0, bdrop = 0, mtxt = 0, shk = 0;
  const char *mstr = "";
  static const eadk_color_t C_BOSS[4] = {RD, YL, OR, WH};
  static const eadk_color_t C_BUG[3] = {RD, YL, WH};
  static const eadk_color_t C_HURT[3] = {RD, OR, YL};
  static const eadk_color_t C_SHIELD[2] = {BL, WH};
  static const eadk_color_t C_STAR[2] = {YL, WH};
  static const eadk_color_t C_TOKEN[1] = {GR};
  static const eadk_color_t C_SPARK[1] = {YL};
  np = 0;

  fill(0, 0, W, H, BG);
  hud(sc, lv, best, 1);
  wait_release();
  int32_t last = now();
  int32_t nxt = last + 600, fire = 0, legt = 0;

  while (lv > 0) {
    int32_t t0 = now();
    int32_t dt = t0 - last;
    if (dt > 100) dt = 100;
    last = t0;
    scan();
    bool upd = false;

    /* tremblement d'ecran : decalage aleatoire, puis retour au calme */
    int nox = shk > t0 ? rnd(-3, 3) : 0, noy = shk > t0 ? rnd(-2, 2) : 0;
    if (nox != ox || noy != oy) {
      ox = nox;
      oy = noy;
      fill0(0, TOP + 8, W, H - TOP - 8, BG);
      if (mtxt) msg(mstr);
    }

    /* vitesses en pixels par seconde (temps reel) : progressives et plafonnees */
    int v = 150 + 270 * sc / (sc + 250);
    if (slow > t0) v /= 2;
    int dyq = v * dt * 256 / 1000;

    /* message temporaire */
    if (mtxt && t0 > mtxt) {
      fill0(0, MSGY, W, 18, BG);
      mtxt = 0;
    }

    /* arrivee du boss */
    if (!boss && sc >= nb && !mtxt) {
      boss = true;
      bk++;
      bhp = bmax = imin(40, 12 + 6 * bk);
      bxq = (W - BW) / 2 * 256;
      bix = bxq >> 8;
      bdir = 1;
      bdrop = t0 + 1500;
      hpbar(bhp, bmax);
      mstr = "BUG BOSS !";
      msg(mstr);
      mtxt = t0 + 1200;
    }

    /* deplacement */
    int d = 0;
    if (key(eadk_key_left)) d = -1;
    if (key(eadk_key_right)) d = 1;
    if (d) {
      fxq += d * (300 + imin(150, sc / 2)) * dt * 256 / 1000;
      fxq = imax(0, imin((W - PW) * 256, fxq));
      int nx = fxq >> 8;
      if (nx != px) {
        fill(px, PY - 8, PW, 6, BG);
        if (nx > px) fill(px, PY - 8, nx - px, PH + 8, BG);
        else fill(nx + PW, PY - 8, px - nx, PH + 8, BG);
        px = nx;
        if (t0 > legt) { leg ^= 1; legt = t0 + 100; }
      }
    }

    /* boss : deplacement et boules de feu */
    if (boss) {
      bxq += bdir * imin(200, 70 + 20 * bk) * dt * 256 / 1000;
      if (bxq < 0) { bxq = 0; bdir = 1; }
      else if (bxq > (W - BW) * 256) { bxq = (W - BW) * 256; bdir = -1; }
      int nx = bxq >> 8;
      if (nx > bix) fill(bix, BY, nx - bix, BH, BG);
      else if (nx < bix) fill(nx + BW, BY, bix - nx, BH, BG);
      bix = nx;
      if (t0 >= bdrop && nballs < MAXB) {
        bdrop = t0 + imax(500, 1300 - 100 * bk);
        balls[nballs++] = (ball_t){bix + BW / 2 - 3, BY + BH, (BY + BH) * 256};
      }
    }

    /* apparition (pas de petits bugs pendant le boss) */
    if (t0 >= nxt && ni < MAXI) {
      int gap = 220 + 30000 / (sc + 60);
      nxt = t0 + (boss ? gap * 3 / 2 : gap);
      int r = rnd(0, 39), ty, y0;
      if (boss) {
        if (r < 2) ty = T_STAR;
        else if (r == 2) ty = T_SHIELD;
        else if (r < 6) ty = T_GUN;
        else if (r == 6) ty = T_SLOW;
        else ty = T_TOKEN;
        y0 = BY + BH + 2;
      } else {
        if (r < 2) ty = T_STAR;
        else if (r == 2) ty = T_SHIELD;
        else if (r == 3) ty = T_SLOW;
        else if (r == 4) ty = T_GUN;
        else if (r < 17 + imin(6, sc / 40)) ty = T_BUG;
        else ty = T_TOKEN;
        y0 = SPY;
      }
      items[ni++] = (item_t){ty, rnd(0, W - 20), y0, y0 * 256};
    }

    /* tirs : AK-47, ou tir auto pendant le boss */
    if ((gun > t0 || boss) && t0 >= fire && ns < MAXS) {
      fire = t0 + (gun > t0 ? 120 : 350);
      shots[ns++] = (shot_t){px + PW / 2 - 1, PY - 14, (PY - 14) * 256};
    }
    int keep = 0;
    for (int b = 0; b < ns; b++) {
      shot_t s = shots[b];
      fill(s.x, s.y, 2, 6, BG);
      /* collisions sur tout le trajet depuis l'image precedente (oy -> s.y) */
      int oy = s.y;
      s.yq -= 420 * dt * 256 / 1000;
      s.y = s.yq >> 8;
      if (boss && s.y < BY + BH && oy + 6 > BY && bix <= s.x + 2 && s.x < bix + BW) {
        bhp--;
        bflash = t0 + 80;
        boom(s.x, BY + BH - 4, 2, C_SPARK, 1, t0, 10);
        if (bhp > 0) {
          hpbar(bhp, bmax);
          continue;
        }
        /* boss vaincu */
        boss = false;
        fill(bix, BY, BW, BH, BG);
        fill0(0, TOP + 5, W, 3, BG);
        for (int o = 0; o < nballs; o++) fill(balls[o].x, balls[o].y, 6, 6, BG);
        nballs = 0;
        sc += 25;
        lv = imin(5, lv + 1);
        nb = sc + 100 * bk;
        upd = true;
        mstr = "BOSS VAINCU ! +1 vie";
        msg(mstr);
        boom(bix + 24, BY + 14, 30, C_BOSS, 4, t0, 22);
        shk = t0 + 500;
        mtxt = t0 + 1500;
        continue;
      }
      int hit = -1;
      for (int i = 0; i < ni; i++) {
        item_t *it = &items[i];
        if (it->ty == T_BUG && it->x <= s.x + 2 && s.x < it->x + 20 &&
            it->y <= oy + 6 && s.y < it->y + 18) {
          hit = i;
          break;
        }
      }
      if (hit >= 0) {
        fill(items[hit].x, items[hit].y, 20, 18, BG);
        boom(items[hit].x + 10, items[hit].y + 9, 8, C_BUG, 3, t0, 14);
        items[hit] = items[--ni];
        sc += 2;
        upd = true;
      } else if (s.y > SPY) {
        shots[keep++] = s;
      }
    }
    ns = keep;

    /* boules de feu du boss */
    keep = 0;
    for (int o = 0; o < nballs; o++) {
      ball_t bl = balls[o];
      fill(bl.x, bl.y, 6, 6, BG);
      int oy = bl.y;
      bl.yq += imin(340, 180 + 20 * bk) * dt * 256 / 1000;
      bl.y = bl.yq >> 8;
      if (bl.y + 6 > PY && oy < PY + PH && bl.x + 6 > px && bl.x < px + PW) {
        if (shield <= t0) {
          lv--;
          hurt = t0 + 400;
          combo = 0;
          upd = true;
          boom(px + 16, PY, 8, C_HURT, 3, t0, 13);
          shk = t0 + 350;
        } else {
          boom(bl.x + 3, PY - 4, 4, C_SHIELD, 2, t0, 10);
        }
      } else if (bl.y + 6 <= H) {
        balls[keep++] = bl;
      }
    }
    nballs = keep;

    /* chute */
    keep = 0;
    for (int i = 0; i < ni; i++) {
      item_t it = items[i];
      fill(it.x, it.y, 20, 18, BG);
      int oy = it.y;
      it.yq += dyq;
      it.y = it.yq >> 8;
      if (it.y + 16 > PY && oy < PY + PH && it.x + 18 > px && it.x + 2 < px + PW) {
        upd = true;
        switch (it.ty) {
          case T_BUG:
            if (shield > t0) {
              sc += 1;
              boom(it.x + 10, PY - 4, 6, C_SHIELD, 2, t0, 10);
            } else {
              lv--;
              hurt = t0 + 400;
              combo = 0;
              boom(px + 16, PY, 8, C_HURT, 3, t0, 13);
              shk = t0 + 350;
            }
            break;
          case T_SHIELD: shield = t0 + SHT; break;
          case T_SLOW: slow = t0 + SLT; break;
          case T_GUN: gun = t0 + GNT; break;
          case T_STAR:
            combo++;
            sc += 5 * mul(combo);
            boom(it.x + 10, PY - 4, 6, C_STAR, 2, t0, 10);
            break;
          default:
            combo++;
            sc += mul(combo);
            boom(it.x + 10, PY - 4, 3, C_TOKEN, 1, t0, 10);
            break;
        }
      } else if (it.y + 18 <= H) {
        draw_item(it.ty, it.x, it.y);
        items[keep++] = it;
      } else if ((it.ty == T_TOKEN || it.ty == T_STAR) && combo) {
        combo = 0; /* objet rate : fin du combo */
        upd = true;
      }
    }
    ni = keep;

    /* eclats d'explosion : effacer, avancer (avec gravite) */
    keep = 0;
    for (int i = 0; i < np; i++) {
      part_t q = parts[i];
      fill(q.x, q.y, 3, 3, BG);
      if (q.end <= t0) continue;
      q.xq += q.vx * dt * 256 / 1000;
      q.yq += q.vy * dt * 256 / 1000;
      q.vy += 400 * dt / 1000;
      q.x = q.xq >> 8;
      q.y = q.yq >> 8;
      if (q.y > TOP + 8 && q.y < H - 3) parts[keep++] = q;
    }
    np = keep;
    if (upd) hud(sc, lv, imax(sc, best), mul(combo));

    for (int b = 0; b < ns; b++) fill(shots[b].x, shots[b].y, 2, 6, YL);
    for (int o = 0; o < nballs; o++) {
      fill(balls[o].x, balls[o].y, 6, 6, RD);
      fill(balls[o].x + 2, balls[o].y + 2, 2, 2, YL);
    }
    if (boss) boss_draw(bix, bflash > t0);
    sprite(px, PY, S, leg, (hurt > t0 && (t0 / 66) % 2) ? RD : OR);
    bool on = shield > t0 && (shield - t0 > 2000 || (t0 / 125) % 2 == 0);
    fill(px + 2, PY - 4, PW - 4, 2, on ? BL : BG);
    fill(px + 15, PY - 8, 3, 4, gun > t0 ? GY : BG);
    for (int i = 0; i < np; i++) fill(parts[i].x, parts[i].y, 3, 3, parts[i].col);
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
      hurt += pd;
      nxt += pd;
      bdrop += pd;
      shk += pd;
      for (int i = 0; i < np; i++) parts[i].end += pd;
      if (mtxt) mtxt += pd;
      last = now();
      continue;
    }
    int32_t w = FRAME - (now() - t0);
    if (w > 0) eadk_timing_msleep(w);
  }
  ox = oy = 0;
  return sc;
}

static const char *const TIPS[] = {
  "Les etoiles valent 5 points !",
  "5 {} d'affilee : le combo passe a x2.",
  "Le combo monte jusqu'a x5.",
  "Le bouclier te protege pendant 8 secondes.",
  "Le ralenti dure 6 secondes : profites-en !",
  "Avec l'AK-47, Clawd tire tout seul.",
  "Un boss arrive a 50 points.",
  "Battre un boss : +25 points et +1 vie.",
  "Rater un {} remet le combo a zero.",
  "OK pendant la partie : pause.",
};

static void clawd_logo(void) { sprite(127, 30, 6, 0, OR); }

int main(int argc, char *argv[]) {
  int best = 0;
  char buf[24];
  sp_splash("CLAWD CATCH", "by ERROR-404", BG, OR, TIPS, (int)(sizeof(TIPS) / sizeof(TIPS[0])), clawd_logo);
  while (true) {
    title(best);
    if (!wait_start()) return 0;
    while (true) {
      int old = best;
      int sc = game(best);
      best = imax(best, sc);
      fill0(60, 76, 200, 120, BK);
      fill0(60, 76, 200, 2, OR);
      fill0(60, 194, 200, 2, OR);
      ctext("GAME OVER", 84, RD, BK);
      snprintf(buf, sizeof(buf), "Score : %d", sc);
      ctext(buf, 106, WH, BK);
      if (sc > old) {
        ctext("NOUVEAU RECORD !", 128, YL, BK);
      } else {
        snprintf(buf, sizeof(buf), "Record : %d", best);
        ctext(buf, 128, YL, BK);
      }
      ctext("OK : rejouer", 152, OR, BK);
      ctext("Retour : menu", 172, GY, BK);
      eadk_timing_msleep(500);
      if (!wait_start()) break;
    }
  }
}
