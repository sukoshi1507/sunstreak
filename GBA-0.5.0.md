# SUNSTREAK GBA · 0.5.0

[Version actuelle et mesures sur MiSTer](PERF-0.5.1.md) · [Grand Tour](GRAND-TOUR.md) · [Guide illustré](guide-sunstreak.html)

Les empreintes et le nom de fichier ci-dessous concernent la version historique 0.5.0.

Dans le cœur GBA du MiSTer, choisir `SUNSTREAK-050-8964352d.gba` dans `/media/usb0/games/GBA/`. Le fichier local et la copie MiSTer ont la même empreinte SHA-256, `8964352da7a8af1459ffdb772dba24ad740a621fd2eb8d17368ece6473db21b6`.

## Jouer

Depuis Start Game, une fois Bas puis A ouvre Grand Tour. Choisir l’aperçu avec la croix, puis A pour le départ. La position de la voiture aux trois premiers portiques choisit le parcours. A accélère, B ou L freine, Start met en pause.

- **Drift.** Braquer en freinant au-dessus de 147 km/h pendant 0,2 seconde. Au signal GAS!, lâcher le frein et accélérer aussitôt. La poussée dure 0,8 seconde.
- **Raccourci.** Dans le deuxième secteur, les doubles chevrons indiquent le bord à rejoindre. Garder la voiture sur la chaussée, à l’extérieur du couloir central. Quand le repère devient jaune, rester de ce côté jusqu’à la balise. Le passage avance de 420 m.
- **Jour et nuit.** La teinte du ciel évolue avec la distance. Dans chaque monde, on passe du jour au crépuscule puis à la nuit et à l’aube. La GBA utilise des palettes par ligne et des sprites pour la lune et les étoiles.
- **Hydro Rush.** Après la troisième étape, A lance le slalom et B permet de passer. Le hors-bord accélère seul. Diriger à gauche et à droite pour franchir les douze portes en trente secondes. Éviter les îlots et les bouées. Trois chocs terminent la manche. Chaque porte rapporte 1 000 points et chaque paire une seconde. Start puis B abandonne le bonus et ses gains. Le compteur de la course reste gelé jusqu’au bilan.

## Vérification du 26 décembre 2026

![Carte de la ROM jouable](gba/evidence/050/map.png) ![Hydro Rush sur MiSTer](gba/evidence/050/hydro.png) ![Diagnostic sur MiSTer](gba/evidence/050/diagnostic.png)

La ROM jouable a été lancée sur le cœur GBA_20260530 du MiSTer. Les commandes simulées ont permis de vérifier le menu, la carte, le départ, l’accélération et la pause. La ROM de diagnostic distincte a parcouru les branches tout à gauche puis tout à droite avec des sauts de distance. Elle a validé dix passages nocturnes, deux drifts, dix raccourcis et la première porte d’Hydro Rush. Son compteur affiche **5 127 images calculées et un rafraîchissement manqué**. Le diagnostic et ses lanceurs ont été retirés du MiSTer.

Sous mGBA, les [huit itinéraires](gba/evidence/050/routes.log) et le rechargement des records ont été testés sur des profils isolés. Le [parcours continu](gba/evidence/050/continuous.log) atteint le [bilan final](gba/evidence/050/finish.png) avec trois duels gagnés et 5 703 071 points. Des ralentissements se concentrent dans le premier secteur de Dino Volcano. Le diagnostic court ne couvre pas toutes les conditions de jeu.

Le fichier local `sunstreak.sav` est identique à sa sauvegarde 0.4.1. La nouvelle ROM MiSTer utilise un nom distinct. Les records de la copie précédente ne sont pas transférés automatiquement. La persistance après rechargement du cœur, l’écoute, la manette physique et une vraie console GBA restent à vérifier.

## Maintenance

[slide.h](gba/src/slide.h) traite les entrées, la fenêtre de reprise, la balise et les phases lumineuses. [hydro.h](gba/src/hydro.h) gère les collisions et la mer. [tour-art.mjs](gba/tools/tour-art.mjs) génère les tuiles. Les structures SRAM restent identiques à la 0.4.1.

Pour reproduire les tests, suivre la [compilation GBA](README.md#game-boy-advance-gbasunstreakgba), puis exécuter `python3 tools/test-tour.py` dans `gba/`. La commande `bash tools/build-check.sh` crée le diagnostic isolé dans `build/hardware/`. Le lancer sous un nom distinct avec une sauvegarde de test.
