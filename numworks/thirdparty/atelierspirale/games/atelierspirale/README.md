# Atelier Spirale

Triez les anneaux colorés d’un atelier en pseudo-3D. Prenez l’anneau du haut et reposez-le sur une vis vide ou sur une pile de la même couleur. À la fin, chaque vis est pleine d’une seule couleur ou vide. Cinq séries de difficulté proposent 25 niveaux. Une solution vérifiée donne à chacun une cible de coups.

![Un atelier de difficulté Diamant](docs/screenshots/diamant.png)

| Touche | Action |
| --- | --- |
| Flèches | Choisir le niveau ou une vis |
| OK | Confirmer, prendre ou transférer l’anneau |
| EXE | Voir les règles au menu, annuler un coup ou rejouer le niveau |
| Boîte à outils | Afficher le prochain déplacement du parcours guidé |
| Retour | Ouvrir les règles, mettre en pause ou reprendre |
| Home | Quitter |

Les numéros gravés aident à distinguer les couleurs. L’aide fonctionne tant que vous suivez la solution connue. Vous pouvez annuler les derniers coups pour la retrouver. Les niveaux ouverts et les records de coups sont sauvegardés.

## Build et tests

Avec GCC hôte, ARM GNU GCC, Python avec Pillow et NumPy, Node, npm et GNU Make, lancer `npm ci` puis `make assets test build check size`. Le moteur C vérifie les 25 solutions et rejoue leurs mouvements inverses. Les tests parcourent aussi les menus, les aides, l’annulation et la sauvegarde. Le fichier installable est `build/atelierspirale.nwa`. `make build-lite check-lite` produit `build/atelierspirale-lite.nwa`, qui conserve la progression pendant la session.

Envoyer le NWA depuis la page Apps de NumWorks. Les modèles N0110, N0115 et N0120 restent à essayer sur calculatrice.

Le code de plateforme et les outils d’art viennent du template NumGames. Crédits à NumGames et à Mason Chen pour les composants NumPlay réutilisés sous [GPL v3](../gpl-sources/GPL-3.0.txt). Les niveaux et graphismes ont été créés pour Atelier Spirale.
