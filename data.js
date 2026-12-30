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

// Armes de base. Les armes DLC s'ajoutent depuis l'application.
const CLASSES = {
  "Fusils d'assaut": ["XM4", "AK-47", "Krig 6", "QBZ-83", "FFAR 1"],
  "Mitraillettes": ["MP5", "Milano 821", "AK-74u", "KSP 45", "Bullfrog"],
  "Fusils tactiques": ["Type 63", "M16", "AUG", "DMR 14"],
  "Mitrailleuses": ["Stoner 63", "RPD", "M60"],
  "Fusils de précision": ["Pellington 703", "LW3 - Tundra", "M82"],
  "Pistolets": ["1911", "Magnum", "Diamatti"],
  "Fusils à pompe": ["Hauer 77", "Gallo SA12"],
  "Lanceurs": ["Cigma 2", "RPG-7"],
};
