# Camo Tracker – Black Ops Cold War

Application web pour suivre la progression des camos (Multijoueur et Zombies).
Aucune dépendance, fonctionne hors ligne, installable sur téléphone et PC.

## Lancer

    python3 -m http.server 8000

puis ouvrir http://localhost:8000. Ouvrir `index.html` directement fonctionne aussi (sans le mode hors ligne).
Pour l'utiliser sur téléphone, hébergez le dépôt, par exemple avec GitHub Pages.

## Données

- Armes, défis et paliers sont dans `data.js` (sources : PCGamesN, Dexerto, Boss Lobbies, Games Atlas ; les jeux ont pu être mis à jour depuis).
- Paliers multijoueur 1 à 4 : « non vérifié » quand le défi de la classe diffère du tableau générique.
- Non vérifiés : défis des armes spéciales, variantes Zombies (lanceurs, mêlée, spéciales), règle du Diamant.

La progression reste dans le navigateur : utilisez « Sauvegarder » pour la transférer.

Projet de fan, non affilié à Activision.

## APK Android

`android/build.sh` construit l'APK (variables requises décrites en tête du script).
La clé de signature n'est pas dans le dépôt.
