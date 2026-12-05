# Undercover - jeu d'ambiance pour NumWorks (3 a 12 joueurs)
#
# Les Civils recoivent tous le meme mot. Les Undercovers recoivent
# un mot proche, sans savoir qu'ils sont Undercover. Mr White
# n'a pas de mot et doit bluffer.
# Chacun donne un indice sur son mot, puis on vote pour eliminer
# un joueur.
# - Civils : gagnent quand tous les Undercovers et Mr White sont elimines
# - Undercovers et Mr White : gagnent s'il ne reste plus qu'un Civil
# - Mr White elimine : il peut deviner le mot des Civils et gagner seul
#
# Noms des joueurs (facultatif) : ligne "Noms" du menu sur "Perso",
# lettres au clavier (comme en mode alpha), <x] efface.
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
        "Plage/Piscine;Mer/Lac;Montagne/Colline;Foret/Jungle;Desert/Savane;"
        "Hotel/Camping;Chateau/Palais;Ecole/College;Cinema/Theatre;"
        "Musee/Bibliotheque;Hopital/Pharmacie;Avion/Helicoptere;Train/Metro;"
        "Bus/Tramway;Velo/Trottinette;Bateau/Sous-marin;Fusee/Satellite;"
        "Voiture/Camion;Guitare/Violon;Piano/Batterie;Chanteur/Rappeur;"
        "Danse/Gym;Football/Rugby;Tennis/Ping-pong;Basket/Handball;"
        "Ski/Snowboard;Natation/Plongee;Boxe/Judo;Echecs/Dames;Cartes/Des;"
        "Lego/Puzzle;Toboggan/Balancoire;Medecin/Infirmier;Policier/Pompier;"
        "Professeur/Directeur;Roi/Prince;Pirate/Viking;Vampire/Zombie;"
        "Sorciere/Fee;Dragon/Dinosaure;Robot/Cyborg;Astronaute/Pilote;"
        "Soleil/Lune;Pluie/Orage;Neige/Grele;Arc-en-ciel/Aurore;Noel/Paques;"
        "Mariage/Anniversaire;Vacances/Week-end;Telephone/Tablette;"
        "Ordinateur/Console;Livre/Magazine;Stylo/Crayon;Montre/Bracelet;"
        "Lunettes/Lentilles;Lit/Canape;Coussin/Oreiller;Douche/Baignoire;"
        "Savon/Shampoing;Casquette/Chapeau;Echarpe/Cravate;Botte/Sandale;"
        "Short/Jupe;Fourchette/Cuillere;Four/Micro-ondes;Rose/Tulipe;"
        "Sapin/Palmier;Photo/Selfie;Momie/Squelette;Tresor/Coffre;"
        "Bougie/Lampe;Ecureuil/Lapin;Grenouille/Crapaud;Tortue/Escargot;"
        "Aigle/Faucon;Perroquet/Toucan;Girafe/Zebre;Elephant/Rhinoceros;"
        "Kangourou/Koala;Ours/Panda;Singe/Gorille;Crocodile/Alligator;"
        "Poulpe/Meduse;Baleine/Orque;Moustique/Mouche;Fourmi/Termite;"
        "Coq/Poule;Mouton/Lama;Cochon/Sanglier;Chameau/Dromadaire;"
        "Araignee/Scorpion;Spaghetti/Lasagnes;Sushi/Maki;Tacos/Kebab;"
        "Raclette/Fondue;Quiche/Tarte;Cookie/Brownie;Donut/Beignet;"
        "Popcorn/Barbe a papa;Nutella/Confiture;Yaourt/Compote;"
        "Omelette/Oeuf dur;Saucisse/Jambon;Poulet/Dinde;Saumon/Thon;"
        "Ananas/Noix de coco;Pasteque/Melon;Raisin/Myrtille;Tomate/Poivron;"
        "Concombre/Courgette;Patate/Patate douce;Coca/Ice tea;"
        "Lait/Chocolat chaud;Miel/Sirop;Sel/Poivre;Macaron/Meringue;"
        "Paris/Londres;New York/Los Angeles;Japon/Chine;Italie/Espagne;"
        "Afrique/Amerique;Igloo/Cabane;Tour Eiffel/Big Ben;Pyramide/Sphinx;"
        "Volcan/Geyser;Ile/Presqu'ile;Riviere/Cascade;Grotte/Tunnel;"
        "Parc/Jardin;Zoo/Aquarium;Supermarche/Marche;Boulangerie/Patisserie;"
        "Restaurant/Cantine;Aeroport/Gare;Stade/Gymnase;Prison/Commissariat;"
        "Eglise/Cathedrale;Ferme/Grange;Port/Phare;Netflix/YouTube;"
        "Instagram/TikTok;Snapchat/WhatsApp;Minecraft/Roblox;"
        "Fortnite/Call of Duty;Mario/Sonic;Pokemon/Digimon;Manette/Clavier;"
        "Ecouteurs/Casque;Wifi/Bluetooth;Imprimante/Scanner;"
        "Calculatrice/Regle;Television/Projecteur;Appareil photo/Camera;"
        "Drone/Avion RC;Harry Potter/Star Wars;Batman/Spiderman;"
        "Superman/Iron Man;Mickey/Donald;Shrek/Hulk;Pikachu/Rondoudou;"
        "Simba/Nemo;Pere Noel/Lapin de Paques;Licorne/Pegase;Sirene/Nymphe;"
        "Fantome/Esprit;Ninja/Samourai;Cowboy/Indien;Chevalier/Mousquetaire;"
        "Clown/Mime;Magicien/Illusionniste;Detective/Espion;Chef/Cuisinier;"
        "Coiffeur/Barbier;Facteur/Livreur;Boulanger/Patissier;Avocat/Juge;"
        "Youtubeur/Streamer;Volley/Beach-volley;Golf/Mini-golf;"
        "Patinage/Roller;Surf/Skate;Escalade/Randonnee;Karate/Taekwondo;"
        "Course/Marathon;Bowling/Billard;Flechettes/Tir a l'arc;"
        "Cache-cache/Chat perche;Monopoly/Cluedo;Uno/Mille bornes;"
        "Poupee/Peluche;Ballon/Frisbee;Cerf-volant/Parapente;Hiver/Automne;"
        "Printemps/Ete;Matin/Soir;Nuit/Crepuscule;Etoile/Planete;"
        "Comete/Meteorite;Tornade/Ouragan;Brouillard/Nuage;Tonnerre/Eclair;"
        "Feu/Braise;Glacon/Givre;Parapluie/Parasol;Sac a dos/Valise;"
        "Portefeuille/Porte-monnaie;Cle/Cadenas;Miroir/Fenetre;"
        "Porte/Portail;Escalier/Ascenseur;Bureau/Table;Chaise/Tabouret;"
        "Armoire/Commode;Tapis/Moquette;Rideau/Store;Couette/Couverture;"
        "Pyjama/Peignoir;Pull/Sweat;Jean/Jogging;Chaussons/Pantoufles;"
        "Gants/Moufles;Bague/Collier;Parfum/Deodorant;"
        "Dentifrice/Brosse a dents;Ciseaux/Couteau;Marteau/Tournevis;"
        "Colle/Scotch;Gomme/Effaceur;Cahier/Classeur;Sac/Panier;"
        "Bouteille/Gourde;Verre/Tasse;Assiette/Bol;Casserole/Poele;"
        "Frigo/Congelateur;Aspirateur/Balai;Harpe/Lyre;Trompette/Saxophone;"
        "Flute/Clarinette;Micro/Haut-parleur;Concert/Festival;"
        "Karaoke/Chorale;Disco/Boite de nuit;Cirque/Fete foraine;"
        "Halloween/Carnaval;Pique-nique/Barbecue;Bapteme/Communion;"
        "Examen/Controle;Recreation/Pause;Devoirs/Expose;Lycee/Universite")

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
NOMS = ("Civil", "Undercover", "Mr White")
COUL = (GR, RD, CY)
KEYS = (KEY_UP, KEY_DOWN, KEY_LEFT, KEY_RIGHT, KEY_OK, KEY_EXE, KEY_BACK)


