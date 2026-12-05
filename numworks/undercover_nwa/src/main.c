/* Undercover - jeu d'ambiance pour NumWorks (.nwa), 3 a 12 joueurs
 *
 * Les Civils recoivent tous le meme mot. Les Undercovers recoivent un mot
 * proche, sans savoir qu'ils sont Undercover. Mr White n'a pas de mot
 * et doit bluffer. Chacun donne un indice, puis on vote pour eliminer
 * un joueur.
 * - Civils : gagnent quand tous les Undercovers et Mr White sont elimines
 * - Undercovers et Mr White : gagnent s'il ne reste plus qu'un Civil
 * - Mr White elimine : il peut deviner le mot des Civils et gagner seul
 *
 * Noms des joueurs (facultatif) : ligne "Noms" du menu sur "Perso",
 * lettres au clavier (comme en mode alpha), <x] efface.
 *
 * Fleches : choisir   OK / EXE : valider   Retour : retour / quitter
 */
#include <eadk.h>
#include <setjmp.h>
#include <stdio.h>
#include "../../common/splash.h"

const char eadk_app_name[] __attribute__((section(".rodata.eadk_app_name"))) = "Undercover";
const uint32_t eadk_api_level __attribute__((section(".rodata.eadk_api_level"))) = 0;

#define RGB(r, g, b) ((eadk_color_t)((((r) >> 3) << 11) | (((g) >> 2) << 5) | ((b) >> 3)))
#define W 320
#define H 240
#define MAXJ 12

static const eadk_color_t BG = RGB(14, 14, 26);
static const eadk_color_t PA = RGB(32, 32, 54);
static const eadk_color_t AC = RGB(160, 100, 255);
static const eadk_color_t SH = RGB(70, 40, 130);
static const eadk_color_t CY = RGB(60, 220, 230);
static const eadk_color_t GR = RGB(90, 220, 120);
static const eadk_color_t RD = RGB(240, 70, 90);
static const eadk_color_t WH = RGB(240, 240, 240);
static const eadk_color_t GY = RGB(120, 120, 145);
static const eadk_color_t YL = RGB(255, 210, 60);

