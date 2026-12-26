# SUNSTREAK GBA · 0.4.1

**Archive 0.4.1** · [Version actuelle](GBA-0.5.0.md) · [Notes du projet](NOTES.md) · [Règles du Grand Tour](GRAND-TOUR.md)

Sur le MiSTer, ouvrir le cœur GBA et choisir `SUNSTREAK-041-acbc0c99.gba` dans `/media/usb0/games/GBA/`. Empreinte SHA-256 identique sur le PC et le MiSTer, `acbc0c99506344c2d432e3e95cf7a5e2aa8484c0c516fbd25dffc39042f0d4d6`.

Depuis Start Game, appuyer une fois sur Bas puis A. Gauche et droite changent l’aperçu. Appuyer sur A pour démarrer, maintenir A pour accélérer, B ou L pour freiner et Start pour la pause. La position de la voiture au portique choisit la route. Pour le turbo, se placer derrière une voiture du trafic puis déboîter sous les gaz dès que PULL OUT! apparaît. En vol, croix pour se déplacer et A maintenu pour tirer. B passe un briefing ou abandonne un vol en pause.

![Carte sur MiSTer](gba/evidence/041/map.png) ![Cassette sur MiSTer](gba/evidence/041/intro.png) ![Duel sur MiSTer](gba/evidence/041/duel.png)

## Validation du 26 décembre 2026

- **ROM jouable sur MiSTer**, cœur `GBA_20260530.rbf`. Manette virtuelle temporaire, navigation, cassette, accélération, météo, duel et [pause](gba/evidence/041/pause.png) vérifiés par captures.
- **ROM de diagnostic séparée sur MiSTer**. Deux parcours accélérés, tout à gauche puis tout à droite. Les huit mondes ont été visités. Deux turbos au maximum, dix pics météo et deux résultats de vol. Le parcours de droite passe un vol et abandonne l’autre en pause. Le [compteur interne](gba/evidence/041/diagnostic.png) indique 4 208 images calculées et un rafraîchissement manqué. Ce scénario saute des portions de route. Il ne garantit pas une cadence constante sur une partie entière. La ROM de diagnostic et les lanceurs temporaires ont été retirés. Console rendue au menu.
- **mGBA**. [24 secteurs classiques](gba/evidence/041/pace-final.log), [huit itinéraires accélérés et contrôles SRAM](gba/evidence/041/verify.log). Un premier essai continu au pilote automatique a expiré dans Neon City. Le [second](gba/evidence/041/continuous2.log), avec reprise dès le bilan du vol, termine les cinq étapes en 6 109 981 points avec deux victoires et cinq turbos. Quelques ralentissements détectés dans The Abyss.
- **Limites**. Le diagnostic relit les deux records en SRAM pendant la session. Leur persistance après rechargement du cœur MiSTer reste à vérifier, ainsi que l’écoute, une manette physique et une vraie GBA. Ne pas écraser une sauvegarde personnelle pour cet essai.

![Turbo](gba/evidence/041/turbo.png) ![Choix de route](gba/evidence/041/fork.png) ![Neon City](gba/evidence/041/neon.png) ![Cosmic Highway](gba/evidence/041/cosmic.png) ![Bilan matériel](gba/evidence/041/diagnostic.png)

## Référence classique

La ROM classique conservée localement dans `gba/backups/classic/` comprend les huit mondes, la musique allongée de Redrock Canyon et les temps révisés de Frostbite Pass (78, 78 et 80 s). Son empreinte SHA-256 de référence est `6bb62721af137380af8da784bb844519e90b8e84fcf0a556cef1817b07e47317`.

La cible est le [Grand Tour 0.4.1](GRAND-TOUR.md) en 240 × 160, avec le départ cassette et les nouveautés de conduite. Conserver **Start Game**, les réglages, les scores et la progression classique. Les modes indépendants Sprint, fantômes et défis du menu Bonus restent un chantier distinct. Les deux vols intégrés sont inclus.

## Adaptations GBA