# touches (numeros ion) et lettres qu'elles portent en mode alpha
LETTRES = {18: "a", 19: "b", 20: "c", 21: "d", 22: "e", 23: "f", 24: "g",
           25: "h", 26: "i", 27: "j", 28: "k", 29: "l", 30: "m", 31: "n",
           32: "o", 33: "p", 34: "q", 36: "r", 37: "s", 38: "t", 39: "u",
           40: "v", 42: "w", 43: "x", 44: "y", 45: "z", 46: " "}
KEY_EFFACE = 17
NOMLEN = 9
# noms saisis (vides = "Joueur N") ; PERSO[0] : noms personnalises actifs
NOMJ = [""] * 12
PERSO = [False]


def nom(i):
  if PERSO[0] and NOMJ[i]:
    return NOMJ[i]
  return "Joueur " + str(i + 1)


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


def getkey(keys=KEYS):
  while True:
    for k in keys:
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
  labels = ("Joueurs", "Undercovers", "Mr White", "Noms")
  cols = (AC, RD, CY, YL)
  fill_rect(0, 0, W, H, BG)
  cbig("UNDERCOVER", 8, 5, WH, AC)
  ct("Qui cache son jeu ?", 40, GY)
  ct("OK : distribuer les mots", 202, YL)
  while True:
    vals = (n, u, f, "Perso" if PERSO[0] else "Auto ")
    for i in range(4):
      y = 66 + 28 * i
      b = PA if i == sel else BG
      fill_rect(16, y - 4, 288, 26, b)
      if i == sel:
        fill_rect(16, y - 4, 4, 26, cols[i])
      draw_string(labels[i], 34, y, cols[i], b)
      draw_string(("< " if i == sel else "  ") + str(vals[i]) +
                  (" >" if i == sel else "  ") + " ", 190, y, WH, b)
    fill_rect(0, 178, W, 20, BG)
    ct("Civils : " + str(n - u - f), 180, GR)
    k = getkey()
    if k == KEY_BACK:
      return None
    if k == KEY_OK:
      return [n, u, f]
    if k == KEY_UP:
      sel = (sel + 3) % 4
    elif k == KEY_DOWN:
      sel = (sel + 1) % 4
    elif sel == 3:
      PERSO[0] = not PERSO[0]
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


