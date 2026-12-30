// Données des défis (source : PCGamesN). Modifiez ce fichier pour corriger un palier.
// Chaque catégorie : [nom, défi ({n} = palier), 5 camos, 5 paliers]
const MODES = {
  mp: {
    label: "Multijoueur", gold: "Or", diamond: "Diamant", master: "DM Ultra",
    categories: [
      ["Spray", "{n} éliminations", ["Shards", "Ambush", "Frozen Lake", "Debris", "Prosper"], [25, 50, 100, 250, 300]],
      ["Stripes", "{n} médailles tir à la tête", ["Gravel", "Graze", "Frost", "Thrash", "Bengal"], [10, 20, 30, 50, 75]],
      ["Classic", "{n} fois : 5 éliminations sans mourir", ["Platoon", "Ash", "Checkpoint", "Coercion", "Ransom"], [3, 5, 10, 15, 20]],
      ["Geometric", "{n} médailles tir de loin", ["Blockade", "Warsaw", "Transform", "Fraction", "Bloodline"], [5, 10, 15, 25, 50]],
      ["Flora", "{n} éliminations d'ennemis détectés, étourdis ou aveuglés par vos équipements", ["Frith", "Old Growth", "Nectar", "Lumber", "Cherry Blossom"], [5, 15, 30, 50, 75]],
      ["Science", "{n} éliminations à bout portant", ["Teleport", "Cosmonaut", "Decipher", "Integer", "Policia"], [5, 15, 30, 50, 75]],
      ["Psychedelic", "{n} fois : 2 éliminations rapides ou plus", ["Groovy", "Seducer", "Blush", "Melancholy", "Bliss"], [5, 10, 15, 20, 25]],
    ],
  },
  zm: {
    label: "Zombies", gold: "Vipère d'or", diamond: "Plague Diamond", master: "Dark Aether",
    categories: [
      ["Grunge", "{n} éliminations", ["Stroke", "Glacier", "Grudge", "Bloodshed", "Rotten"], [50, 250, 750, 1500, 2500]],
      ["Liquid", "{n} éliminations critiques", ["Wasteland", "Amphibian", "Boundary", "Threshold", "Banished"], [50, 250, 750, 1500, 2500]],
      ["Brushstroke", "{n} éliminations avec l'arme Pack-a-Punch", ["Extortion", "Degeneration", "Downfall", "Drench", "Chemical"], [50, 250, 750, 1500, 2500]],
      ["Vintage", "{n} éliminations d'élites", ["Decadence", "Bravado", "Funkadelic", "Boutique", "Maniac"], [3, 6, 9, 12, 15]],
      ["Fauna", "{n} fois : 10 éliminations rapides", ["Growl", "Scavenger", "Zebra", "Blue Tiger", "Rising Tiger"], [2, 4, 6, 8, 10]],
      ["Topography", "{n} fois : 3 critiques rapides ou plus", ["Acidic", "Gunrunner", "Forecast", "Cartographer", "Sunder"], [5, 10, 15, 20, 25]],
      ["Infection", "{n} fois : 20 éliminations d'affilée sans être touché", ["Corrosion", "Corrosion (variante)", "Entropy", "Glitch", "Conviction"], [2, 4, 6, 8, 10]],
    ],
  },
};

// Armes de base : elles fixent le nombre d'armes en or demandé pour le diamant.
const CLASSES = {
  "Fusils d'assaut": ["XM4", "AK-47", "Krig 6", "QBZ-83", "FFAR 1"],
  "Mitraillettes": ["MP5", "Milano 821", "AK-74u", "KSP 45", "Bullfrog"],
  "Fusils tactiques": ["Type 63", "M16", "AUG", "DMR 14"],
  "Mitrailleuses": ["Stoner 63", "RPD", "M60"],
  "Fusils de précision": ["Pellington 703", "LW3 - Tundra", "M82"],
  "Pistolets": ["1911", "Magnum", "Diamatti"],
  "Fusils à pompe": ["Hauer 77", "Gallo SA12"],
  "Lanceurs": ["Cigma 2", "RPG-7"],
  "Mêlée": ["Couteau"],
  "Spéciales": ["M79"],
};

