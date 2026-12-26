# SUNSTREAK, notes de reprise (26/12/2026)

## État
| Version | État | Vérifié | Pas vérifié |
|---|---|---|---|
| Navigateur 320x200 | finie | 30 courses complètes au pilote automatique, 60 images/s (Chromium) | difficulté pour un humain, son à l'oreille, manette, tactile, Firefox |
| Navigateur HD 640x360 | finie, touche H ou menu RESOLUTION | tous les écrans, 60 images/s (Chromium) | course complète de 24 min |
| GBA 240x160 | finie, `gba/sunstreak.gba` | tous les mondes, crash, fin et sauvegarde dans mGBA | vraie console, son à l'oreille |
| MiSTer / Pinedra | en cours, dans un dépôt séparé | voir son dossier `~/Documents/MisterPI/doujin/sunstreak-pinedra` | |

Les 30 courses datent d'avant le réglage final des chronos (`TIME[]` dans `src/06_stages.js`), calé sur le pilote automatique.

## Où est quoi
- `src/` : le jeu, assemblé dans `index.html` par `node build.mjs`. Ne pas modifier `index.html` à la main.
- `src/10_game.js` règles, `06_stages.js` circuit, mondes et chronos, `07_render.js` rendu, `09_songs.js` musiques, `11_screens.js` écrans.
- HD : `setMode()` dans `14_main.js` change W, H, K (1.8), FOC, BW, TS et MS. Mise en page en unités 320x200 avec U(), UX(), AX().
  Horizons HD dans `05b_backdrops_hd.js`. Le 320x200 doit rester identique au pixel près.
- `gba/` : moteur C écrit pour ce jeu, sans Butano (devkitARM absent, effet de route ligne par ligne).
  Ses données viennent de la version navigateur (`make assets`, puis `make`).

## Tests
- `tools/tests/run.sh` : compare 331 images 320x200 à la référence, puis mesure la HD. `live` : vraie page sur la carte graphique.
  `save` : accepte les images actuelles, seulement après un changement visuel voulu.
- `gba/tools/pace.sh` et `gba/tools/tour.sh <dossier>` : chronos et captures GBA (compiler d'abord `gba/tools/emu.c`, voir README).

## Pièges
- `gba/tools/export.sh` remplace la ligne `let BW = 1024;` par sed : ne pas la reformuler.
- Le numéro d'un sprite (`sprCount`) sert de graine aléatoire : en créer un nouveau avant les autres change les dessins et la ROM.
- Après une modification de `src/`, vérifier que la ROM se reconstruit à l'identique si rien ne devait changer.

## Idées proposées, pas encore décidées
1. Fantôme de la meilleure course, écart à chaque checkpoint, et aspiration derrière les voitures (premier lot conseillé).
2. Difficulté Facile / Normal / Expert, à régler après un essai humain.
3. Mode à bifurcations façon Out Run, en plus du parcours droit.
4. Autoradio, garage et copilotes, album photo du chien, défi du jour.

Les règles ajoutées ici devraient passer facilement sur MiSTer (même code JavaScript). Sur GBA, il faut les réécrire en C.