def nom_cell(i, sel):
  x = 18 + 146 * (i % 2)
  y = 32 + 24 * (i // 2)
  b = AC if i == sel else PA
  fill_rect(x, y, 138, 22, b)
  if NOMJ[i] or i == sel:
    t = NOMJ[i] + ("_" if i == sel and len(NOMJ[i]) < NOMLEN else "")
    draw_string(t, x + 6, y + 2, WH, b)
  else:
    draw_string("Joueur " + str(i + 1), x + 6, y + 2, GY, b)


def noms_screen(n):
  # saisie des noms ; False si Retour (on revient aux reglages)
  keys = KEYS + (KEY_EFFACE,) + tuple(LETTRES)
  sel = 0
  fill_rect(0, 0, W, H, BG)
  cbig("NOMS", 6, 4, WH, AC)
  for i in range(n):
    nom_cell(i, sel)
  ct("<x] efface   - espace", 178, GY)
  ct("OK : jouer", 200, YL)
  while True:
    k = getkey(keys)
    if k == KEY_OK:
      for i in range(n):
        NOMJ[i] = NOMJ[i].rstrip()
      return True
    if k == KEY_BACK:
      return False
    old = sel
    t = NOMJ[sel]
    d = {KEY_UP: -2, KEY_DOWN: 2, KEY_LEFT: -1, KEY_RIGHT: 1}.get(k, 0)
    if d:
      if 0 <= sel + d < n:
        sel += d
    elif k == KEY_EFFACE:
      NOMJ[sel] = t[:-1]
    elif len(t) < NOMLEN:
      c = LETTRES[k]
      if c != " " and (t == "" or t[-1] == " "):
        c = c.upper()
      if c != " " or (t != "" and t[-1] != " "):
        NOMJ[sel] = t + c
    if sel != old:
      NOMJ[old] = NOMJ[old].rstrip()
      nom_cell(old, sel)
    nom_cell(sel, sel)


LAST = [-1]


NPAIRES = MOTS.count(";") + 1


def paire(i):
  # i-eme paire, sans decouper toute la liste (economise la memoire)
  d = 0
  for _ in range(i):
    d = MOTS.find(";", d) + 1
  e = MOTS.find(";", d)
  return MOTS[d:e if e >= 0 else len(MOTS)].split("/")


def deal(n, u, f):
  i = randint(0, NPAIRES - 1)
  while i == LAST[0]:
    i = randint(0, NPAIRES - 1)
  LAST[0] = i
  a, b = paire(i)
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
    cbig(nom(i).upper(), 30, 6, WH, AC)
    ct("Prends la calculatrice", 104, WH)
    ct("et cache l'ecran aux autres", 124, GY)
    ct("OK : voir mon mot", 186, YL)

  def word_screen():
    fill_rect(0, 0, W, H, BG)
    ct(nom(i), 12, GY)
    if role == FAN:
      flip(30, 40, 260, 130, PA, CY)
      ct("Tu es", 54, WH, PA)
      cbig("MR WHITE", 80, 5, CY)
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
  # celui qui commence n'est jamais Mr White (si possible)
  ok = [i for i in range(len(roles)) if alive[i] and roles[i] != FAN]
  return ok[randint(0, len(ok) - 1)]


def round_screen(titre, j):
  def draw():
    fill_rect(0, 0, W, H, BG)
    cbig(titre, 34, 5, WH, AC)
    ct(nom(j) + " commence.", 96, YL)
    ct("Chacun donne un indice", 124, WH)
    ct("sur son mot, a tour de role.", 144, GY)
    ct("OK : passer au vote", 192, AC)
  draw()
  wait_ok(draw)


def cell(i, sel, alive, roles):
  x = 18 + 146 * (i % 2)
  y = 44 + 26 * (i // 2)
  t = nom(i)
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
  # renvoie True si Mr White elimine a devine le mot des Civils
  res = [False]

  def draw():
    fill_rect(0, 0, W, H, BG)
    ct(nom(i) + " est elimine", 14, WH)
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
    ct(("des Civils", "des Undercovers", "de Mr White")[gagnant] + " !", 36, c)
    draw_string("Civils : " + motc, 14, 62, GR, BG)
    draw_string("Undercovers : " + moti, 14, 80, RD, BG)
    for i in range(n):
      x = 14 + 150 * (i % 2)
      y = 104 + 16 * (i // 2)
      fill_rect(x, y + 4, 8, 8, COUL[roles[i]])
      draw_string(nom(i), x + 14, y - 1, COUL[roles[i]], BG)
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
    draw_string(nom(i), x, y, GY, BG)
    draw_string("%3d" % pts[i], x + 100, y, c, BG)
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
    if PERSO[0] and not noms_screen(r[0]):
      cfg = r
      continue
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
