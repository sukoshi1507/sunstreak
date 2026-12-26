# SUNSTREAK 0.5.0 · Grand Tour

[Jouer](index.html) · [Guide illustré](guide-sunstreak.html#tour) · [Carnet de développement](NOTES.md)

## Prendre le départ

Depuis **Start Game**, faire deux fois Haut, puis valider **Grand Tour**. La carte montre les huit parcours et leur record. Gauche et droite changent l’aperçu. La route se décide en conduisant. **Start Game** conserve les huit mondes dans leur ordre d’origine.

Le premier départ se fait sur Azure Coast avec la cassette. Aux trois premières sorties, les panneaux apparaissent à 500 m du portique. Le trait jaune montre la direction retenue. La position de la voiture à la ligne donne **5 secondes à gauche** ou **50 000 points à droite**. Dans la bande centrale de 70 cm, la dernière direction est conservée. Sans choix, la sortie de gauche est retenue.

| Étape | Par la gauche | Par la droite | Après l’étape |
|---|---|---|---|
| 1 | Azure Coast | Azure Coast | Premier choix |
| 2 | Redrock Canyon | Sakura Highlands | Deuxième choix et Sunset Raid |
| 3 | Frostbite Pass | Neon City | Troisième choix et Hydro Rush |
| 4 | Dino Volcano | The Abyss | Neon Raid |
| 5 | Cosmic Highway | Cosmic Highway | Record du parcours |

Les bifurcations utilisent le portique en fin de monde. Le jeu effectue une transition vers le décor choisi en conservant la vitesse dans la limite de 20 à 80 m/s. La chaussée reste commune jusqu’au portique. Un vol proposé après une bifurcation s’intercale avant l’entrée dans le monde suivant.

## Déraper et découvrir les passages

Braquer et freiner environ **0,2 seconde** au-dessus de 147 km/h. Dès que **GAS!** apparaît, relâcher le frein et accélérer dans les huit pas de simulation suivants. **SLINGSHOT** confirme une poussée de 0,8 seconde. Un choc ou une sortie de piste l’annule.

Chaque monde a un passage secret au km 6,2. Les chevrons indiquent le côté à rejoindre 320 m avant l’entrée. Le repère jaune signale une position dans les 40 % extérieurs de la demi-chaussée. Franchir la balise de ce côté fait gagner 420 m. Les véhicules sautés ne rapportent aucun point. [10_slide.js](src/10_slide.js) réinitialise ces mécanismes à la reprise de l’étape.

La lumière suit la distance dans chaque étape. Le jour laisse place au crépuscule, puis à la nuit étoilée et à l’aube. La météo reste indépendante du cycle.

## Hydro Rush

Après le troisième choix, **Race** lance le slalom et **Skip** enchaîne directement sur la quatrième étape. Guider le hors-bord entre les fanions. Chaque porte rapporte 1 000 points et chaque paire une seconde. Trois chocs ou trente secondes mettent fin à la manche. Les douze portes valent au total **12 000 points et 6 secondes**. Le chrono routier est gelé et abandonner en pause annule les gains. [10_hydro.js](src/10_hydro.js) contient le tracé, les collisions et les sprites.

## Déboîter au bon moment

Restez dans le sillage d’une voiture du trafic en accélérant. À partir de 110 km/h environ, la jauge cyan se remplit en **0,5 s**. Dès que **PULL OUT!** s’allume, déboîtez franchement à gauche ou à droite. Vous avez **1,4 s** pour le faire avant de dépasser la voiture. La poussée dure **1,8 s** et permet d’atteindre **337 km/h**. Lever le pied, freiner, percuter un véhicule ou sortir de la route interrompt le turbo. Le rival du duel ne donne pas d’aspiration.

Dans [10_turbo.js](src/10_turbo.js), la charge suit une seule cible de 6 à 56 m devant soi, à 1,35 m de l’axe au maximum. La simulation tourne à 60 Hz. Les 30 pas de charge, 84 pas de fenêtre et 108 pas de poussée sont indépendants du nombre d’images affichées. [Le test de conduite](tools/tests/turbo.js) couvre la pause, les annulations et le retour à la vitesse normale.

## Traverser les intempéries

Deux fronts se forment puis se dissipent dans chaque monde. On rencontre successivement selon l’itinéraire des grains côtiers, du sable ou des pétales, un blizzard ou une averse, des cendres ou des courants sous-marins, puis des tempêtes ioniques. L’adhérence reste constante. La brume se lève avant les bifurcations.

[10_climate.js](src/10_climate.js) définit les deux positions de chaque front en fraction du parcours. Les particules utilisent leur propre générateur aléatoire pour préserver le trafic. [Le test météo](tools/tests/climate.js) parcourt 1 001 positions par monde et vérifie aussi la visibilité dans les tunnels et aux portiques.

## Battre les pilotes

Chaque duel commence au km 1 et finit au km 4. Le pilote local part avec 48 m d’avance, change de file et accélère deux fois. Il est possible de le traverser. La circulation ordinaire reste dangereuse. Passer la ligne en premier rapporte 25 000 points. Une égalité ne rapporte rien.

| Pilote | Monde | Temps à battre |
|---|---|---|
| Luz | Azure Coast | 47 s |
| Tex | Redrock Canyon | 45 s |
| Miki | Sakura Highlands | 44 s |
| Finn | Frostbite Pass | 44 s |
| Vex | Neon City | 43 s |
| Roxy | Dino Volcano | 43 s |
| Nemo | The Abyss | 42 s |
| Nova | Cosmic Highway | 41 s |

**Fly** lance un raid de 38 secondes maximum. Le chrono de conduite est gelé. Un vol terminé rapporte ses points et une seconde par tranche de 4 000 points, au maximum dix secondes. Vaincre le boss ajoute deux secondes. **Skip** permet de repartir directement. En pause, **Skip Bonus** abandonne les gains du vol en cours. Les records des raids joués depuis le menu Bonus restent séparés.

## Repères dans les sources

| Fichier | Responsabilité |
|---|---|
| [10_tour.js](src/10_tour.js) | Carte, choix de file, reprise en mouvement, vérification des portiques, record final |
| [10_racers.js](src/10_racers.js) | Pilotes, trajectoires, chronos et affichage de l’écart |
| [10_interlude.js](src/10_interlude.js) | Briefing, vol, reprise et versement unique de la prime |
| [10_game.js](src/10_game.js) | Les points de contrôle ordinaires restent actifs. En Grand Tour, la sortie du monde est gérée par tourStep |
| [14_main.js](src/14_main.js) | Déroulement des écrans, entrées, pause et reprise après échec |
| [11_screens.js](src/11_screens.js) et [12_display.js](src/12_display.js) | Panneaux, repères sur route et zones tactiles |

Chaque choix ajoute un bit à `G.tour.route`, gauche 0 ou droite 1. Par exemple, droite, gauche, droite donne 101 en binaire, soit l’indice 5 et la route 6 à l’écran. Le champ facultatif `tourRecords` du profil conserve le meilleur score de chaque parcours terminé aux indices 0 à 7. Les deux éditions MiSTer partagent ce profil. Les parcours en cours ne sont pas sauvegardés. Continuer après expiration du chrono restaure les points, le bilan et les victoires du début de l’étape afin d’éviter de cumuler les mêmes primes.

## Reproduire les contrôles

Depuis la racine du dépôt, reconstruire le jeu puis utiliser des profils Chromium temporaires.

```bash
node build.mjs
node tools/page.mjs @tools/tests/tour.js
T=150 node tools/page.mjs @tools/tests/tour-drive.js
node tools/page.mjs @tools/tests/racers.js
node tools/page.mjs @tools/tests/interlude.js
node tools/page.mjs @tools/tests/touch.js
node tools/page.mjs @tools/tests/guide-check.js /tmp/ss-guide 1280x850 guide-sunstreak.html
```

Le test `tour.js` raccourcit les lignes droites pour vérifier les huit branches et la séparation des records. `tour-drive.js` parcourt les cinq étapes sans déplacer artificiellement la voiture ni ajuster le chrono. Le pilote automatique ne permet pas de juger la difficulté pour un joueur humain.

Sur le port Pinedra, `tools/bundle.mjs` adapte les commandes et réutilise les décors des raids en mémoire. Le scénario `tools/tests/tour-live.js` est destiné au banc temporaire `tools/live.sh` lorsque le MiSTer partagé est libre. Les tests de portage et les chemins de restauration sont consignés dans les notes du port.
