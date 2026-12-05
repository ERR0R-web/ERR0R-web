# Clawd Catch - mini jeu NumWorks
# Fleches gauche/droite : bouger
# Attrape les {} (+1) et les etoiles (+5)
# Evite les bugs rouges ! 3 vies.
# Bonus : bouclier bleu (bugs sans effet 8 s)
#         sablier cyan (chute ralentie 6 s)
#         AK-47 (tir auto sur les bugs 8 s)
# OK / EXE : jouer, puis pause en jeu
# Retour (Back) : quitter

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


def sprite(x, y, s, leg, col):
  rows = BODY + (LEGS[leg],)
  for j in range(6):
    row = rows[j]
    i = 0
    while i < 11:
      c = row[i]
      k = i
      while k < 11 and row[k] == c:
        k += 1
      fill_rect(x + i * s, y + j * s, (k - i) * s, s,
                col if c == "O" else (BK if c == "K" else BG))
      i = k


def draw_item(t, x, y):
  if t == 0:
    draw_string("{}", x, y, GR, BG)
  elif t == 1:
    fill_rect(x + 4, y + 4, 12, 10, RD)
    fill_rect(x, y + 6, 20, 2, RD)
    fill_rect(x, y + 11, 20, 2, RD)
    fill_rect(x + 6, y + 6, 2, 2, WH)
    fill_rect(x + 12, y + 6, 2, 2, WH)
  elif t == 2:
    draw_string("*", x + 5, y, YL, BG)
  elif t == 3:
    fill_rect(x + 3, y + 2, 14, 9, BL)
    fill_rect(x + 5, y + 11, 10, 3, BL)
    fill_rect(x + 8, y + 14, 4, 2, BL)
    fill_rect(x + 9, y + 4, 2, 8, WH)
    fill_rect(x + 6, y + 6, 8, 2, WH)
  elif t == 5:
    fill_rect(x, y + 5, 5, 6, BR)
    fill_rect(x + 4, y + 5, 10, 4, GY)
    fill_rect(x + 13, y + 6, 7, 2, GY)
    fill_rect(x + 13, y + 8, 4, 2, BR)
    fill_rect(x + 8, y + 9, 3, 3, GY)
    fill_rect(x + 10, y + 11, 3, 3, GY)
  else:
    fill_rect(x + 3, y + 1, 14, 2, CY)
    fill_rect(x + 5, y + 3, 10, 3, CY)
    fill_rect(x + 8, y + 6, 4, 6, CY)
    fill_rect(x + 5, y + 12, 10, 3, CY)
    fill_rect(x + 3, y + 15, 14, 2, CY)


def bar(x, n, col):
  fill_rect(x, TOP + 1, n, 3, col)
  fill_rect(x + n, TOP + 1, 100 - n, 3, BG)


def hud(sc, lv, best):
  fill_rect(0, 0, W, TOP - 1, BG)
  draw_string("Score " + str(sc), 4, 1, WH, BG)
  draw_string("Best " + str(best), 130, 1, OR, BG)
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


def title():
  fill_rect(0, 0, W, H, BG)
  draw_string("CLAWD CATCH", 105, 18, OR, BG)
  sprite(127, 60, 6, 0, OR)
  draw_string("Attrape les {} et les *", 45, 110, GR, BG)
  draw_string("Evite les bugs !", 80, 128, RD, BG)
  draw_item(3, 40, 150)
  draw_string("bouclier", 65, 150, BL, BG)
  draw_item(4, 170, 150)
  draw_string("ralenti", 195, 150, CY, BG)
  draw_item(5, 40, 172)
  draw_string("AK-47 : tir auto", 65, 172, GY, BG)
  draw_string("OK pour jouer", 95, 200, WH, BG)


