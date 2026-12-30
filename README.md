# Camo Tracker – Black Ops Cold War

Application web pour suivre la progression des camos (Multijoueur et Zombies).
Aucune dépendance, fonctionne hors ligne, installable sur téléphone et PC.

## Lancer

    python3 -m http.server 8000

puis ouvrir http://localhost:8000. Ouvrir `index.html` directement fonctionne aussi (sans le mode hors ligne).
Pour l'utiliser sur téléphone, hébergez le dépôt, par exemple avec GitHub Pages.

## Données

- Les défis et paliers sont dans `data.js` (source : PCGamesN, article de novembre 2020 ; ils ont pu changer depuis).
- Seules les armes de base sont incluses ; les armes DLC s'ajoutent depuis l'application.
- Les défis spécifiques aux lanceurs ne sont pas vérifiés.

La progression reste dans le navigateur : utilisez « Sauvegarder » pour la transférer.

Projet de fan, non affilié à Activision.