/* Paires de mots : on tire au hasard lequel est celui des Civils */
static const char *const MOTS[][2] = {
  {"Chat", "Chien"}, {"Lion", "Tigre"}, {"Requin", "Dauphin"}, {"Abeille", "Guepe"},
  {"Papillon", "Libellule"}, {"Serpent", "Lezard"}, {"Cheval", "Ane"}, {"Vache", "Chevre"},
  {"Loup", "Renard"}, {"Hibou", "Corbeau"}, {"Pingouin", "Phoque"}, {"Souris", "Hamster"},
  {"Pizza", "Burger"}, {"Crepe", "Gaufre"}, {"Chocolat", "Caramel"}, {"Ketchup", "Mayonnaise"},
  {"Pates", "Riz"}, {"Frites", "Chips"}, {"Glace", "Sorbet"}, {"Cafe", "The"}, {"Pomme", "Poire"},
  {"Fraise", "Cerise"}, {"Citron", "Orange"}, {"Banane", "Mangue"}, {"Carotte", "Radis"},
  {"Fromage", "Beurre"}, {"Pain", "Brioche"}, {"Croissant", "Pain au chocolat"},
  {"Limonade", "Jus d'orange"}, {"Soupe", "Salade"}, {"Bonbon", "Chewing-gum"},
  {"Plage", "Piscine"}, {"Mer", "Lac"}, {"Montagne", "Colline"}, {"Foret", "Jungle"},
  {"Desert", "Savane"}, {"Hotel", "Camping"}, {"Chateau", "Palais"}, {"Ecole", "College"},
  {"Cinema", "Theatre"}, {"Musee", "Bibliotheque"}, {"Hopital", "Pharmacie"},
  {"Avion", "Helicoptere"}, {"Train", "Metro"}, {"Bus", "Tramway"}, {"Velo", "Trottinette"},
  {"Bateau", "Sous-marin"}, {"Fusee", "Satellite"}, {"Voiture", "Camion"}, {"Guitare", "Violon"},
  {"Piano", "Batterie"}, {"Chanteur", "Rappeur"}, {"Danse", "Gym"}, {"Football", "Rugby"},
  {"Tennis", "Ping-pong"}, {"Basket", "Handball"}, {"Ski", "Snowboard"}, {"Natation", "Plongee"},
  {"Boxe", "Judo"}, {"Echecs", "Dames"}, {"Cartes", "Des"}, {"Lego", "Puzzle"},
  {"Toboggan", "Balancoire"}, {"Medecin", "Infirmier"}, {"Policier", "Pompier"},
  {"Professeur", "Directeur"}, {"Roi", "Prince"}, {"Pirate", "Viking"}, {"Vampire", "Zombie"},
  {"Sorciere", "Fee"}, {"Dragon", "Dinosaure"}, {"Robot", "Cyborg"}, {"Astronaute", "Pilote"},
  {"Soleil", "Lune"}, {"Pluie", "Orage"}, {"Neige", "Grele"}, {"Arc-en-ciel", "Aurore"},
  {"Noel", "Paques"}, {"Mariage", "Anniversaire"}, {"Vacances", "Week-end"},
  {"Telephone", "Tablette"}, {"Ordinateur", "Console"}, {"Livre", "Magazine"}, {"Stylo", "Crayon"},
  {"Montre", "Bracelet"}, {"Lunettes", "Lentilles"}, {"Lit", "Canape"}, {"Coussin", "Oreiller"},
  {"Douche", "Baignoire"}, {"Savon", "Shampoing"}, {"Casquette", "Chapeau"},
  {"Echarpe", "Cravate"}, {"Botte", "Sandale"}, {"Short", "Jupe"}, {"Fourchette", "Cuillere"},
  {"Four", "Micro-ondes"}, {"Rose", "Tulipe"}, {"Sapin", "Palmier"}, {"Photo", "Selfie"},
  {"Momie", "Squelette"}, {"Tresor", "Coffre"}, {"Bougie", "Lampe"}, {"Ecureuil", "Lapin"},
  {"Grenouille", "Crapaud"}, {"Tortue", "Escargot"}, {"Aigle", "Faucon"}, {"Perroquet", "Toucan"},
  {"Girafe", "Zebre"}, {"Elephant", "Rhinoceros"}, {"Kangourou", "Koala"}, {"Ours", "Panda"},
  {"Singe", "Gorille"}, {"Crocodile", "Alligator"}, {"Poulpe", "Meduse"}, {"Baleine", "Orque"},
  {"Moustique", "Mouche"}, {"Fourmi", "Termite"}, {"Coq", "Poule"}, {"Mouton", "Lama"},
  {"Cochon", "Sanglier"}, {"Chameau", "Dromadaire"}, {"Araignee", "Scorpion"},
  {"Spaghetti", "Lasagnes"}, {"Sushi", "Maki"}, {"Tacos", "Kebab"}, {"Raclette", "Fondue"},
  {"Quiche", "Tarte"}, {"Cookie", "Brownie"}, {"Donut", "Beignet"}, {"Popcorn", "Barbe a papa"},
  {"Nutella", "Confiture"}, {"Yaourt", "Compote"}, {"Omelette", "Oeuf dur"},
  {"Saucisse", "Jambon"}, {"Poulet", "Dinde"}, {"Saumon", "Thon"}, {"Ananas", "Noix de coco"},
  {"Pasteque", "Melon"}, {"Raisin", "Myrtille"}, {"Tomate", "Poivron"}, {"Concombre", "Courgette"},
  {"Patate", "Patate douce"}, {"Coca", "Ice tea"}, {"Lait", "Chocolat chaud"}, {"Miel", "Sirop"},
  {"Sel", "Poivre"}, {"Macaron", "Meringue"}, {"Paris", "Londres"}, {"New York", "Los Angeles"},
  {"Japon", "Chine"}, {"Italie", "Espagne"}, {"Afrique", "Amerique"}, {"Igloo", "Cabane"},
  {"Tour Eiffel", "Big Ben"}, {"Pyramide", "Sphinx"}, {"Volcan", "Geyser"}, {"Ile", "Presqu'ile"},
  {"Riviere", "Cascade"}, {"Grotte", "Tunnel"}, {"Parc", "Jardin"}, {"Zoo", "Aquarium"},
  {"Supermarche", "Marche"}, {"Boulangerie", "Patisserie"}, {"Restaurant", "Cantine"},
  {"Aeroport", "Gare"}, {"Stade", "Gymnase"}, {"Prison", "Commissariat"}, {"Eglise", "Cathedrale"},
  {"Ferme", "Grange"}, {"Port", "Phare"}, {"Netflix", "YouTube"}, {"Instagram", "TikTok"},
  {"Snapchat", "WhatsApp"}, {"Minecraft", "Roblox"}, {"Fortnite", "Call of Duty"},
  {"Mario", "Sonic"}, {"Pokemon", "Digimon"}, {"Manette", "Clavier"}, {"Ecouteurs", "Casque"},
  {"Wifi", "Bluetooth"}, {"Imprimante", "Scanner"}, {"Calculatrice", "Regle"},
  {"Television", "Projecteur"}, {"Appareil photo", "Camera"}, {"Drone", "Avion RC"},
  {"Harry Potter", "Star Wars"}, {"Batman", "Spiderman"}, {"Superman", "Iron Man"},
  {"Mickey", "Donald"}, {"Shrek", "Hulk"}, {"Pikachu", "Rondoudou"}, {"Simba", "Nemo"},
  {"Pere Noel", "Lapin de Paques"}, {"Licorne", "Pegase"}, {"Sirene", "Nymphe"},
  {"Fantome", "Esprit"}, {"Ninja", "Samourai"}, {"Cowboy", "Indien"},
  {"Chevalier", "Mousquetaire"}, {"Clown", "Mime"}, {"Magicien", "Illusionniste"},
  {"Detective", "Espion"}, {"Chef", "Cuisinier"}, {"Coiffeur", "Barbier"}, {"Facteur", "Livreur"},
  {"Boulanger", "Patissier"}, {"Avocat", "Juge"}, {"Youtubeur", "Streamer"},
  {"Volley", "Beach-volley"}, {"Golf", "Mini-golf"}, {"Patinage", "Roller"}, {"Surf", "Skate"},
  {"Escalade", "Randonnee"}, {"Karate", "Taekwondo"}, {"Course", "Marathon"},
  {"Bowling", "Billard"}, {"Flechettes", "Tir a l'arc"}, {"Cache-cache", "Chat perche"},
  {"Monopoly", "Cluedo"}, {"Uno", "Mille bornes"}, {"Poupee", "Peluche"}, {"Ballon", "Frisbee"},
  {"Cerf-volant", "Parapente"}, {"Hiver", "Automne"}, {"Printemps", "Ete"}, {"Matin", "Soir"},
  {"Nuit", "Crepuscule"}, {"Etoile", "Planete"}, {"Comete", "Meteorite"}, {"Tornade", "Ouragan"},
  {"Brouillard", "Nuage"}, {"Tonnerre", "Eclair"}, {"Feu", "Braise"}, {"Glacon", "Givre"},
  {"Parapluie", "Parasol"}, {"Sac a dos", "Valise"}, {"Portefeuille", "Porte-monnaie"},
  {"Cle", "Cadenas"}, {"Miroir", "Fenetre"}, {"Porte", "Portail"}, {"Escalier", "Ascenseur"},
  {"Bureau", "Table"}, {"Chaise", "Tabouret"}, {"Armoire", "Commode"}, {"Tapis", "Moquette"},
  {"Rideau", "Store"}, {"Couette", "Couverture"}, {"Pyjama", "Peignoir"}, {"Pull", "Sweat"},
  {"Jean", "Jogging"}, {"Chaussons", "Pantoufles"}, {"Gants", "Moufles"}, {"Bague", "Collier"},
  {"Parfum", "Deodorant"}, {"Dentifrice", "Brosse a dents"}, {"Ciseaux", "Couteau"},
  {"Marteau", "Tournevis"}, {"Colle", "Scotch"}, {"Gomme", "Effaceur"}, {"Cahier", "Classeur"},
  {"Sac", "Panier"}, {"Bouteille", "Gourde"}, {"Verre", "Tasse"}, {"Assiette", "Bol"},
  {"Casserole", "Poele"}, {"Frigo", "Congelateur"}, {"Aspirateur", "Balai"}, {"Harpe", "Lyre"},
  {"Trompette", "Saxophone"}, {"Flute", "Clarinette"}, {"Micro", "Haut-parleur"},
  {"Concert", "Festival"}, {"Karaoke", "Chorale"}, {"Disco", "Boite de nuit"},
  {"Cirque", "Fete foraine"}, {"Halloween", "Carnaval"}, {"Pique-nique", "Barbecue"},
  {"Bapteme", "Communion"}, {"Examen", "Controle"}, {"Recreation", "Pause"}, {"Devoirs", "Expose"},
  {"Lycee", "Universite"},
};
#define NMOTS ((int)(sizeof(MOTS) / sizeof(MOTS[0])))

