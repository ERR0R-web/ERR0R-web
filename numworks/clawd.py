# Clawd Catch - mini jeu NumWorks
# Fleches gauche/droite : bouger
# Attrape les {} (+1) et les etoiles (+5)
# Evite les bugs rouges ! 3 vies.
# Bonus : bouclier bleu (bugs sans effet 8 s)
#         sablier cyan (chute ralentie 6 s)
#         AK-47 (tir auto sur les bugs 8 s)
# Combo : chaque {} ou * attrape d'affilee augmente le
#   multiplicateur (x2 tous les 5, jusqu'a x5)
# Boss : un gros bug arrive a 50 points, puis de plus en plus
#   espaces. Clawd tire tout seul, evite ses boules de feu.
#   Victoire = +25 points et +1 vie (5 max)
# OK / EXE : jouer, puis pause en jeu
# Retour (Back) : menu, puis quitter
# Record : garde tant que la console Python reste ouverte.
#   Apres avoir quitte, tape main() pour rejouer sans le perdre.

from kandinsky import fill_rect, draw_string
from ion import keydown, KEY_LEFT, KEY_RIGHT, KEY_OK, KEY_EXE, KEY_BACK
from time import sleep, monotonic
from random import randint

W, H = 320, 222
BG = (24, 24, 32)
OR = (217, 119, 87)
RD = (230, 60, 60)
BK = (20, 20, 20)
GR = (90, 220, 120)
YL = (255, 210, 60)
WH = (240, 240, 240)
BL = (70, 130, 255)
CY = (60, 220, 230)
GY = (150, 150, 160)
BR = (150, 90, 40)

# Dessin du terrain : fr/ds pointent vers les fonctions decalees
# pendant un tremblement d'ecran, sinon vers les fonctions normales
OX = OY = 0
fr = fill_rect
ds = draw_string


def frs(x, y, w, h, c):
  fill_rect(x + OX, y + OY, w, h, c)


def dss(t, x, y, c, b):
  draw_string(t, x + OX, y + OY, c, b)


def boom(parts, x, y, n, cols, t0, sp=1):
  # explosion : n eclats qui partent en gerbe et retombent
  for i in range(n):
    if len(parts) >= 40:
      return
    parts.append([x, y, randint(-120, 120) * sp, randint(-200, 40) * sp,
                  t0 + 0.3 + 0.15 * sp + randint(0, 25) / 100,
                  cols[i % len(cols)], int(x), int(y)])
SHT, SLT, GNT = 8, 6, 8

# Clawd, la mascotte : O = orange, K = yeux, . = fond
BODY = (".OOOOOOOOO.",
        ".OKOOOOOKO.",
        "OOOOOOOOOOO",
        "OOOOOOOOOOO",
        ".OOOOOOOOO.")
LEGS = (".O.O...O.O.", "O.O.....O.O")
S = 3
PW, PH = 33, 18
PY = H - PH - 2
TOP = 22
SPY = TOP + 5

# Le boss : R = corps, W = yeux
BOSS = ("..R......R..",
        "...R....R...",
        "..RRRRRRRR..",
        ".RRWRRRRWRR.",
        "RRRRRRRRRRRR",
        ".RRRRRRRRRR.",
        "R.R.R..R.R.R")
BW, BH = 48, 28
BY = TOP + 10


def pix(rows, x, y, s, cm):
  for j in range(len(rows)):
    row = rows[j]
    n = len(row)
    i = 0
    while i < n:
      c = row[i]
      k = i
      while k < n and row[k] == c:
        k += 1
      fr(x + i * s, y + j * s, (k - i) * s, s, cm[c])
      i = k


def sprite(x, y, s, leg, col):
  pix(BODY + (LEGS[leg],), x, y, s, {"O": col, "K": BK, ".": BG})