| Lot | À adapter dans le moteur C | Critère de validation |
|---|---|---|
| 1. Départ | [Azure Breeze](INTRO-SUNSTREAK.md) en quelques plans pendant les quatre secondes du départ sur Azure Coast. A maintenu pour accélérer, nouvel appui pour passer à la grille. | Même instant de départ avec ou sans animation. Départ classique toujours accessible. |
| 2. Grand Tour | Ajouter la carte, les cinq étapes et les trois choix de file. Réutiliser les secteurs existants. | Huit itinéraires possibles. Au passage du portique, gauche ajoute 5 s, droite 50 000 points. Une seule prime par choix et un record par itinéraire. |
| 3. Duels | Un pilote local par monde, départ 48 m devant, duel du km 1 au km 4. | Victoire stricte à 25 000 points. Le rival est traversable et ne charge pas le turbo. |
| 4. Vols | Sunset Raid après l’étape 2 et Neon Raid après la 4. Proposer Fly ou Skip. Geler le chrono routier. | 38 s maximum par vol. Créditer une seule fois les points et 1 s par tranche de 4 000 points, plafond de 10 s, plus 2 s pour le boss. Abandon en pause sans gains. |
| 5. Aspiration | Suivre sous les gaz une même voiture du trafic à partir de 30 m/s, entre 6 et moins de 56 m, décalage maximal de 1,35 m. Déboîter avant de dépasser. | À 60 pas/s, 30 pas de charge, 84 pour déboîter et 108 de poussée. Plafond de 92 m/s internes, soit 337 km/h au compteur du jeu. Frein, lever de pied, contact ou sortie de route annulent la poussée. |
| 6. Météo | Deux fronts par monde aux positions de [10_climate.js](src/10_climate.js). Adapter la palette du ciel et la densité des particules. | À distance égale, même météo. Trafic, adhérence et chrono inchangés. Pas de voile dans les tunnels ni sur les panneaux de choix. |

### Points sensibles du port

- [main.c](gba/src/main.c) gère les états, les portiques, le trafic, la météo et la SRAM. Séparer le numéro d’étape du Grand Tour de l’indice du monde. Lors d’une reprise, restaurer le choix de route et remettre à zéro la charge du turbo. Identifier la voiture suivie même si le tableau de trafic est réorganisé.
- Garder la simulation indépendante des images dessinées. Surveiller la charge et les compteurs d’objets et de tuiles dans les scènes denses. En cas de surcharge, réduire d’abord les particules. Garder lisibles la route, le chrono, la jauge et les flèches du portique.
- Conserver le bloc SRAM classique identifié par `0x53554E31`. Prévoir une extension versionnée pour les huit records. Vérifier la place disponible avant écriture. Si l’extension est absente ou invalide, réinitialiser uniquement les nouveaux records. Utiliser des copies pour les essais de migration.

## Reproduire les contrôles sur PC

1. Travailler dans une copie isolée avec la ROM et la sauvegarde originales à l’abri. Suivre la [procédure GBA](README.md#game-boy-advance-gbasunstreakgba). L’export des ressources reconstruit aussi la page du navigateur. Les règles JavaScript doivent être adaptées en C.
2. Rejouer les 24 secteurs classiques avec [pace.sh](gba/tools/pace.sh) et examiner les captures de [tour.sh](gba/tools/tour.sh). Malgré son nom, ce dernier parcourt les décors et ne valide pas les embranchements.
3. Étendre le [banc mGBA](gba/tools/emu.c) aux huit itinéraires, aux égalités, à la pause pendant la poussée, à la perte de cible et aux deux fronts par monde. Vérifier les reprises avant et après un vol, sans doubler une prime.
4. Tester une SRAM vierge, une copie de sauvegarde classique et une extension invalide. Relancer la ROM après chaque écriture et contrôler les anciennes données. Archiver la candidate, ses symboles et son empreinte avant le passage sur matériel.

Après la [compilation du banc](README.md#game-boy-advance-gbasunstreakgba), lancer depuis `gba/` la commande `python3 tools/test-tour.py`. Elle utilise une copie de la ROM, un profil synthétique et les symboles de la même compilation. Les décalages mémoire sont en octets et doivent suivre les structures C. La commande `bash tools/build-check.sh` crée uniquement le diagnostic dans `build/hardware/`. L’utiliser avec un nom de ROM et une sauvegarde distincts.

Les règles sont dans [tour.h](gba/src/tour.h), les transitions, la présentation et les raids dans [tour-ui.h](gba/src/tour-ui.h), les sprites spécifiques dans [tour-art.mjs](gba/tools/tour-art.mjs). La SRAM classique conserve ses 68 premiers octets. L’extension de 40 octets commence à l’adresse relative 256. Si son identifiant ou son contrôle échoue, seuls les records Grand Tour sont réinitialisés en mémoire.