/* Police en gros pixels (3 x 5) pour les titres */
static const char FC[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789!?-'";
static const char *const FG[] = {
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

enum { CIV, INF, FAN };
static const char *const NOMS_MAJ[] = {"CIVIL", "UNDERCOVER", "MR WHITE"};
static const eadk_color_t *const COUL[] = {&GR, &RD, &CY};
#define COL(r) (*COUL[r])

static jmp_buf quit_jb;

/* ---------- dessin ---------- */

static void fill(int x, int y, int w, int h, eadk_color_t c) {
  if (x < 0) { w += x; x = 0; }
  if (y < 0) { h += y; y = 0; }
  if (x + w > W) w = W - x;
  if (y + h > H) h = H - y;
  if (w <= 0 || h <= 0) return;
  eadk_display_push_rect_uniform((eadk_rect_t){x, y, w, h}, c);
}

static int slen(const char *s) {
  int n = 0;
  while (s[n]) n++;
  return n;
}

static void text(const char *s, int x, int y, eadk_color_t fg, eadk_color_t bg) {
  eadk_display_draw_string(s, (eadk_point_t){x, y}, true, fg, bg);
}

static void ct(const char *s, int y, eadk_color_t fg, eadk_color_t bg) {
  text(s, (W - 10 * slen(s)) / 2, y, fg, bg);
}

/* motif 3 x 5 d'un caractere (15 cases), ou NULL */
static const char *glyph(char ch) {
  for (int i = 0; FC[i]; i++) {
    if (FC[i] == ch) return FG[i];
  }
  return NULL;
}

static bool on(const char *g, int k) { return g[k] == '#'; }

static void big(const char *t, int x, int y, int s, eadk_color_t c) {
  for (; *t; t++) {
    const char *g = glyph(*t);
    if (g) {
      for (int j = 0; j < 5; j++) {
        int i = 0;
        while (i < 3) {
          if (on(g, j * 3 + i)) {
            int k = i;
            while (k < 3 && on(g, j * 3 + k)) k++;
            fill(x + i * s, y + j * s, (k - i) * s, s, c);
            i = k;
          } else {
            i++;
          }
        }
      }
    }
    x += 4 * s;
  }
}

static void cbig(const char *t, int y, int s, eadk_color_t c, const eadk_color_t *sh) {
  int x = (W - (4 * slen(t) - 1) * s) / 2;
  if (sh) big(t, x + s / 2 + 1, y + s / 2 + 1, s, *sh);
  big(t, x, y, s, c);
}

static void card(int x, int y, int w, int h, eadk_color_t c, eadk_color_t border) {
  fill(x + 3, y, w - 6, h, border);
  fill(x, y + 3, w, h - 6, border);
  fill(x + 1, y + 1, w - 2, h - 2, border);
  fill(x + 3, y + 3, w - 6, h - 6, c);
}

/* petite animation de carte qui se retourne */
static void flip(int x, int y, int w, int h, eadk_color_t c, eadk_color_t border) {
  static const int div[] = {8, 4, 2};
  for (int i = 0; i < 3; i++) {
    int ww = w / div[i];
    card(x + (w - ww) / 2, y, ww, h, c, border);
    eadk_timing_msleep(30);
  }
  card(x, y, w, h, c, border);
}

/* ---------- clavier ---------- */

static const eadk_key_t KEYS[] = {eadk_key_up, eadk_key_down, eadk_key_left, eadk_key_right,
                                  eadk_key_ok, eadk_key_exe,  eadk_key_back};
#define NKEYS ((int)(sizeof(KEYS) / sizeof(KEYS[0])))

static bool any_down(void) {
  eadk_keyboard_state_t s = eadk_keyboard_scan();
  for (int i = 0; i < NKEYS; i++) {
    if (eadk_keyboard_key_down(s, KEYS[i])) return true;
  }
  return false;
}

/* attend l'appui puis le relachement d'une des touches ; EXE compte comme OK */
static eadk_key_t getkey_in(const eadk_key_t *keys, int n) {
  while (true) {
    eadk_keyboard_state_t s = eadk_keyboard_scan();
    for (int i = 0; i < n; i++) {
      if (eadk_keyboard_key_down(s, keys[i])) {
        while (eadk_keyboard_key_down(eadk_keyboard_scan(), keys[i])) eadk_timing_msleep(20);
        return keys[i] == eadk_key_exe ? eadk_key_ok : keys[i];
      }
    }
    eadk_timing_msleep(20);
  }
}

static eadk_key_t getkey(void) { return getkey_in(KEYS, NKEYS); }

static bool confirm(void) {
  card(50, 76, 220, 82, BG, AC);
  ct("Quitter la partie ?", 90, WH, BG);
  ct("OK : oui", 114, YL, BG);
  ct("Retour : non", 132, GY, BG);
  return getkey() == eadk_key_ok;
}

/* attend OK ; Retour propose de quitter la partie */
static void wait_ok(void (*redraw)(void)) {
  while (true) {
    eadk_key_t k = getkey();
    if (k == eadk_key_ok) return;
    if (k == eadk_key_back) {
      if (confirm()) longjmp(quit_jb, 1);
      redraw();
    }
  }
}

static int rnd(int a, int b) { return a + (int)(eadk_random() % (uint32_t)(b - a + 1)); }

/* ---------- etat de la partie ---------- */

static int n_j, n_inf, n_fan;
static int roles[MAXJ];
static bool alive[MAXJ];
static int pts[MAXJ];
static const char *motc, *moti;
static int last_pair = -1;

/* noms des joueurs : vides = "Joueur N" */
#define NOMLEN 9
static char noms[MAXJ][NOMLEN + 1];
static bool perso = false;

static const char *nom(int i) {
  static char autos[MAXJ][20];
  if (perso && noms[i][0]) return noms[i];
  snprintf(autos[i], sizeof(autos[i]), "Joueur %d", i + 1);
  return autos[i];
}

/* parametres de l'ecran courant (pour le redessiner) */
static int cur_j, cur_sel;
static char cur_titre[24];

/* ---------- reglages ---------- */

static bool setup(void) {
  static const char *const labels[] = {"Joueurs", "Undercovers", "Mr White", "Noms"};
  const eadk_color_t cols[] = {AC, RD, CY, YL};
  int sel = 0;
  char buf[24];
  fill(0, 0, W, H, BG);
  cbig("UNDERCOVER", 10, 5, WH, &AC);
  ct("Qui cache son jeu ?", 44, GY, BG);
  ct("OK : distribuer les mots", 216, YL, BG);
  while (true) {
    int vals[3] = {n_j, n_inf, n_fan};
    for (int i = 0; i < 4; i++) {
      int y = 74 + 30 * i;
      eadk_color_t b = i == sel ? PA : BG;
      fill(16, y - 4, 288, 26, b);
      if (i == sel) fill(16, y - 4, 4, 26, cols[i]);
      text(labels[i], 34, y, cols[i], b);
      if (i < 3) snprintf(buf, sizeof(buf), i == sel ? "< %d >   " : "  %d     ", vals[i]);
      else snprintf(buf, sizeof(buf), i == sel ? "< %s >" : "  %s  ", perso ? "Perso" : "Auto ");
      text(buf, 190, y, WH, b);
    }
    fill(0, 190, W, 20, BG);
    snprintf(buf, sizeof(buf), "Civils : %d", n_j - n_inf - n_fan);
    ct(buf, 192, GR, BG);
    eadk_key_t k = getkey();
    if (k == eadk_key_back) return false;
    if (k == eadk_key_ok) return true;
    if (k == eadk_key_up) {
      sel = (sel + 3) % 4;
    } else if (k == eadk_key_down) {
      sel = (sel + 1) % 4;
    } else if (sel == 3) {
      perso = !perso;
    } else {
      int d = k == eadk_key_right ? 1 : -1;
      if (sel == 0) {
        n_j += d;
        if (n_j < 3) n_j = 3;
        if (n_j > MAXJ) n_j = MAXJ;
      } else if (sel == 1) {
        n_inf += d;
        if (n_inf < 0) n_inf = 0;
      } else {
        n_fan += d;
        if (n_fan < 0) n_fan = 0;
      }
      /* au moins 1 imposteur, et plus de Civils que d'imposteurs */
      if (n_inf + n_fan == 0) {
        if (sel == 2) n_fan = 1;
        else n_inf = 1;
      }
      while (n_j - n_inf - n_fan <= n_inf + n_fan) {
        if (n_fan > 0 && (sel == 2 || n_inf <= 1)) n_fan--;
        else n_inf--;
        if (n_inf + n_fan == 0) n_inf = 1;
      }
    }
  }
}

/* ---------- noms des joueurs ---------- */

/* lettres portees par les touches (comme en mode alpha) */
static const struct { eadk_key_t k; char c; } LETTRES[] = {
  {eadk_key_exp, 'a'}, {eadk_key_ln, 'b'}, {eadk_key_log, 'c'}, {eadk_key_imaginary, 'd'},
  {eadk_key_comma, 'e'}, {eadk_key_power, 'f'}, {eadk_key_sine, 'g'}, {eadk_key_cosine, 'h'},
  {eadk_key_tangent, 'i'}, {eadk_key_pi, 'j'}, {eadk_key_sqrt, 'k'}, {eadk_key_square, 'l'},
  {eadk_key_seven, 'm'}, {eadk_key_eight, 'n'}, {eadk_key_nine, 'o'},
  {eadk_key_left_parenthesis, 'p'}, {eadk_key_right_parenthesis, 'q'}, {eadk_key_four, 'r'},
  {eadk_key_five, 's'}, {eadk_key_six, 't'}, {eadk_key_multiplication, 'u'},
  {eadk_key_division, 'v'}, {eadk_key_one, 'w'}, {eadk_key_two, 'x'}, {eadk_key_three, 'y'},
  {eadk_key_plus, 'z'}, {eadk_key_minus, ' '},
};
#define NLETTRES ((int)(sizeof(LETTRES) / sizeof(LETTRES[0])))

static void small(const char *t, int y, eadk_color_t c) {
  eadk_display_draw_string(t, (eadk_point_t){(W - 7 * slen(t)) / 2, y}, false, c, BG);
}

static void nom_cell(int i, int sel) {
  char buf[20];
  int x = 18 + 146 * (i % 2);
  int y = 34 + 26 * (i / 2);
  eadk_color_t b = i == sel ? AC : PA;
  fill(x, y, 138, 22, b);
  if (noms[i][0] || i == sel) {
    int n = slen(noms[i]);
    snprintf(buf, sizeof(buf), "%s%s", noms[i], i == sel && n < NOMLEN ? "_" : "");
    text(buf, x + 6, y + 2, WH, b);
  } else {
    snprintf(buf, sizeof(buf), "Joueur %d", i + 1);
    text(buf, x + 6, y + 2, GY, b);
  }
}

/* saisie des noms ; false si Retour (on revient aux reglages) */
static bool noms_screen(void) {
  eadk_key_t keys[NKEYS + 1 + NLETTRES];
  int nk = 0;
  for (int i = 0; i < NKEYS; i++) keys[nk++] = KEYS[i];
  keys[nk++] = eadk_key_backspace;
  for (int i = 0; i < NLETTRES; i++) keys[nk++] = LETTRES[i].k;
  int sel = 0;
  fill(0, 0, W, H, BG);
  cbig("NOMS", 6, 4, WH, &AC);
  for (int i = 0; i < n_j; i++) nom_cell(i, sel);
  small("Ecris avec les lettres du clavier", 192, GY);
  small("<x] efface   - espace   fleches : joueur", 206, GY);
  ct("OK : jouer", 221, YL, BG);
  while (true) {
    eadk_key_t k = getkey_in(keys, nk);
    if (k == eadk_key_ok) {
      for (int i = 0; i < n_j; i++) {
        int m = slen(noms[i]);
        while (m > 0 && noms[i][m - 1] == ' ') noms[i][--m] = 0;
      }
      return true;
    }
    if (k == eadk_key_back) return false;
    int old = sel;
    int n = slen(noms[sel]);
    if (k == eadk_key_up) sel -= 2;
    else if (k == eadk_key_down) sel += 2;
    else if (k == eadk_key_left) sel -= 1;
    else if (k == eadk_key_right) sel += 1;
    else if (k == eadk_key_backspace) {
      if (n > 0) noms[sel][n - 1] = 0;
    } else {
      for (int i = 0; i < NLETTRES; i++) {
        if (LETTRES[i].k != k) continue;
        char c = LETTRES[i].c;
        if (n >= NOMLEN || (c == ' ' && (n == 0 || noms[sel][n - 1] == ' '))) break;
        if (c != ' ' && (n == 0 || noms[sel][n - 1] == ' ')) c -= 32;
        noms[sel][n] = c;
        noms[sel][n + 1] = 0;
      }
    }
    if (sel < 0 || sel >= n_j) sel = old;
    if (sel != old) {
      /* pas d'espace en fin de nom */
      int m = slen(noms[old]);
      while (m > 0 && noms[old][m - 1] == ' ') noms[old][--m] = 0;
      nom_cell(old, sel);
    }
    nom_cell(sel, sel);
  }
}

static void deal(void) {
  int i = rnd(0, NMOTS - 1);
  while (i == last_pair) i = rnd(0, NMOTS - 1);
  last_pair = i;
  int a = rnd(0, 1);
  motc = MOTS[i][a];
  moti = MOTS[i][1 - a];
  int k = 0;
  for (int j = 0; j < n_j - n_inf - n_fan; j++) roles[k++] = CIV;
  for (int j = 0; j < n_inf; j++) roles[k++] = INF;
  for (int j = 0; j < n_fan; j++) roles[k++] = FAN;
  for (int j = n_j - 1; j > 0; j--) {
    int r = rnd(0, j);
    int t = roles[j];
    roles[j] = roles[r];
    roles[r] = t;
  }
  for (int j = 0; j < n_j; j++) alive[j] = true;
}

/* ---------- distribution des mots ---------- */

static void upper(char *dst, const char *src, int n);

static void word_big(const char *w, int y, eadk_color_t c) {
  char up[24];
  upper(up, w, sizeof(up));
  cbig(up, y, slen(up) <= 13 ? 4 : 3, c, NULL);
}

static void upper(char *dst, const char *src, int n) {
  int i = 0;
  for (; src[i] && i < n - 1; i++) dst[i] = (src[i] >= 'a' && src[i] <= 'z') ? src[i] - 32 : src[i];
  dst[i] = 0;
}

static void pass_screen(void) {
  char buf[24];
  fill(0, 0, W, H, BG);
  upper(buf, nom(cur_j), sizeof(buf));
  cbig(buf, 34, 6, WH, &AC);
  ct("Prends la calculatrice", 110, WH, BG);
  ct("et cache l'ecran aux autres", 130, GY, BG);
  ct("OK : voir mon mot", 196, YL, BG);
}

static void word_screen(void) {
  fill(0, 0, W, H, BG);
  ct(nom(cur_j), 14, GY, BG);
  if (roles[cur_j] == FAN) {
    flip(30, 44, 260, 136, PA, CY);
    ct("Tu es", 58, WH, PA);
    cbig("MR WHITE", 86, 5, CY, NULL);
    ct("Tu n'as pas de mot :", 128, WH, PA);
    ct("ecoute et bluffe !", 148, GY, PA);
  } else {
    flip(30, 44, 260, 136, PA, AC);
    ct("Ton mot secret", 62, GY, PA);
    word_big(roles[cur_j] == INF ? moti : motc, 100, YL);
  }
  ct("OK : cacher et passer", 200, YL, BG);
}

static void reveal(int j) {
  cur_j = j;
  pass_screen();
  wait_ok(pass_screen);
  word_screen();
  wait_ok(word_screen);
  fill(0, 0, W, H, BG);
}

/* celui qui commence n'est jamais Mr White (si possible) */
static int first(void) {
  int ok[MAXJ], n = 0;
  for (int i = 0; i < n_j; i++) {
    if (alive[i] && roles[i] != FAN) ok[n++] = i;
  }
  return ok[rnd(0, n - 1)];
}

static void round_draw(void) {
  char buf[32];
  fill(0, 0, W, H, BG);
  cbig(cur_titre, 38, 5, WH, &AC);
  snprintf(buf, sizeof(buf), "%s commence.", nom(cur_j));
  ct(buf, 102, YL, BG);
  ct("Chacun donne un indice", 130, WH, BG);
  ct("sur son mot, a tour de role.", 150, GY, BG);
  ct("OK : passer au vote", 204, AC, BG);
}

static void round_screen(const char *titre) {
  int i = 0;
  for (; titre[i] && i < 23; i++) cur_titre[i] = titre[i];
  cur_titre[i] = 0;
  cur_j = first();
  round_draw();
  wait_ok(round_draw);
}

/* ---------- vote ---------- */

static void cell(int i) {
  const char *buf = nom(i);
  int x = 18 + 146 * (i % 2);
  int y = 48 + 26 * (i / 2);
  if (!alive[i]) {
    fill(x, y, 138, 22, BG);
    text(buf, x + 6, y + 2, GY, BG);
    fill(x + 104, y + 6, 26, 10, COL(roles[i]));
    return;
  }
  eadk_color_t b = i == cur_sel ? AC : PA;
  fill(x, y, 138, 22, b);
  text(buf, x + 6, y + 2, WH, b);
}

static void vote_draw(void) {
  fill(0, 0, W, H, BG);
  cbig("VOTE", 10, 5, WH, &AC);
  for (int i = 0; i < n_j; i++) cell(i);
  ct("Qui eliminer ?  OK : valider", 212, GY, BG);
}

static int vote(void) {
  cur_sel = 0;
  while (!alive[cur_sel]) cur_sel++;
  vote_draw();
  while (true) {
    eadk_key_t k = getkey();
    if (k == eadk_key_ok && alive[cur_sel]) return cur_sel;
    if (k == eadk_key_back) {
      if (confirm()) longjmp(quit_jb, 1);
      vote_draw();
      continue;
    }
    int d = k == eadk_key_up ? -2 : k == eadk_key_down ? 2 : k == eadk_key_left ? -1
          : k == eadk_key_right ? 1 : 0;
    if (!d) continue;
    int j = cur_sel + d;
    /* on saute les joueurs deja elimines */
    while (j >= 0 && j < n_j && !alive[j]) j += d;
    if (j >= 0 && j < n_j && (d == 2 || d == -2 || j / 2 == cur_sel / 2)) {
      int old = cur_sel;
      cur_sel = j;
      cell(old);
      cell(cur_sel);
    }
  }
}

/* ---------- elimination et fin ---------- */

static void elim_draw(void) {
  char buf[40];
  int r = roles[cur_j];
  fill(0, 0, W, H, BG);
  snprintf(buf, sizeof(buf), "%s est elimine", nom(cur_j));
  ct(buf, 16, WH, BG);
  flip(30, 44, 260, 112, PA, COL(r));
  ct("Il etait", 56, GY, PA);
  cbig(NOMS_MAJ[r], 82, 5, COL(r), NULL);
  if (r == INF) {
    snprintf(buf, sizeof(buf), "Son mot : %s", moti);
    ct(buf, 124, WH, PA);
  }
  if (r == FAN) {
    ct("Il tente de deviner le mot", 168, WH, BG);
    ct("des Civils. A-t-il trouve ?", 186, WH, BG);
    ct("OK : oui   Retour : non", 210, YL, BG);
  } else {
    ct("OK : continuer", 200, YL, BG);
  }
}

/* renvoie true si Mr White elimine a devine le mot des Civils */
static bool eliminated(int j) {
  cur_j = j;
  elim_draw();
  if (roles[j] != FAN) {
    wait_ok(elim_draw);
    return false;
  }
  return getkey() == eadk_key_ok;
}

/* CIV, INF (Undercovers et Mr White), ou -1 si la partie continue */
static int winner(void) {
  int imp = 0, civ = 0;
  for (int i = 0; i < n_j; i++) {
    if (!alive[i]) continue;
    if (roles[i] == CIV) civ++;
    else imp++;
  }
  if (imp == 0) return CIV;
  if (civ <= 1) return INF;
  return -1;
}

static void end_screen(int gagnant, int fan) {
  char buf[40];
  for (int i = 0; i < n_j; i++) {
    if (gagnant == FAN) pts[i] += i == fan ? 5 : 0;
    else if (gagnant == CIV) pts[i] += roles[i] == CIV ? 2 : 0;
    else pts[i] += roles[i] != CIV ? 3 : 0;
  }
  eadk_color_t c = COL(gagnant);
  fill(0, 0, W, H, BG);
  cbig("VICTOIRE", 8, 5, c, &SH);
  static const char *const qui[] = {"des Civils !", "des Undercovers !", "de Mr White !"};
  ct(qui[gagnant], 38, c, BG);
  snprintf(buf, sizeof(buf), "Civils : %s", motc);
  text(buf, 14, 64, GR, BG);
  snprintf(buf, sizeof(buf), "Undercovers : %s", moti);
  text(buf, 14, 84, RD, BG);
  for (int i = 0; i < n_j; i++) {
    int x = 14 + 150 * (i % 2);
    int y = 110 + 16 * (i / 2);
    fill(x, y + 4, 8, 8, COL(roles[i]));
    text(nom(i), x + 14, y - 1, COL(roles[i]), BG);
  }
  ct("OK : scores", 214, YL, BG);
  while (getkey() != eadk_key_ok) {
  }
}

static eadk_key_t scores(void) {
  char buf[16];
  int top = 0;
  for (int i = 0; i < n_j; i++) {
    if (pts[i] > top) top = pts[i];
  }
  fill(0, 0, W, H, BG);
  cbig("SCORES", 10, 5, WH, &AC);
  for (int i = 0; i < n_j; i++) {
    int x = 20 + 150 * (i % 2);
    int y = 50 + 26 * (i / 2);
    text(nom(i), x, y, GY, BG);
    snprintf(buf, sizeof(buf), "%3d", pts[i]);
    text(buf, x + 100, y, (pts[i] == top && top > 0) ? YL : WH, BG);
  }
  ct("OK : rejouer   Retour : menu", 212, AC, BG);
  return getkey();
}

static void partie(void) {
  deal();
  for (int i = 0; i < n_j; i++) reveal(i);
  round_screen("C'EST PARTI !");
  while (true) {
    int i = vote();
    alive[i] = false;
    if (eliminated(i)) {
      end_screen(FAN, i);
      return;
    }
    int g = winner();
    if (g >= 0) {
      end_screen(g, -1);
      return;
    }
    round_screen("TOUR SUIVANT");
  }
}

static const char *const TIPS[] = {
  "Donne un indice ni trop clair ni trop flou.",
  "Ton mot semble bizarre ? Tu es peut-etre Undercover !",
  "Mr White : ecoute bien les indices avant de parler.",
  "Mr White elimine peut gagner en devinant le mot.",
  "Les Civils gagnent en eliminant tous les imposteurs.",
  "Menu : Noms sur Perso pour ecrire vos prenoms.",
  "Victoire de Mr White : +5 points pour lui.",
  "Si les imposteurs gagnent : +3 points chacun.",
  "Retour pendant la partie pour quitter.",
};

static void uc_logo(void) {
  card(130, 18, 60, 72, SH, AC);
  big("?", 145, 29, 10, YL);
}

int main(int argc, char *argv[]) {
  sp_splash("UNDERCOVER", "by ERROR-404", BG, AC, TIPS, (int)(sizeof(TIPS) / sizeof(TIPS[0])), uc_logo);
  int pts_n = 0;
  n_j = 5;
  n_inf = 1;
  n_fan = 0;
  /* la touche qui a lance l'app est peut-etre encore enfoncee */
  while (any_down()) eadk_timing_msleep(20);
  while (true) {
    if (!setup()) return 0;
    if (perso && !noms_screen()) continue;
    if (pts_n != n_j) {
      for (int i = 0; i < MAXJ; i++) pts[i] = 0;
      pts_n = n_j;
    }
    while (true) {
      if (setjmp(quit_jb)) break;
      partie();
      if (scores() != eadk_key_ok) break;
    }
  }
}
