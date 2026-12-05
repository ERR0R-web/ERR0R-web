#!/usr/bin/env python3
"""Ajoute l'ecran de chargement "version ERROR-404" a un jeu NumPlay.

Usage : numplay-splash.py <dossier NumPlay> <jeu>   (g2048, buckshot, blockblast, leveldevil)

Copie numworks/common/splash.h dans games/common/ et modifie games/<jeu>/src/main.c :
les astuces et le logo sont ajoutes avant main(), et sp_splash() est appele juste apres
np_app_begin(). Les jeux restent ceux de NumPlay (Mason Chen, GPL v3) : seule cette
modification est faite, voir numworks/thirdparty/NUMPLAY-MODIFICATIONS.txt.
"""
import os
import shutil
import sys

GAMES = {
    "g2048": {
        "name": "2048", "color": "0xE605", "bg": "0x18C3",
        "tips": [
            "Deux tuiles egales qui se touchent fusionnent.",
            "Garde ta plus grosse tuile dans un coin.",
            "Evite de remplir le plateau trop vite.",
            "Objectif : atteindre la tuile 2048 !",
            "Pense un coup a l'avance avant de glisser.",
        ],
        "logo": """
  static const uint16_t c[4] = {0xEF7B, 0xEF19, 0xF5AF, 0xE605};
  static const char *const t[4] = {"2", "4", "8", "2"};
  for (int i = 0; i < 4; i++) {
    int x = 122 + 40 * (i % 2), y = 10 + 40 * (i / 2);
    sp_fill(x, y, 36, 36, c[i]);
    eadk_display_draw_string(t[i], (eadk_point_t){x + 13, y + 9}, true, 0x39E7, c[i]);
  }
""",
    },
    "buckshot": {
        "name": "BUCKSHOT", "color": "0xD8A3", "bg": "0x0841",
        "tips": [
            "Compte les cartouches reelles et a blanc.",
            "La loupe montre la cartouche chargee.",
            "La biere ejecte la cartouche actuelle.",
            "Les cigarettes rendent une charge de vie.",
            "Les menottes font sauter le tour du croupier.",
            "Le telephone revele une cartouche a venir.",
            "Medicament perime : tout gagner... ou perdre.",
        ],
        "logo": """
  static const int x0[5] = {104, 128, 152, 176, 200};
  for (int i = 0; i < 5; i++) {
    uint16_t c = i % 2 ? 0x4A69 : 0xD8A3;
    sp_fill(x0[i], 30, 16, 40, c);
    sp_fill(x0[i], 70, 16, 12, 0xCD06);
  }
""",
    },
    "blockblast": {
        "name": "BLOCK BLAST", "color": "0x3B3F", "bg": "0x10A6",
        "tips": [
            "Remplis une ligne ou une colonne pour l'effacer.",
            "Effacer plusieurs lignes d'un coup : combo !",
            "Garde de la place pour les grosses pieces.",
            "Tu perds si aucune piece ne rentre plus.",
            "Regarde les 3 pieces avant de poser la premiere.",
        ],
        "logo": """
  static const uint16_t c[4] = {0xF8A6, 0xFE60, 0x2E6C, 0x3B3F};
  static const signed char p[8][2] = {{0,0},{1,0},{2,0},{0,1},{3,1},{2,2},{3,2},{1,2}};
  for (int i = 0; i < 8; i++) sp_fill(120 + 20 * p[i][0], 22 + 20 * p[i][1], 18, 18, c[i % 4]);
""",
    },
    "leveldevil": {
        "name": "LEVEL DEVIL", "color": "0xF9E7", "bg": "0x0000",
        "tips": [
            "Le niveau te piege : mefie-toi de tout !",
            "Le sol peut disparaitre sous tes pieds.",
            "Atteins la porte pour finir le niveau.",
            "Chaque mort t'apprend ou est le piege.",
            "Observe avant de sauter, prends ton temps.",
        ],
        "logo": """
  sp_fill(140, 30, 40, 40, 0xF9E7);
  sp_fill(140, 22, 8, 10, 0xF9E7);
  sp_fill(172, 22, 8, 10, 0xF9E7);
  sp_fill(150, 42, 6, 8, 0x0000);
  sp_fill(164, 42, 6, 8, 0x0000);
  sp_fill(150, 58, 20, 4, 0x0000);
  sp_fill(100, 78, 120, 6, 0x9CF3);
""",
    },
}


def main():
    root, game = sys.argv[1], sys.argv[2]
    cfg = GAMES[game]
    here = os.path.dirname(os.path.abspath(__file__))
    shutil.copy(os.path.join(here, "..", "common", "splash.h"), os.path.join(root, "games", "common", "splash.h"))
    path = os.path.join(root, "games", game, "src", "main.c")
    src = open(path).read()
    tips = "".join('  "%s",\n' % t for t in cfg["tips"])
    block = (
        "/* Modifie par ERROR-404 (decembre 2026) : ecran de chargement, voir numplay-splash.py */\n"
        '#include "../../common/splash.h"\n'
        "static const char *const SP_TIPS[] = {\n" + tips + "};\n"
        "static void sp_logo(void) {" + cfg["logo"] + "}\n\n"
    )
    call = (
        '  sp_splash("%s", "version ERROR-404", %s, %s, SP_TIPS, (int)(sizeof(SP_TIPS) / sizeof(SP_TIPS[0])), sp_logo);\n'
        % (cfg["name"], cfg["bg"], cfg["color"])
    )
    head = "int main(void) {\n  np_app_begin();\n"
    if src.count(head) != 1:
        sys.exit("main() introuvable dans " + path)
    src = src.replace(head, block + head + call)
    open(path, "w").write(src)
    print("ecran de chargement ajoute :", path)


if __name__ == "__main__":
    main()