def game(best):
  fill_rect(0, 0, W, H, BG)
  fx = (W - PW) / 2
  px = int(fx)
  sc, lv, leg = 0, 3, 0
  shield = slow = gun = hurt = 0
  items, shots = [], []
  bars = [0, 0, 0]
  look = lc = None
  hud(sc, lv, best)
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
    v = 110 + 170 * sc / (sc + 150)
    if slow > t0:
      v /= 2
    dy = v * dt
    redraw = False
    # deplacement
    d = 0
    if keydown(KEY_LEFT):
      d = -1
    if keydown(KEY_RIGHT):
      d = 1
    if d:
      fx = max(0, min(W - PW, fx + d * (260 + min(80, sc)) * dt))
      nx = int(fx)
      if nx != px:
        fill_rect(px, PY - 8, PW, 6, BG)
        if nx > px:
          fill_rect(px, PY - 8, nx - px, PH + 8, BG)
        else:
          fill_rect(nx + PW, PY - 8, px - nx, PH + 8, BG)
        px = nx
        redraw = True
        if t0 > legt:
          leg ^= 1
          legt = t0 + 0.1
    # apparition
    if t0 >= nxt:
      nxt = t0 + 0.3 + 30 / (sc + 60)
      r = randint(0, 39)
      if r < 2:
        ty = 2
      elif r == 2:
        ty = 3
      elif r == 3:
        ty = 4
      elif r == 4:
        ty = 5
      elif r < 17 + min(6, sc // 40):
        ty = 1
      else:
        ty = 0
      items.append([ty, randint(0, W - 20), SPY, SPY])
    # tirs : effacer, avancer, toucher les bugs
    if gun > t0 and t0 >= fire:
      fire = t0 + 0.12
      shots.append([px + PW // 2 - 1, PY - 14, PY - 14])
    alive = []
    for b in shots:
      fill_rect(b[0], b[1], 2, 6, BG)
      b[2] -= 300 * dt
      b[1] = int(b[2])
      hit = None
      for it in items:
        if it[0] == 1 and it[1] <= b[0] + 2 and b[0] < it[1] + 20 \
           and it[2] <= b[1] + 6 and b[1] < it[2] + 18:
          hit = it
          break
      if hit:
        items.remove(hit)
        fill_rect(hit[1], hit[2], 20, 18, BG)
        sc += 2
        hud(sc, lv, max(sc, best))
      elif b[1] > SPY:
        alive.append(b)
    shots = alive
    # chute : on ne redessine que les objets qui ont bouge
    keep = []
    for it in items:
      ty, x, y, yf = it
      yf += dy
      it[3] = yf
      ny = int(yf)
      if ny != y:
        fill_rect(x, y, 20, 18, BG)
        if y + 18 > PY - 8 and x + 20 > px and x < px + PW:
          redraw = True
      if ny + 16 > PY and ny < PY + PH and x + 18 > px and x + 2 < px + PW:
        if ny == y:
          fill_rect(x, y, 20, 18, BG)
        redraw = True
        if ty == 1:
          if shield > t0:
            sc += 1
          else:
            lv -= 1
            hurt = t0 + 0.4
        elif ty == 3:
          shield = t0 + SHT
        elif ty == 4:
          slow = t0 + SLT
        elif ty == 5:
          gun = t0 + GNT
        else:
          sc += 5 if ty == 2 else 1
        hud(sc, lv, max(sc, best))
      elif ny + 18 <= H:
        if ny != y:
          it[2] = ny
          draw_item(ty, x, ny)
        keep.append(it)
    items = keep
    for b in shots:
      fill_rect(b[0], b[1], 2, 6, YL)
    # Clawd et ses accessoires : seulement si quelque chose a change
    col = RD if hurt > t0 and int(t0 * 15) % 2 else OR
    if redraw or col != lc:
      sprite(px, PY, S, leg, col)
      lc = col
      look = None
    on = shield > t0 and (shield - t0 > 2 or int(t0 * 8) % 2 == 0)
    g = gun > t0
    if look != (on, g):
      fill_rect(px + 2, PY - 4, PW - 4, 2, BL if on else BG)
      fill_rect(px + 15, PY - 8, 3, 4, GY if g else BG)
      look = (on, g)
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
      last = monotonic()
      look = lc = None
      continue
    w = 0.02 - (monotonic() - t0)
    if w > 0:
      sleep(w)
  return sc


def main():
  best = 0
  title()
  if not wait_start():
    return
  while True:
    sc = game(best)
    best = max(best, sc)
    fill_rect(60, 70, 200, 90, BK)
    fill_rect(60, 70, 200, 2, OR)
    fill_rect(60, 158, 200, 2, OR)
    draw_string("GAME OVER", 115, 80, RD, BK)
    draw_string("Score : " + str(sc), 100, 105, WH, BK)
    draw_string("OK : rejouer", 100, 130, OR, BK)
    sleep(0.5)
    if not wait_start():
      return


main()