// Armes DLC : [nom, mention affichée] (sources : Boss Lobbies, Games Atlas).
const DLC = {
  "Fusils d'assaut": [["Groza", "S1"], ["FARA 83", "S2"], ["C58", "S4"], ["EM2", "S5"], ["Grav", "S6"], ["Vargo 52", "Après S6"]],
  "Mitraillettes": [["MAC-10", "S1"], ["LC10", "S2"], ["PPSh-41", "S3"], ["OTs 9", "S4"], ["TEC-9", "S5"], ["LAPA", "S6"], ["UGR", "Après S6"]],
  "Fusils tactiques": [["CARV.2", "S3"]],
  "Mitrailleuses": [["MG 82", "S4"]],
  "Fusils de précision": [["ZRG 20mm", "S2"], ["Swiss K31", "S3"]],
  "Pistolets": [["AMP63", "S3"], ["Marshal", "S5"]],
  "Fusils à pompe": [["Streetsweeper", "S1"], [".410 Ironhide", "S6"]],
  "Mêlée": [["Sledgehammer", "S1"], ["Wakizashi", "S1"], ["E-Tool", "S2"], ["Machete", "S2"], ["Baseball Bat", "S3"],
    ["Mace", "S4"], ["Cane", "S5"], ["Sai", "S5"], ["Battle Axe", "S6"], ["Hammer and Sickle", "S6"], ["Scythe", "Après S6"]],
  "Spéciales": [["R1 Shadowhunter", "S2"], ["Ballistic Knife", "S3"], ["Nail Gun", "S4"]],
};

// Défis multijoueur par classe (source des paliers finaux : Dexerto).
// Dans l'ordre des 7 catégories : [défi, palier du 5e camo].
// Les paliers 1 à 4 ne sont connus que si le défi est identique au tableau générique ci-dessus.
const HEAD = "{n} médailles tir à la tête";
const CLASSIC = "{n} fois : 5 éliminations sans mourir";
const LONG = "{n} médailles tir de loin";
const FLORA = "{n} éliminations d'ennemis détectés, étourdis ou aveuglés par vos équipements";
const POINT = "{n} éliminations à bout portant";
const COVER = "{n} éliminations d'ennemis à couvert";
const MULTI = "{n} fois : 2 éliminations rapides ou plus";
const gun = (spray, head, long, flora, science) => [
  ["{n} éliminations", spray], [HEAD, head], [CLASSIC, 20], [LONG, long], flora, science, [MULTI, 25],
];
const rifle = gun(300, 100, 50, [FLORA, 75], [COVER, 50]);
const sniper = gun(200, 50, 50, ["{n} éliminations en retenant son souffle", 50], ["{n} éliminations en un seul tir", 50]);

const MP_CLASSES = {
  "Fusils d'assaut": rifle,
  "Mitraillettes": gun(300, 75, 50, [FLORA, 75], [POINT, 75]),
  "Fusils tactiques": rifle,
  "Mitrailleuses": rifle,
  "Fusils de précision": sniper,
  "Pistolets": gun(150, 50, 25, [FLORA, 25], [COVER, 25]),
  "Fusils à pompe": gun(200, 50, 50, [FLORA, 75], [POINT, 75]),
  "Lanceurs": [
    ["{n} éliminations", 50],
    ["Détruire {n} équipements, séries de points ou véhicules", 50],
    ["{n} fois : 3 éliminations sans mourir", 20],
    ["Détruire {n} séries de points au sol ou véhicules", 50],
    ["Détruire {n} séries de points aériennes ou véhicules", 50],
    ["{n} parties avec 3 séries de points ou véhicules ennemis détruits", 10],
    [MULTI, 25],
  ],
  "Mêlée": [
    ["{n} éliminations", 75],
    ["{n} éliminations dans le dos", 25],
    ["{n} coups de grâce", 25],
    ["{n} éliminations en étant blessé", 50],
    ["{n} éliminations en glissant", 50],
    ["{n} éliminations d'ennemis désorientés (flash, paralysante ou fumigène)", 50],
    [MULTI, 25],
  ],
  // Défis non trouvés.
  "Spéciales": null,
};
