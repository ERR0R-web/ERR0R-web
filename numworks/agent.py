# Agent Double - jeu d'ambiance pour NumWorks (3 a 12 joueurs)
#
# Les Civils recoivent tous le meme mot. Les Infiltres recoivent
# un mot proche, sans savoir qu'ils sont infiltres. Les Fantomes
# n'ont pas de mot et doivent bluffer.
# Chacun donne un indice sur son mot, puis on vote pour eliminer
# un joueur.
# - Civils : gagnent quand tous les Infiltres et Fantomes sont elimines
# - Infiltres et Fantomes : gagnent s'il ne reste plus qu'un Civil
# - Fantome elimine : il peut deviner le mot des Civils et gagner seul
#
# Fleches : choisir   OK / EXE : valider   Retour : retour / quitter

from kandinsky import fill_rect, draw_string
from ion import keydown, KEY_UP, KEY_DOWN, KEY_LEFT, KEY_RIGHT
from ion import KEY_OK, KEY_EXE, KEY_BACK
from time import sleep
from random import randint

W, H = 320, 222
BG = (14, 14, 26)
PA = (32, 32, 54)
AC = (160, 100, 255)
SH = (70, 40, 130)
CY = (60, 220, 230)
GR = (90, 220, 120)
RD = (240, 70, 90)
WH = (240, 240, 240)
GY = (120, 120, 145)
YL = (255, 210, 60)

# Paires de mots : mot A / mot B (on tire au hasard lequel est civil)
MOTS = ("Chat/Chien;Lion/Tigre;Requin/Dauphin;Abeille/Guepe;"
        "Papillon/Libellule;Serpent/Lezard;Cheval/Ane;Vache/Chevre;"
        "Loup/Renard;Hibou/Corbeau;Pingouin/Phoque;Souris/Hamster;"
        "Pizza/Burger;Crepe/Gaufre;Chocolat/Caramel;Ketchup/Mayonnaise;"
        "Pates/Riz;Frites/Chips;Glace/Sorbet;Cafe/The;Pomme/Poire;"
        "Fraise/Cerise;Citron/Orange;Banane/Mangue;Carotte/Radis;"
        "Fromage/Beurre;Pain/Brioche;Croissant/Pain au chocolat;"
        "Limonade/Jus d'orange;Soupe/Salade;Bonbon/Chewing-gum;"
        "Plage/Piscine;Mer/Lac;Montagne/Colline;Foret/Jungle;"
        "Desert/Savane;Hotel/Camping;Chateau/Palais;Ecole/College;"
        "Cinema/Theatre;Musee/Bibliotheque;Hopital/Pharmacie;"
        "Avion/Helicoptere;Train/Metro;Bus/Tramway;Velo/Trottinette;"
        "Bateau/Sous-marin;Fusee/Satellite;Voiture/Camion;"
        "Guitare/Violon;Piano/Batterie;Chanteur/Rappeur;Danse/Gym;"
        "Football/Rugby;Tennis/Ping-pong;Basket/Handball;Ski/Snowboard;"
        "Natation/Plongee;Boxe/Judo;Echecs/Dames;Cartes/Des;"
        "Lego/Puzzle;Toboggan/Balancoire;"
        "Medecin/Infirmier;Policier/Pompier;Professeur/Directeur;"
        "Roi/Prince;Pirate/Viking;Vampire/Zombie;Sorciere/Fee;"
        "Dragon/Dinosaure;Robot/Cyborg;Astronaute/Pilote;"
        "Soleil/Lune;Pluie/Orage;Neige/Grele;Arc-en-ciel/Aurore;"
        "Noel/Paques;Mariage/Anniversaire;Vacances/Week-end;"
        "Telephone/Tablette;Ordinateur/Console;Livre/Magazine;"
        "Stylo/Crayon;Montre/Bracelet;Lunettes/Lentilles;"
        "Lit/Canape;Coussin/Oreiller;Douche/Baignoire;Savon/Shampoing;"
        "Casquette/Chapeau;Echarpe/Cravate;Botte/Sandale;Short/Jupe;"
        "Fourchette/Cuillere;Four/Micro-ondes;Rose/Tulipe;Sapin/Palmier;"
        "Photo/Selfie;Momie/Squelette;Tresor/Coffre;Bougie/Lampe")