def mul(c):
  return 1 + min(4, c // 5)


def msg(t):
  draw_string(t, (W - 10 * len(t)) // 2, 100, YL, BG)


def hpbar(hp, mx):
  n = 312 * hp // mx
  fill_rect(4, TOP + 5, n, 3, RD)
  fill_rect(4 + n, TOP + 5, 312 - n, 3, BG)


def draw_item(t, x, y):
  if t == 0:
    ds("{}", x, y, GR, BG)
  elif t == 1:
    fr(x + 4, y + 4, 12, 10, RD)
    fr(x, y + 6, 20, 2, RD)
    fr(x, y + 11, 20, 2, RD)
    fr(x + 6, y + 6, 2, 2, WH)
    fr(x + 12, y + 6, 2, 2, WH)
  elif t == 2:
    ds("*", x + 5, y, YL, BG)
  elif t == 3:
    fr(x + 3, y + 2, 14, 9, BL)
    fr(x + 5, y + 11, 10, 3, BL)
    fr(x + 8, y + 14, 4, 2, BL)
    fr(x + 9, y + 4, 2, 8, WH)
    fr(x + 6, y + 6, 8, 2, WH)
  elif t == 5:
    fr(x, y + 5, 5, 6, BR)
    fr(x + 4, y + 5, 10, 4, GY)
    fr(x + 13, y + 6, 7, 2, GY)
    fr(x + 13, y + 8, 4, 2, BR)
    fr(x + 8, y + 9, 3, 3, GY)
    fr(x + 10, y + 11, 3, 3, GY)
  else:
    fr(x + 3, y + 1, 14, 2, CY)
    fr(x + 5, y + 3, 10, 3, CY)
    fr(x + 8, y + 6, 4, 6, CY)
    fr(x + 5, y + 12, 10, 3, CY)
    fr(x + 3, y + 15, 14, 2, CY)


def bar(x, n, col):
  fill_rect(x, TOP + 1, n, 3, col)
  fill_rect(x + n, TOP + 1, 100 - n, 3, BG)


def hud(sc, lv, best, m):
  fill_rect(0, 0, W, TOP - 1, BG)
  draw_string("Score " + str(sc), 4, 1, WH, BG)
  if m > 1:
    draw_string("x" + str(m), 108, 1, YL, BG)
  draw_string("Best " + str(best), 140, 1, OR, BG)
  draw_string("<3" * lv, 316 - 20 * lv, 1, RD, BG)
  fill_rect(0, TOP - 1, W, 1, OR)


def pause():
  t0 = monotonic()
  fill_rect(90, 85, 140, 50, BK)
  fill_rect(90, 85, 140, 2, OR)
  fill_rect(90, 133, 140, 2, OR)
  draw_string("PAUSE", 135, 92, OR, BK)
  draw_string("OK : reprendre", 90, 110, WH, BK)
  ok = wait_start()
  fill_rect(90, 85, 140, 50, BG)
  while keydown(KEY_OK) or keydown(KEY_EXE):
    sleep(0.02)
  return monotonic() - t0 if ok else -1


def wait_start():
  while keydown(KEY_OK) or keydown(KEY_EXE):
    sleep(0.02)
  while True:
    if keydown(KEY_OK) or keydown(KEY_EXE):
      return True
    if keydown(KEY_BACK):
      return False
    sleep(0.02)


def ctext(t, y, fg, bg):
  draw_string(t, (W - 10 * len(t)) // 2, y, fg, bg)


def title(best):
  fill_rect(0, 0, W, H, BG)
  draw_string("CLAWD CATCH", 105, 18, OR, BG)
  if best:
    ctext("Record : " + str(best), 38, YL, BG)
  sprite(127, 60, 6, 0, OR)
  draw_string("Attrape les {} et les *", 45, 110, GR, BG)
  draw_string("Evite les bugs et les boss", 30, 128, RD, BG)
  draw_item(3, 40, 150)
  draw_string("bouclier", 65, 150, BL, BG)
  draw_item(4, 170, 150)
  draw_string("ralenti", 195, 150, CY, BG)
  draw_item(5, 40, 172)
  draw_string("AK-47 : tir auto", 65, 172, GY, BG)
  draw_string("OK pour jouer", 95, 200, WH, BG)


def game(best):
  global fr, ds, OX, OY
  fill_rect(0, 0, W, H, BG)
  fx = (W - PW) / 2
  px = int(fx)
  sc, lv, leg, combo = 0, 3, 0, 0
  shield = slow = gun = hurt = 0
  items, shots, balls = [], [], []
  bars = [0, 0, 0]
  look = lc = None
  # boss
  boss = False
  nb, bk = 50, 0
  bx = bix = bhp = bmax = bdir = 0
  bflash = bdrop = mtxt = 0
  blook = None
  mstr = ""
  parts = []
  shk = 0
  hud(sc, lv, best, 1)
  while keydown(KEY_OK) or keydown(KEY_EXE):
    sleep(0.02)
  last = monotonic()
  nxt = last + 0.6
  fire = legt = 0
  while lv > 0:
    t0 = monotonic()
    dt = min(0.1, t0 - last)
    last = t0
    # vitesses en pixels par seconde (temps reel) : progressives et plafonnees
    v = 150 + 270 * sc / (sc + 250)
    if slow > t0:
      v /= 2
    dy = v * dt
    redraw = upd = bdirty = force = False
    # tremblement d'ecran : decalage aleatoire, puis retour au calme
    nox, noy = (randint(-3, 3), randint(-2, 2)) if shk > t0 else (0, 0)
    if nox != OX or noy != OY:
      OX, OY = nox, noy
      fr, ds = (frs, dss) if OX or OY else (fill_rect, draw_string)
      fill_rect(0, TOP + 8, W, H - TOP - 8, BG)
      if mtxt:
        msg(mstr)
      redraw = bdirty = force = True
    # message temporaire
    if mtxt and t0 > mtxt:
      fill_rect(0, 100, W, 18, BG)
      mtxt = 0
    # arrivee du boss
    if not boss and sc >= nb and not mtxt:
      boss = True
      bk += 1
      bhp = bmax = min(40, 12 + 6 * bk)
      bx = (W - BW) / 2
      bix = -1
      bdir = 1
      bdrop = t0 + 1.5
      blook = None
      hpbar(bhp, bmax)
      mstr = "BUG BOSS !"
      msg(mstr)
      mtxt = t0 + 1.2
    # deplacement
    d = 0
    if keydown(KEY_LEFT):
      d = -1
    if keydown(KEY_RIGHT):
      d = 1
    if d:
      fx = max(0, min(W - PW, fx + d * (300 + min(150, sc // 2)) * dt))
      nx = int(fx)
      if nx != px:
        fr(px, PY - 8, PW, 6, BG)
        if nx > px:
          fr(px, PY - 8, nx - px, PH + 8, BG)
        else:
          fr(nx + PW, PY - 8, px - nx, PH + 8, BG)
        px = nx
        redraw = True
        if t0 > legt:
          leg ^= 1
          legt = t0 + 0.1
    # boss : deplacement et boules de feu
    if boss:
      bx += bdir * min(200, 70 + 20 * bk) * dt
      if bx < 0:
        bx, bdir = 0, 1
      elif bx > W - BW:
        bx, bdir = W - BW, -1
      nx = int(bx)
      if bix >= 0 and nx != bix:
        if nx > bix:
          fr(bix, BY, nx - bix, BH, BG)
        else:
          fr(nx + BW, BY, bix - nx, BH, BG)
      bix = nx
      if t0 >= bdrop:
        bdrop = t0 + max(0.5, 1.3 - 0.1 * bk)
        balls.append([bix + BW // 2 - 3, BY + BH, BY + BH])
    # apparition (pas de petits bugs pendant le boss)
    if t0 >= nxt:
      nxt = t0 + (0.22 + 30 / (sc + 60)) * (1.5 if boss else 1)
      r = randint(0, 39)
      if boss:
        ty = 2 if r < 2 else 3 if r == 2 else 5 if r < 6 else 4 if r == 6 else 0
        y0 = BY + BH + 2
      else:
        ty = 2 if r < 2 else 3 if r == 2 else 4 if r == 3 else 5 if r == 4 \
          else 1 if r < 17 + min(6, sc // 40) else 0
        y0 = SPY
      items.append([ty, randint(0, W - 20), y0, y0])
    # tirs : AK-47, ou tir auto pendant le boss
    if (gun > t0 or boss) and t0 >= fire:
      fire = t0 + (0.12 if gun > t0 else 0.35)
      shots.append([px + PW // 2 - 1, PY - 14, PY - 14])
    alive = []
    for b in shots:
      fr(b[0], b[1], 2, 6, BG)
      if b[1] < BY + BH:
        bdirty = True
      # collisions sur tout le trajet depuis l'image precedente (ob -> b[1])
      ob = b[1]
      b[2] -= 420 * dt
      b[1] = int(b[2])
      if boss and b[1] < BY + BH and ob + 6 > BY \
         and bix <= b[0] + 2 and b[0] < bix + BW:
        bhp -= 1
        bflash = t0 + 0.08
        boom(parts, b[0], BY + BH - 4, 2, (YL,), t0)
        if bhp > 0:
          hpbar(bhp, bmax)
          continue
        # boss vaincu
        boss = False
        fr(bix, BY, BW, BH, BG)
        fill_rect(0, TOP + 5, W, 3, BG)
        for o in balls:
          fr(o[0], o[1], 6, 6, BG)
        balls = []
        sc += 25
        lv = min(5, lv + 1)
        nb = sc + 100 * bk
        upd = True
        mstr = "BOSS VAINCU ! +1 vie"
        msg(mstr)
        boom(parts, bix + 24, BY + 14, 30, (RD, YL, OR, WH), t0, 2.2)
        shk = t0 + 0.5
        mtxt = t0 + 1.5
        continue
      hit = None
      for it in items:
        if it[0] == 1 and it[1] <= b[0] + 2 and b[0] < it[1] + 20 \
           and it[2] <= ob + 6 and b[1] < it[2] + 18:
          hit = it
          break
      if hit:
        items.remove(hit)
        fr(hit[1], hit[2], 20, 18, BG)
        boom(parts, hit[1] + 10, hit[2] + 9, 8, (RD, YL, WH), t0, 1.4)
        sc += 2
        upd = True
      elif b[1] > SPY:
        alive.append(b)
    shots = alive
    # boules de feu du boss
    keep = []
    for o in balls:
      fr(o[0], o[1], 6, 6, BG)
      if o[1] + 6 > PY - 8 and o[0] + 6 > px and o[0] < px + PW:
        redraw = True
      oy = o[1]
      o[2] += min(340, 180 + 20 * bk) * dt
      o[1] = int(o[2])
      if o[1] + 6 > PY and oy < PY + PH and o[0] + 6 > px and o[0] < px + PW:
        redraw = True
        if shield <= t0:
          lv -= 1
          hurt = t0 + 0.4
          combo = 0
          upd = True
          boom(parts, px + 16, PY, 8, (RD, OR, YL), t0, 1.3)
          shk = t0 + 0.35
        else:
          boom(parts, o[0] + 3, PY - 4, 4, (BL, WH), t0)
      elif o[1] + 6 <= H:
        keep.append(o)
    balls = keep
    # chute : on ne redessine que les objets qui ont bouge
    keep = []
    for it in items:
      ty, x, y, yf = it
      yf += dy
      it[3] = yf
      ny = int(yf)
      if ny != y:
        fr(x, y, 20, 18, BG)
        if y < BY + BH:
          bdirty = True
        if y + 18 > PY - 8 and x + 20 > px and x < px + PW:
          redraw = True
      if ny + 16 > PY and y < PY + PH and x + 18 > px and x + 2 < px + PW:
        if ny == y:
          fr(x, y, 20, 18, BG)
        redraw = upd = True
        if ty == 1:
          if shield > t0:
            sc += 1
            boom(parts, x + 10, PY - 4, 6, (BL, WH), t0)
          else:
            lv -= 1
            hurt = t0 + 0.4
            combo = 0
            boom(parts, px + 16, PY, 8, (RD, OR, YL), t0, 1.3)
            shk = t0 + 0.35
        elif ty == 3:
          shield = t0 + SHT
        elif ty == 4:
          slow = t0 + SLT
        elif ty == 5:
          gun = t0 + GNT
        else:
          combo += 1
          sc += (5 if ty == 2 else 1) * mul(combo)
          boom(parts, x + 10, PY - 4, 6 if ty == 2 else 3,
               (YL, WH) if ty == 2 else (GR,), t0)
      elif ny + 18 <= H:
        if ny != y or force:
          it[2] = ny
          draw_item(ty, x, ny)
        keep.append(it)
      elif ty == 0 or ty == 2:
        if combo:
          combo = 0
          upd = True
    items = keep
    # eclats d'explosion : effacer, avancer (avec gravite)
    keep = []
    for q in parts:
      fr(q[6], q[7], 3, 3, BG)
      if q[7] > PY - 12:
        redraw = True
      if q[7] < BY + BH + 2:
        bdirty = True
      if q[4] > t0:
        q[0] += q[2] * dt
        q[1] += q[3] * dt
        q[3] += 400 * dt
        q[6], q[7] = int(q[0]), int(q[1])
        if TOP + 8 < q[7] < H - 3:
          keep.append(q)
    parts = keep
    if upd:
      hud(sc, lv, max(sc, best), mul(combo))
    for b in shots:
      fr(b[0], b[1], 2, 6, YL)
    for o in balls:
      fr(o[0], o[1], 6, 6, RD)
      fr(o[0] + 2, o[1] + 2, 2, 2, YL)
    if boss:
      fl = bflash > t0
      if bdirty or blook != (bix, fl):
        pix(BOSS, bix, BY, 4,
            {"R": WH, "W": RD, ".": BG} if fl else {"R": RD, "W": YL, ".": BG})
        blook = (bix, fl)
    # Clawd et ses accessoires : seulement si quelque chose a change
    col = RD if hurt > t0 and int(t0 * 15) % 2 else OR
    if redraw or col != lc:
      sprite(px, PY, S, leg, col)
      lc = col
      look = None
    on = shield > t0 and (shield - t0 > 2 or int(t0 * 8) % 2 == 0)
    g = gun > t0
    if look != (on, g):
      fr(px + 2, PY - 4, PW - 4, 2, BL if on else BG)
      fr(px + 15, PY - 8, 3, 4, GY if g else BG)
      look = (on, g)
    for q in parts:
      fr(q[6], q[7], 3, 3, q[5])
    i = 0
    for end, tot, c in ((shield, SHT, BL), (slow, SLT, CY), (gun, GNT, GY)):
      n = int(100 * (end - t0) / tot) if end > t0 else 0
      if n != bars[i]:
        bar(4 + 106 * i, n, c)
        bars[i] = n
      i += 1
    if keydown(KEY_BACK):
      break
    if keydown(KEY_OK) or keydown(KEY_EXE):
      pd = pause()
      if pd < 0:
        break
      shield += pd
      slow += pd
      gun += pd
      hurt += pd
      nxt += pd
      bdrop += pd
      shk += pd
      for q in parts:
        q[4] += pd
      if mtxt:
        mtxt += pd
      last = monotonic()
      look = lc = blook = None
      continue
    w = 0.02 - (monotonic() - t0)
    if w > 0:
      sleep(w)
  OX = OY = 0
  fr, ds = fill_rect, draw_string
  return sc


BEST = 0


def main():
  global BEST
  while True:
    title(BEST)
    if not wait_start():
      print("Record : " + str(BEST))
      print("Tape main() pour rejouer")
      print("sans perdre ton record.")
      return
    while True:
      old = BEST
      sc = game(BEST)
      BEST = max(BEST, sc)
      fill_rect(60, 66, 200, 120, BK)
      fill_rect(60, 66, 200, 2, OR)
      fill_rect(60, 184, 200, 2, OR)
      ctext("GAME OVER", 74, RD, BK)
      ctext("Score : " + str(sc), 96, WH, BK)
      if sc > old:
        ctext("NOUVEAU RECORD !", 118, YL, BK)
      else:
        ctext("Record : " + str(BEST), 118, YL, BK)
      ctext("OK : rejouer", 142, OR, BK)
      ctext("Retour : menu", 162, GY, BK)
      sleep(0.5)
      if not wait_start():
        break


main()