# Police en gros pixels (3 x 5) pour les titres
FC = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789!?-'"
FG = (".#.#.#####.##.#", "##.#.###.#.###.", ".###..#..#...##",
      "##.#.##.##.###.", "####..##.#..###", "####..##.#..#..",
      ".###..#.##.#.##", "#.##.#####.##.#", "###.#..#..#.###",
      "..#..#..##.#.#.", "#.##.###.#.##.#", "#..#..#..#..###",
      "#.########.##.#", "##.#.##.##.##.#", ".#.#.##.##.#.#.",
      "##.#.###.#..#..", ".#.#.##.###..##", "##.#.###.#.##.#",
      ".###...#...###.", "###.#..#..#..#.", "#.##.##.##.####",
      "#.##.##.##.#.#.", "#.##.########.#", "#.##.#.#.#.##.#",
      "#.##.#.#..#..#.", "###..#.#.#..###", "####.##.##.####",
      ".#.##..#..#.###", "##...#.#.#..###", "##...#.#...###.",
      "#.##.####..#..#", "####..##...###.", ".###..####.####",
      "###..#.#..#..#.", "####.#####.####", "####.####..###.",
      ".#..#..#.....#.", "##...#.#.....#.", "......###......",
      ".#..#..........")
CIV, INF, FAN = 0, 1, 2
NOMS = ("Civil", "Infiltre", "Fantome")
COUL = (GR, RD, CY)
KEYS = (KEY_UP, KEY_DOWN, KEY_LEFT, KEY_RIGHT, KEY_OK, KEY_EXE, KEY_BACK)


class Quit(Exception):
  pass


def glyph(ch):
  i = FC.find(ch)
  if i < 0:
    return None
  return FG[i]


def big(t, x, y, s, c):
  for ch in t:
    g = glyph(ch)
    if g:
      for j in range(5):
        i = 0
        while i < 3:
          if g[j * 3 + i] == "#":
            k = i
            while k < 3 and g[j * 3 + k] == "#":
              k += 1
            fill_rect(x + i * s, y + j * s, (k - i) * s, s, c)
            i = k
          else:
            i += 1
    x += 4 * s


def cbig(t, y, s, c, sh=None):
  x = (W - (4 * len(t) - 1) * s) // 2
  if sh:
    big(t, x + s // 2 + 1, y + s // 2 + 1, s, sh)
  big(t, x, y, s, c)


def ct(t, y, c, b=BG):
  draw_string(t, (W - 10 * len(t)) // 2, y, c, b)


def card(x, y, w, h, c, border):
  fill_rect(x + 3, y, w - 6, h, border)
  fill_rect(x, y + 3, w, h - 6, border)
  fill_rect(x + 1, y + 1, w - 2, h - 2, border)
  fill_rect(x + 3, y + 3, w - 6, h - 6, c)


def flip(x, y, w, h, c, border):
  # petite animation de carte qui se retourne
  for s in (8, 4, 2, 1):
    ww = w // s
    card(x + (w - ww) // 2, y, ww, h, c, border)
    sleep(0.03)
  card(x, y, w, h, c, border)


def getkey():
  while True:
    for k in KEYS:
      if keydown(k):
        while keydown(k):
          sleep(0.02)
        return KEY_OK if k == KEY_EXE else k
    sleep(0.02)


def confirm():
  card(50, 70, 220, 82, BG, AC)
  ct("Quitter la partie ?", 84, WH)
  ct("OK : oui", 108, YL)
  ct("Retour : non", 126, GY)
  return getkey() == KEY_OK


def wait_ok(redraw):
  # attend OK ; Retour propose de quitter la partie
  while True:
    k = getkey()
    if k == KEY_OK:
      return
    if k == KEY_BACK:
      if confirm():
        raise Quit()
      redraw()


def setup(cfg):
  n, u, f = cfg
  sel = 0
  labels = ("Joueurs", "Infiltres", "Fantomes")
  cols = (AC, RD, CY)
  fill_rect(0, 0, W, H, BG)
  cbig("AGENT DOUBLE", 10, 5, WH, AC)
  ct("Qui cache son jeu ?", 46, GY)
  ct("OK : distribuer les mots", 202, YL)
  while True:
    vals = (n, u, f)
    for i in range(3):
      y = 74 + 34 * i
      b = PA if i == sel else BG
      fill_rect(16, y - 6, 288, 30, b)
      if i == sel:
        fill_rect(16, y - 6, 4, 30, cols[i])
      draw_string(labels[i], 34, y, cols[i], b)
      draw_string(("< " if i == sel else "  ") + str(vals[i]) +
                  (" >" if i == sel else "  ") + " ", 210, y, WH, b)
    fill_rect(0, 176, W, 20, BG)
    ct("Civils : " + str(n - u - f), 178, GR)
    k = getkey()
    if k == KEY_BACK:
      return None
    if k == KEY_OK:
      return [n, u, f]
    if k == KEY_UP:
      sel = (sel + 2) % 3
    elif k == KEY_DOWN:
      sel = (sel + 1) % 3
    else:
      d = 1 if k == KEY_RIGHT else -1
      if sel == 0:
        n = max(3, min(12, n + d))
      elif sel == 1:
        u = max(0, u + d)
      else:
        f = max(0, f + d)
      # il faut au moins 1 imposteur et plus de Civils que d'imposteurs
      if u + f == 0:
        if sel == 2:
          f = 1
        else:
          u = 1
      while n - u - f <= u + f:
        if f > 0 and (sel == 2 or u <= 1):
          f -= 1
        else:
          u -= 1
        if u + f == 0:
          u = 1


LAST = [-1]


def deal(n, u, f):
  paires = MOTS.split(";")
  i = randint(0, len(paires) - 1)
  while i == LAST[0]:
    i = randint(0, len(paires) - 1)
  LAST[0] = i
  a, b = paires[i].split("/")
  if randint(0, 1):
    a, b = b, a
  roles = [CIV] * (n - u - f) + [INF] * u + [FAN] * f
  for k in range(n - 1, 0, -1):
    j = randint(0, k)
    roles[k], roles[j] = roles[j], roles[k]
  return roles, a, b


def word_big(w, y, c):
  w = w.upper()
  s = 4 if len(w) <= 13 else 3
  cbig(w, y, s, c)


def reveal(i, role, mot):
  def pass_screen():
    fill_rect(0, 0, W, H, BG)
    cbig("JOUEUR " + str(i + 1), 30, 6, WH, AC)
    ct("Prends la calculatrice", 104, WH)
    ct("et cache l'ecran aux autres", 124, GY)
    ct("OK : voir mon mot", 186, YL)

  def word_screen():
    fill_rect(0, 0, W, H, BG)
    ct("Joueur " + str(i + 1), 12, GY)
    if role == FAN:
      flip(30, 40, 260, 130, PA, CY)
      ct("Tu es le", 54, WH, PA)
      cbig("FANTOME", 80, 5, CY)
      ct("Tu n'as pas de mot :", 122, WH, PA)
      ct("ecoute et bluffe !", 142, GY, PA)
    else:
      flip(30, 40, 260, 130, PA, AC)
      ct("Ton mot secret", 56, GY, PA)
      word_big(mot, 92, YL)
    ct("OK : cacher et passer", 190, YL)

  pass_screen()
  wait_ok(pass_screen)
  word_screen()
  wait_ok(word_screen)
  fill_rect(0, 0, W, H, BG)


def first(roles, alive):
  # celui qui commence n'est jamais un Fantome (si possible)
  ok = [i for i in range(len(roles)) if alive[i] and roles[i] != FAN]
  return ok[randint(0, len(ok) - 1)]


def round_screen(titre, j):
  def draw():
    fill_rect(0, 0, W, H, BG)
    cbig(titre, 34, 5, WH, AC)
    ct("Joueur " + str(j + 1) + " commence.", 96, YL)
    ct("Chacun donne un indice", 124, WH)
    ct("sur son mot, a tour de role.", 144, GY)
    ct("OK : passer au vote", 192, AC)
  draw()
  wait_ok(draw)


def cell(i, sel, alive, roles):
  x = 18 + 146 * (i % 2)
  y = 44 + 26 * (i // 2)
  t = "Joueur " + str(i + 1)
  if not alive[i]:
    fill_rect(x, y, 138, 22, BG)
    draw_string(t, x + 6, y + 2, GY, BG)
    fill_rect(x + 104, y + 6, 26, 10, COUL[roles[i]])
    return
  b = AC if i == sel else PA
  fill_rect(x, y, 138, 22, b)
  draw_string(t, x + 6, y + 2, WH, b)


def vote(roles, alive):
  n = len(roles)
  sel = [i for i in range(n) if alive[i]][0]

  def draw():
    fill_rect(0, 0, W, H, BG)
    cbig("VOTE", 8, 5, WH, AC)
    for i in range(n):
      cell(i, sel, alive, roles)
    ct("Qui eliminer ?  OK : valider", 202, GY)

  draw()
  while True:
    k = getkey()
    if k == KEY_OK and alive[sel]:
      return sel
    if k == KEY_BACK:
      if confirm():
        raise Quit()
      draw()
      continue
    d = {KEY_UP: -2, KEY_DOWN: 2, KEY_LEFT: -1, KEY_RIGHT: 1}.get(k, 0)
    j = sel + d
    # on saute les joueurs deja elimines
    while 0 <= j < n and not alive[j]:
      j += d
    if d and 0 <= j < n and (d % 2 == 0 or j // 2 == sel // 2):
      old, sel = sel, j
      cell(old, sel, alive, roles)
      cell(sel, sel, alive, roles)


def eliminated(i, role, motc, moti):
  # renvoie True si le Fantome elimine a devine le mot des Civils
  res = [False]

  def draw():
    fill_rect(0, 0, W, H, BG)
    ct("Joueur " + str(i + 1) + " est elimine", 14, WH)
    flip(30, 40, 260, 110, PA, COUL[role])
    ct("Il etait", 52, GY, PA)
    cbig(NOMS[role].upper(), 76, 5, COUL[role])
    if role == INF:
      ct("Son mot : " + moti, 120, WH, PA)
    if role == FAN:
      ct("Il tente de deviner le mot", 160, WH)
      ct("des Civils. A-t-il trouve ?", 178, WH)
      ct("OK : oui   Retour : non", 200, YL)
    else:
      ct("OK : continuer", 190, YL)

  draw()
  if role != FAN:
    wait_ok(draw)
    return False
  return getkey() == KEY_OK


def winner(roles, alive):
  imp = civ = 0
  for i in range(len(roles)):
    if alive[i]:
      if roles[i] == CIV:
        civ += 1
      else:
        imp += 1
  if imp == 0:
    return CIV
  if civ <= 1:
    return INF
  return -1


def end_screen(gagnant, roles, motc, moti, pts, fan):
  n = len(roles)
  for i in range(n):
    if gagnant == FAN:
      pts[i] += 5 if i == fan else 0
    elif gagnant == CIV:
      pts[i] += 2 if roles[i] == CIV else 0
    else:
      pts[i] += 3 if roles[i] != CIV else 0

  def draw():
    fill_rect(0, 0, W, H, BG)
    c = COUL[gagnant]
    cbig("VICTOIRE", 6, 5, c, SH)
    ct(("des Civils", "des Infiltres", "du Fantome")[gagnant] + " !", 36, c)
    draw_string("Civils : " + motc, 14, 62, GR, BG)
    draw_string("Infiltres : " + moti, 14, 80, RD, BG)
    for i in range(n):
      x = 14 + 150 * (i % 2)
      y = 104 + 16 * (i // 2)
      fill_rect(x, y + 4, 8, 8, COUL[roles[i]])
      draw_string("J" + str(i + 1) + " " + NOMS[roles[i]], x + 14, y - 1,
                  WH, BG)
    ct("OK : scores", 204, YL)

  draw()
  while getkey() != KEY_OK:
    pass


def scores(pts):
  fill_rect(0, 0, W, H, BG)
  cbig("SCORES", 8, 5, WH, AC)
  top = max(pts)
  for i in range(len(pts)):
    x = 20 + 150 * (i % 2)
    y = 46 + 24 * (i // 2)
    c = YL if pts[i] == top and top > 0 else WH
    draw_string("J" + str(i + 1), x, y, GY, BG)
    draw_string(str(pts[i]) + " pts", x + 50, y, c, BG)
  ct("OK : rejouer   Retour : menu", 200, AC)
  return getkey()


def partie(cfg, pts):
  n, u, f = cfg
  roles, motc, moti = deal(n, u, f)
  alive = [True] * n
  for i in range(n):
    reveal(i, roles[i], moti if roles[i] == INF else motc)
  round_screen("C'EST PARTI !", first(roles, alive))
  while True:
    i = vote(roles, alive)
    alive[i] = False
    if eliminated(i, roles[i], motc, moti):
      end_screen(FAN, roles, motc, moti, pts, i)
      return
    g = winner(roles, alive)
    if g >= 0:
      end_screen(g, roles, motc, moti, pts, -1)
      return
    round_screen("TOUR SUIVANT", first(roles, alive))


def main():
  cfg = [5, 1, 0]
  pts = []
  while True:
    r = setup(cfg)
    if r is None:
      return
    if len(pts) != r[0]:
      pts = [0] * r[0]
    cfg = r
    while True:
      try:
        partie(cfg, pts)
      except Quit:
        break
      if scores(pts) != KEY_OK:
        break


main()
