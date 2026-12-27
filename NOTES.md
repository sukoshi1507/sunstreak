# SUNSTREAK, notes de reprise (27/12/2026)

## 1.0.2 · navigateur et GBA · 27 décembre 2026

Seul l’en-tête de la page change, avec une seule balise `description`. Le code du jeu et la ROM GBA sont identiques à la 1.0.1. Le portage MiSTer reste en 1.0.1. Préparer les fichiers avec `python3 tools/pack-1.0.2.py`. Le script `pack-1.0.py` sert uniquement au tag v1.0.1.

## SUNSTREAK 1.0 · version 1.0.1 publiée le 26 décembre 2026

[Jouer en ligne](https://sukoshi1507.github.io/sunstreak/) · [Navigateur et GBA](https://github.com/sukoshi1507/sunstreak/releases/tag/v1.0.1) · [MiSTer SD et HD](https://github.com/sukoshi1507/sunstreak-pinedra/releases/tag/v1.0.1) · [Procédure suivie](PASSATION-1.0.md)

Le jeu est celui de la 0.5.1 testée. Le site suit `main`, donc pousser un nouvel `index.html` le met à jour. Proposition à Pinedra Collection en attente de relecture, [PR 202](https://github.com/pinedra-collection/collection/pull/202). Elle utilise un commit précis du portage et les ZIP v1.0.1, à ne pas remplacer. Le dossier local s’appelait NEWG avant cette publication.

## Performances 0.5.1

[Résultats MiSTer et notes de reprise](PERF-0.5.1.md) · [ROM GBA](gba/sunstreak.gba). Sur Dino Volcano, zéro trame manquée sur 3 600 dans le diagnostic matériel.

## État · 0.5.0

**Mega Drive — en attente.** [Fiche de reprise et protocole MiSTer](MEGADRIVE.md). Premier jalon prévu, un prototype jouable d’Azure Coast à tester sur le cœur Mega Drive. Aucun développement lancé.

**GBA 0.5.0.** [ROM archivée](gba/backups/050/sunstreak.gba) · [Guide, essais et sauvegardes](GBA-0.5.0.md). Depuis Start Game, une fois Bas puis A pour Grand Tour. Les flèches changent l’aperçu. La position au portique détermine le parcours.

[Jouer dans le navigateur](index.html) · [Grand Tour et code annoté](GRAND-TOUR.md) · [Guide illustré](guide-sunstreak.html) · [Storyboard de la cassette](INTRO-SUNSTREAK.md)

| Version | État | Vérifié | Pas vérifié |
|---|---|---|---|
| Navigateur 320x200 | jouable | campagne automatique, 331 images de référence, événements tactiles simulés sous Chromium | difficulté pour un humain, écoute, manette, téléphone réel, Firefox |
| Navigateur HD 640x360 | jouable, touche H ou menu RESOLUTION | 24 secteurs au pilote automatique sous Chromium, générique et score final | campagne complète en temps réel avec un joueur |
| GBA 240x160 | 0.5.0 classique et Grand Tour | mGBA, cœur GBA MiSTer | console GBA physique et écoute |
| MiSTer / Pinedra | 0.5.0 SD et HD installées | quatre scénarios et empreintes des deux versions | 60 i/s constantes en HD et parcours complet sur matériel |

**Périmètre GBA.** Départ cassette simplifié, huit itinéraires, duels, deux vols, Hydro Rush, turbo, drift, passages secrets, cycle lumineux et météo. Les modes indépendants Sprint, fantômes et défis du menu Bonus restent propres au navigateur et au port Pinedra.

Les 30 courses de la première série précédaient le réglage final des chronos. Les tests de campagne du 26 décembre utilisent les réglages actuels. Le bilan se trouve en fin de fichier. Pour le port, consulter `~/Documents/MisterPI/doujin/sunstreak-pinedra/NOTES.md`.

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

## Pistes initiales, avant les ajouts du 26 décembre
1. Fantôme de la meilleure course, écart à chaque checkpoint, et aspiration derrière les voitures (premier lot conseillé).
2. Difficulté Facile / Normal / Expert, à régler après un essai humain.
3. Mode à bifurcations façon Out Run, en plus du parcours droit.
4. Autoradio, garage et copilotes, album photo du chien, défi du jour.

Le fantôme de Sprint, les écarts de Rival et l’aspiration de Convoi express sont disponibles dans le navigateur et sur MiSTer. La GBA a reçu les retouches de musique et de chronos. Ses règles sont écrites en C.

## Reprise du 26/12
- Navigateur et GBA reconstruits. Mesa Runner passe à 88 mesures en boucle (165 s après 7,5 s d’intro). Frostbite Pass reçoit 78, 78 et 80 s, soit +15 s. En reprise, le bonus habituel de 4 s reste actif.
- Navigateur uniquement. Sprint solo sur le premier secteur de chacun des huit mondes, records locaux en images à 60 Hz. Test dans un profil temporaire avec `node tools/page.mjs @tools/tests/sprint.js /tmp/sprint-`.
- Référence 320x200 revue après modification du chrono (39 images du monde 4) et du menu (image 324). Ne pas réinitialiser les références pour un écart inexpliqué.
- Navigateur, Sprint. Fantôme du record par monde en 320 et HD avec écart en direct. Échantillonnage à 10 Hz pendant 5 min maximum. Les chronos se sauvegardent indépendamment des trajectoires (`sunstreak.ghost.1.*`). Test `node tools/page.mjs @tools/tests/ghost.js /tmp/ghost-`. Un tonneau franchissant la ligne termine maintenant le sprint. Le port MiSTer 0.2.0 garde les sprints sans fantôme et son jukebox, la GBA garde la campagne avec la musique et les chronos révisés.

## Arcade et Rival

La ligne BONUS se trouve au-dessus de START GAME en remontant le menu. Le choix reste disponible dès le premier lancement. Les modes ont leurs propres états et la pause conserve la simulation. Les deux raids et les deux défis sur route rangent leurs scores dans le champ optionnel arcade de la sauvegarde. Rival compare les temps Sprint en images à 60 Hz. Le premier passage établit une référence. Un chrono importé sans trajectoire reste valable, le fantôme apparaît après un nouveau record.

Le test tools/tests/arcade.js parcourt les cinq défis, la pause, les résultats et la revanche avec fantôme. Lancer avec node tools/page.mjs @tools/tests/arcade.js /tmp/arcade- . Pour la HD, préfixer le script par setMode(1). Les deux variantes ont donné les mêmes points. Sur les 331 images de régression, seul le menu principal a changé (indice 324). La référence tient compte de la septième ligne. Ces modes ne sont pas inclus dans la ROM GBA.

### Vérification des profils navigateur, 02 h 30 UTC

Le navigateur contrôle les réglages, les lignes du classement et chaque record avant utilisation. Une entrée illisible ne bloque plus le titre ni l’enregistrement d’un résultat Sprint. Le chargement seul n’écrit rien. Les champs supplémentaires du profil sont conservés. Le test `node tools/tests/profile.mjs` couvre le stockage indisponible, le JSON tronqué, les entrées partielles et la relecture. Après reconstruction, les 331 images correspondent à la référence et les cinq modes Arcade passent en Chromium 320. Ce changement est limité au navigateur. Le port 0.3.0 installé possède déjà son propre contrôle de profil dans tools/bundle.mjs.

### Commandes tactiles du navigateur, 02 h 40 UTC

Les zones du menu suivent la position réelle du canvas, même en présence de bandes. Les deux raids permettent de monter et descendre indépendamment du déplacement latéral. Une pression en haut au centre ouvre la pause. La perte de focus annule les touches maintenues. La HD sans filtre tient désormais sur une fenêtre plus petite que 640 × 360. Test des événements simulés dans Chromium via `tools/tests/touch.js`, en 420 × 880 et 1440 × 690, SD et HD avec et sans CRT. Les 331 références restent identiques. À essayer sur un véritable écran tactile. Le port 0.3.0 reste inchangé.

### Rival navigateur, 02 h 50 UTC

Le duel affiche deux barres de progression et la distance instantanée entre les voitures. Le temps intermédiaire reste la différence des temps à position égale. Si un ancien chrono n’a plus de trajectoire, l’égaler suffit à rétablir son fantôme. Le test `tools/tests/rival.js` passe en SD et HD avec une égalité à 3 490 images, y compris les états devant, derrière et arrivée du rival. Les huit mondes passent aussi `tools/tests/ghost.js`. Le port 0.3.0 reste inchangé.

### MiSTer, 03 h 03 UTC

La version 0.3.1 installée en standard et HD reprend les contrôles de profil et les améliorations de Rival du navigateur. Les deux éditions passent les huit mondes sur la machine. En conduite stabilisée sur huit fenêtres de six secondes, 60,00 i/s en standard et 59,80 i/s en HD. Le parcours prolongé de Cosmic Highway reste à 56,70 i/s en HD. Mesures détaillées et copies de retour arrière dans les notes du port sunstreak-pinedra.

### Départ cassette validé, 03 h 17 UTC

L’intro Azure Breeze est jouable depuis le menu de campagne sur Azure Coast, dans le navigateur et dans les deux éditions MiSTer 0.3.2. L’animatique séparée reste consultable. La séquence utilise les quatre secondes existantes. Entrée ou Espace, bouton de validation ou coin supérieur droit de l’écran tactile pour retrouver la grille. Les reprises aux mondes suivants, le Sprint et les cinq défis gardent leurs départs. La ROM GBA ne contient pas cette scène.

Contrôles Chromium SD et HD avec tools/tests/intro.js, tests tactiles, 331 images de régression identiques. Les deux versions MiSTer sont installées et vérifiées. Pendant la séquence seule, 59,90 et 59,96 i/s en standard, 57,28 et 58,92 en HD. La version native HD affiche le HUD d’un bloc et réutilise le fond de course pendant six pas, avec mouvement de caméra à chaque image. Voir les notes de sunstreak-pinedra pour les mesures et la restauration.

### MiSTer 0.3.3, 03 h 48 UTC

Optimisations du trafic, des textes HD, des cristaux et des anneaux. Paquets PC et MiSTer à jour. Sur la console, la version HD d’essai passe de 57,70 à 59,18 i/s sur le trajet prolongé de Cosmic Highway. Les huit mondes atteignent 59,83 en moyenne HD sur les courtes fenêtres. La liaison du paquet HD final diffère de celle du binaire de mesure. Les cinq bonus passent sur le paquet final. Voir les précisions et la restauration dans les notes du port.

### 26 décembre, 03 h 53 UTC — navigateur, en attente du port 0.3.4

Sunset Raid et Neon Raid accordent 150 points par projectile frôlé sans bouclier. Le bonus tombe quand le tir quitte les ailes, une seule fois, sauf dégât simultané. Les gains rapprochés se cumulent sous le score avec un son montant. Le bilan détaille le nombre et les points. Aucun changement de format des records. Voir src/10_bonus.js, src/10_arcade.js, README.md et tools/tests/graze.js. Index reconstruit. Chromium SD et HD validés sur graze.js et arcade.js, avec captures des résultats. Le zigzag de 34 ticks donne 8 et 5 frôlements respectivement. Les 331 empreintes de regress.js restent identiques. MiSTer laissé libre en 0.3.3. Pour la suite, peaufiner les autres défis sur navigateur avant de grouper les changements pour le port. Confirmer ultérieurement Cosmic Highway sur le binaire HD 0.3.3 installé.

### 26 décembre, 04 h 02 UTC — médailles navigateur, en attente du port 0.3.4

Les quatre défis à points ont chacun trois médailles. En sélectionnant BONUS, le bandeau indique le record, la médaille acquise et le prochain seuil. Le bilan affiche la médaille de la tentative et les points manquants. Rang dérivé des records existants sans nouveau champ. Seuils or de 38 000, 33 000, 15 000 et 6 800. Des zigzags programmés atteignent 50 800 et 48 750 dans les raids. Changements dans src/10_arcade.js, src/10_challenge.js, src/11_screens.js et README.md. Index reconstruit. Tests Chromium medals.js, arcade.js et graze.js SD/HD, captures inspectées après correction du centrage HD, profile.mjs OK et 331 empreintes identiques. MiSTer laissé libre en 0.3.3. Prochaine étape possible, confirmer Cosmic Highway sur HD installée, puis peaufiner l'anticipation des portes de Sun Chaser avant de porter le lot navigateur depuis le port réel. Aucun répertoire /tmp/ss-034 ou /tmp/ss-034-work créé à ce stade.

### 26 décembre, 04 h 13 UTC — confirmation du binaire installé et Sun Chaser

Le binaire HD 0.3.3 installé a été mesuré le 26/12 à 04 h 11 UTC. Sur Cosmic Highway, 2 977 images en 50,232 s soit 59,27 i/s, pire fenêtre de deux secondes à 56,94. Journal /tmp/ss-033-installedcosmic.log. MENU, nettoyage et fermeture SSH vérifiés. Ne pas refaire ce contrôle. Bilan ajouté aux NOTES.md du port réel.

Navigateur uniquement à ce stade, Sun Chaser dispose d'un guide de trajectoire. Les bandes suivent les limites des deux portes, la marque blanche suit la voiture, sa couleur centrale et la distance indiquent l'alignement. La flèche dorée anticipe la porte suivante. LAST sur la dernière. Le guide attend la fin de GO. Vérifications Chromium gates.js sur cinq paires en SD et HD avec captures, arcade.js validé dans les deux résolutions avant correction de l'arrondi SD et du départ du guide. Index reconstruit. Prochaine étape, préparer le port 0.3.4 depuis le port réel, avec frôlements, médailles et guide (src/10_bonus.js, 10_arcade.js, 10_challenge.js, 11_screens.js et index.html). Vérifier les profils croisés SD/HD, adapter les tests, conserver les sauvegardes. Rester attentif à la place disponible sous /tmp.

### 26 décembre, 04 h 24 UTC — 0.3.4 locale prête, essai provisoire HD réussi

Port réel et copies PC, source, cartes SD et HD actualisés, sauvegarde ../work/sunstreak-backup-0.3.3.Z375oF. Lire le haut du NOTES.md du port pour les tests. La console reste en 0.3.3. Le paquet /tmp/ss-034-pair.tar contient exactement les 4 fichiers modifiés (VERSION et data/game.js par édition), old.sha256 et new.sha256 pour 20 contrôles avant et après. Script /tmp/ss-034-remote adapté à ces quatre fichiers, rollback intégré. Le binaire identique est conservé. Prochaine étape sur console libre, scénario SD avec le jeu temporaire via tools/live.sh, comme en HD (journal /tmp/ss-034-rewards-hd.log, END_BENCH et quatre BONUS). Le scénario /tmp/ss-034-rewards.js a été conservé dans le port réel tools/tests/rewards-live.js. Ensuite installer les deux éditions si MENU et libre, vérifier les 20 empreintes deux fois. Pas besoin de reconstruire ni de resynchroniser le PC. Vérifier la libération du matériel. Aucune connexion ouverte.

### 26 décembre, 04 h 31 UTC — 0.3.4 SD et HD installées

Les deux versions ont passé le scénario rewards-live sur console avec profils temporaires. Quatre scores intermédiaires identiques et END_BENCH, retour au MENU vérifié avant installation. Moyennes incluant transitions et menus de 59,64 i/s en SD et 58,65 en HD. Les 20 empreintes sont validées avant, puis deux fois après déploiement. Sauvegarde contrôlée des 4 fichiers modifiés dans /media/fat/.ss-perf.HFHk9U/previous/pinedra. Le port et le PC sont synchronisés. Aucun changement de sauvegarde joueur. La console a ensuite été reprise par p_MVCheck. Ne pas interrompre cette session. SSH fermé. Ne pas réinstaller la 0.3.4.

Pour la suite, préparer les essais dans une copie neuve du port réel. Éviter les essais déjà faits sur les transferts SDL et conserver les couleurs. Deux axes possibles, réduire les pics lors du passage des raids au bilan et au menu, ou optimiser davantage la conduite HD via profilage de Cosmic Highway. Privilégier les vérifications PC avant tout essai matériel.

### 26 décembre, 04 h 43 UTC — candidat HD de travail, non installé

La 0.3.4 est inchangée sur le PC et le MiSTer. Nouvelle copie du port réel sous /tmp/ss-035 et données /tmp/ss-035-work. Seuls src/render.c et tools/tests/reflections.c changent. Le candidat HD traite huit pixels à la fois et ne mélange que la parité utile dans le masque de Bayer. Le rendu des reflets force aussi le canal alpha opaque comme le calcul scalaire. Le test QEMU Cortex-A9 de 38 016 lignes, bords et décalages compris, donne le résultat scalaire exact. Sur 24 vues HD de Frostbite Pass, Neon City et Cosmic Highway les couches RVB sont identiques à la 0.3.4, 1 770 valeurs alpha de reflets sont corrigées à 255. Voir /tmp/ss-035-arm.sh, /tmp/ss-035-imgtest.sh. Seul le binaire /tmp/ss-035-work/sunstreak-obj-hd/reflectionopaque est à évaluer, compilé avec le même ordre de liaison que les paquets. VERSION encore à 0.3.4.

MiSTer occupé par p_MVCheck à 04 h 41, aucune intervention, connexion fermée. Lorsqu'il est libre, essayer le candidat HD temporaire avec tools/live.sh et tools/tests/cosmic-live.js (comparaison avec 59,27 i/s, 14,82 ms, pire fenêtre 56,94). Vérifier retour MENU. Ne pas déployer sur la base de la seule validation des pixels. En cas de disponibilité limitée, poursuivre le travail local.

### 26 décembre, 04 h 52 UTC — transitions des défis, travail isolé

La console était encore occupée par p_MVCheck à 04 h 49. Session respectée, connexion fermée. Aucun déploiement. Dans /tmp/ss-035, src/main.c étend les traits des grands titres en intervalles et prépare leur palette une seule fois. tools/bundle.mjs construit les deux décors des raids au démarrage (environ 2 Mio supplémentaires en HD), puis les réutilise. Vérification avec /tmp/ss-035-letters.sh et /tmp/ss-035-launch.sh, 90 images de texte et 18 transitions identiques par résolution. Sur PC HD, création de 90 titres sans cache passée de 81 à 22 ms et premier affichage du raid de 2,51 à 0,45 ms lors d'une mesure. Ces gains PC restent à vérifier sur la console. Profils croisés, cinq bonus, intro et Rival validés sur PC SD/HD, huit mondes et Sprint sous QEMU HD. Nouveaux tests dans tools/tests/lettering.js, launch.js et reflections.c.

Pour la suite, tester sur machine libre le binaire HD combiné /tmp/ss-035-work/sunstreak-obj-hd/lettersreflection avec SS_GAME=/tmp/ss-035-work/sunstreak-pc-hd/game.js, tools/live.sh et scénario cosmic-live.js ou rewards-live.js. Ce candidat contient aussi les reflets validés sous QEMU. Compiler avec /tmp/ss-035-armletters.sh depuis /tmp/ss-035 si nécessaire. Toujours VERSION 0.3.4 locale et console, aucun remplacement à ce stade. Si la machine reste occupée, approfondir la résistance des sauvegardes aux erreurs d'écriture (nat.save et store.save restent silencieux côté joueur en cas d'échec).

### 26 décembre, 05 h 03 UTC — essai HD et reprise des sauvegardes

MiSTer libre à 04 h 59. Candidat temporaire lettersreflection testé avec le jeu navigateur avant reprise des sauvegardes. Cosmic Highway, 2 984 images en 50,216 s soit 59,42 i/s contre 59,27 sur le binaire installé. Temps moyen de 14,67 contre 14,82 ms, mais pire fenêtre de 56,08 contre 56,94. Écart faible sur un seul passage. Journal /tmp/ss-035-combined.log. END_BENCH, retour MENU, nettoyage et fermeture SSH vérifiés. Toujours 0.3.4 installée.

Le navigateur et la copie de travail /tmp/ss-035 gèrent désormais les écritures échouées. Messages PROGRESS NOT SAVED et REPLAY NOT SAVED. Record et fantôme restent jouables en mémoire. Aucun remplacement du fantôme précédent si le profil n'a pas pu être écrit. Nouvelle tentative au retour au titre ou à la sauvegarde suivante. Changements navigateur src/10_game.js, 10_ghost.js, 11_screens.js et 14_main.js, index reconstruit, README. Tests profile.mjs, recovery.js et ghost.js SD/HD, captures inspectées et 331 empreintes identiques.

Dans /tmp/ss-035, src/main.c signale l'échec de nat.save à tools/bundle.mjs. Test tools/test-recovery.sh avec écritures bloquées et relecture des fichiers, arcade et profils croisés SD/HD réussis. Binaire temporaire /tmp/ss-035-work/sunstreak-obj-hd/safertrial à utiliser avec /tmp/ss-035-work/sunstreak-pc-hd/game.js. QEMU HD smoke.js et profil temporaire vérifié, 38 016 lignes de reflets toujours exactes. Prochaine étape sur console libre, comparer ce candidat sur rewards-live.js aux 58,65 i/s de la 0.3.4. Garder du temps libre entre essais. Le port réel reste à 0.3.4. Pour préparer la 0.3.5, partir de /tmp/ss-035 issu du port réel, avec /tmp/ss-035-work/sunstreak-src déjà synchronisé, diff des fichiers à contrôler. Les anciens helpers de test 0.3.5 avec lettersreflection ne sont plus adaptés au nouveau bundle car nat.save doit retourner un booléen.

### 26 décembre, 05 h 11 UTC — 0.3.5 locale prête, console en 0.3.4

MiSTer occupé par p_MVCheck à 05 h 09. Connexion fermée sans intervention. Le port réel, les paquets PC et ARM et la copie des sources navigateur sont à jour, sauvegarde locale ../work/sunstreak-backup-0.3.4.T9R677. Tests PC et QEMU SD/HD, font, traffic, intro, pad, Sprint, progression, Rival, arcade, reprise des écritures et relecture des profils croisés réussis. Les deux cartes locales correspondent aux 20 empreintes. Le nouveau contrôle de lecture des 4 scores temporaires dans tools/tests/rewards-live.js est vérifié sur PC.

Sur console libre, essayer les deux paquets finaux 0.3.5 via tools/live.sh, avec binaire temporaire et SS_GAME depuis /tmp/ss-035-work/sunstreak-card[-hd]/pinedra/sunstreak[-hd] et SS_SCENARIO=/tmp/ss-035/tools/tests/rewards-live.js. Attendre 4 SAVED et END_BENCH. Vérifier MENU après chaque essai et laisser la console libre entre séries. Pour le déploiement, /tmp/ss-035-pair.tar prêt avec VERSION, sunstreak et data/game.js pour chaque édition et les deux listes SHA-256. Le script /tmp/ss-021-remote couvre ces six fichiers avec sauvegarde et retour arrière. Vérifier deux fois les 20 empreintes installées et aussi celles du retour arrière. Ne pas resynchroniser le PC.

### 26 décembre, 05 h 22 UTC — test HD final et chronos intermédiaires Rival

Le paquet HD final 0.3.5 a passé le test physique temporaire rewards-live.js. Les 4 SAVED sont confirmés par relecture du profil de test. END_BENCH, retour MENU et nettoyage vérifiés, SSH fermé. Journal /tmp/ss-035-final-rewards-hd.log, moyenne de 58,97 images/s sur dix fenêtres avec menus et transitions contre 58,65 sur la 0.3.4. Pic de 64,94 ms contre 113,14. Pas de garantie de 60 images/s. La SD finale reste à tester sur console libre puis déployer les 6 fichiers de /tmp/ss-035-pair.tar selon la note précédente. Ne pas refaire le test HD. PC et port réel en 0.3.5, console en 0.3.4.

Navigateur uniquement pour la suite, Rival découpe la route en trois tronçons. Annonce des temps à la qualification puis des écarts par secteur pendant le duel et au bilan. Les deux voitures utilisent la même interpolation des échantillons de 6 images, les écarts par secteur s'additionnent exactement au résultat en images. Pas de changement de format. Modifications src/10_ghost.js, src/10_sprint.js, src/10_arcade.js, README.md, index.html reconstruit. Chromium tools/tests/sectors.js et rival.js validés SD et HD avec qualification, égalité, pause, perte puis gain de temps, second monde et fantômes indépendants. Les 331 empreintes classiques restent identiques. Prévoir le port de ces changements avec la prochaine révision après 0.3.5.

### 26 décembre, 05 h 32 UTC — 0.3.5 installée et aspiration dans Convoi express

SD et HD installées sur MiSTer après essais des paquets finaux et relecture des 4 scores par version. SD à 59,84 i/s sur le scénario court avec transitions et menus, HD à 58,97. Les 20 empreintes sont vérifiées avant et deux fois après installation. Les six fichiers de secours sont vérifiés dans /media/fat/.ss-perf.DkKQdD/previous/pinedra. MENU, nettoyage et fermeture SSH vérifiés. Ne pas réinstaller cette version. Port réel et PC en 0.3.5.

Navigateur, Convoi express ajoute une jauge d'aspiration. Accélérer derrière un camion pendant 30 images puis le dépasser sans contact rapporte 250 points de plus, cumulables avec les 250 du passage rapproché. Les percussions et sorties de route annulent ce bonus. Pas de changement de vitesse. src/10_challenge.js, README.md, tools/tests/draft.js et index reconstruit. Tests Chromium draft.js et arcade.js réussis avec captures SD/HD, le bot obtient 15 500 dans les deux résolutions. À porter avec le découpage de Rival de la note précédente. Préparer la future 0.3.6 dans une copie neuve du port réel et du dossier de travail. Continuer les optimisations de conduite HD si elles sont mesurables. Conserver les changements de 0.3.5, laisser la console libre entre séries.

### 26 décembre, 05 h 44 UTC — 0.3.6 locale prête, MiSTer en 0.3.5

Rival et Convoi express portés et validés sur PC SD et HD. Test QEMU effectué sur les deux cartes. Sauvegarde locale ../work/sunstreak-backup-0.3.5.cAZ44I. Un essai temporaire de caches pour phares et palettes a donné 59,28 i/s sur le trajet prolongé Cosmic Highway, sans gain établi. Les modifications C expérimentales ont donc été écartées. La 0.3.6 garde les binaires de la 0.3.5. Après le test matériel sur console libre, MENU, nettoyage et fermeture SSH vérifiés. Ne pas relancer ce candidat.

Suite sur console libre, tester le scénario tools/tests/duel-live.js avec tools/live.sh et SS_GAME depuis /tmp/ss-036-work/sunstreak-card[-hd]/pinedra/sunstreak[-hd]/data/game.js, sans binaire de substitution. Essais SD/HD séparés et profil temporaire. Sur PC, CHARGE 30, CONVOY 1 1 1500, DUEL 1439 1 -125, END_BENCH. Vérifier MENU après chaque essai. Déploiement prévu via /tmp/ss-036-remote et /tmp/ss-036-pair.tar. Seulement quatre fichiers VERSION et data/game.js, vérifier les 20 empreintes deux fois et les quatre fichiers de secours. Le PC réel est à jour.

### 26 décembre, 05 h 53 UTC — validation HD 0.3.6 et guide

La HD finale 0.3.6 a passé duel-live.js sur le MiSTer libre à 05 h 51 UTC. CHARGE 30, CONVOY 1 1 1500 et DUEL 1439 1 -125 identiques au PC. 59,60 i/s sur les 17 fenêtres du scénario avec transitions. END_BENCH, MENU et nettoyage vérifiés, SSH fermé. Journal /tmp/ss-036-duel-hd.log. Il reste à tester la SD puis installer les 4 fichiers sur console libre selon le bilan précédent. Ne pas répéter le test HD. La version installée reste la 0.3.5.

Guide hors ligne en français guide-sunstreak.html, huit chapitres avec captures HD du jeu navigateur, sélecteur MiSTer, clavier et tactile, objectifs de médailles issus du code et lien vers index.html. Vérification des chapitres et commandes sous Chromium à 1 280 et 500 pixels de large. Génération via tools/tests/guide.js et tools/guide.mjs, instructions en tête de ce dernier. Lien ajouté au README.md. Inclure le lien absolu du guide dans le bilan final.

### 26 décembre, 06 h 01 UTC — installation 0.3.6

Le scénario duel-live.js sur MiSTer SD donne les mêmes résultats que la HD et le PC, à 59,88 i/s sur les 17 fenêtres avec transitions. Les deux éditions PC et console sont maintenant en 0.3.6. Contrôle des 20 empreintes avant installation, puis double vérification des 20 nouvelles. Les quatre fichiers remplacés ont une copie vérifiée dans /media/fat/.ss-perf.yunQGu/previous/pinedra. MENU confirmé, fichiers de test nettoyés, connexion fermée. Aucun profil joueur modifié. Ne pas réinstaller cette version. Guide local dans guide-sunstreak.html.

### 26 décembre, 06 h 06 UTC — 0.3.7 prête, correctif de fin de campagne

Le classement écartait les victoires ALL CLEAR lors de la relecture du profil. Le générique enregistre 9 pour les huit mondes terminés. Le chargeur accepte désormais 9 et rejette encore 10. Les scores déjà effacés d'un fichier ne sont pas reconstitués. Test ajouté dans tools/tests/profile.mjs, index.html reconstruit.

Nouveau tools/tests/campaign.js sur profils temporaires uniquement. Les 24 secteurs, le générique, la saisie des initiales et la relance depuis Frostbite passent dans Chromium SD et sur PC natif SD et HD. Après fermeture et réouverture des fichiers natifs, les scores AAA 20461584 et AAA 21491329 conservent le marqueur 9. Au départ direct du monde 4, le pilote automatique a 82 s et en garde respectivement 58 et 60 à la sortie avant extension. Ces résultats du pilote automatique ne prédisent pas la marge d'un joueur humain.

Console en 0.3.6. PC et cartes locales en 0.3.7. Archive /tmp/ss-037-pair.tar, manifestes ancien et nouveau dans /tmp/ss-037.QsONn1/pair et sauvegarde locale dans work/sunstreak-backup-0.3.6.Zt8esU. Les seuls changements concernent VERSION et une borne du chargeur dans data/game.js par édition. Tester et installer sur console libre après contrôle, avec sauvegarde. Aucun besoin de recompiler le binaire.

### 26 décembre, 06 h 13 UTC — 0.3.7 installée et vérifiée

Tests sur MiSTer avec profils jetables et vérification ALL_CLEAR_OK dans les deux éditions. Huit parcours de 6 s chacun après 2 s de stabilisation par monde. SD 60,01 i/s, HD 59,90 i/s (59,67 à 60,01 selon le monde). En incluant les transitions, les 31 fenêtres du journal donnent 59,96 en SD et 59,81 en HD. Ces mesures comptent les images calculées et ne garantissent pas 60 i/s constantes. Journaux /tmp/ss-037.QsONn1/steady-{sd,hd}.log.

Les 20 empreintes de la version précédente ont été contrôlées avant installation. Double vérification des 20 nouvelles et des quatre fichiers de secours dans /media/fat/.ss-perf.EZgyUm/previous/pinedra. MENU confirmé sans trace du banc, connexion fermée. Aucun profil joueur utilisé. Le test PC tools/test-campaign.sh du port vérifie le transfert des scores de victoire SD vers HD et inversement après modification du volume et relecture. Le navigateur HD termine aussi la campagne. Les 331 images de référence SD sont identiques.

### 26 décembre, 06 h 22 UTC — mesure longue sur la HD installée

Sur le MiSTer, 0.3.7 HD installée, Cosmic Highway sur 50,25 s après 2 s de préparation. 2 982 nouvelles images, soit 59,34 i/s. Minimum 57,50 i/s sur les 26 fenêtres natives de deux secondes, transfert moyen 3,01 ms. Profil temporaire, ALL_CLEAR_OK et END_BENCH, retour MENU et nettoyage confirmés. Journal /tmp/ss-037.QsONn1/cosmic-live-hd.log.

Le port fournit tools/report.mjs. Lancer node tools/report.mjs steady JOURNAL_SD JOURNAL_HD, ou remplacer steady par cosmic ou intro pour les scénarios correspondants. Le rapport utilise les images dessinées et le temps écoulé. Il rejette un test incomplet ou réalisé sur un autre monde. Vérifié sur les deux éditions, les deux anciens journaux de cassette et deux cas négatifs.

### 26 décembre, 06 h 33 UTC — essais isolés de la cassette HD

Sur le MiSTer, deux décomptes de la 0.3.7 HD installée donnent 58,49 et 58,44 i/s, moyenne 58,47. Essai temporaire 1 de tapeZoom avec duplication des lignes identiques du décor et détection des zones transparentes de la voiture, 59,16 et 59,65 soit 59,40 i/s. Les fenêtres avec transitions restent variables. Contrôle du retour MENU après chaque essai, nettoyage et fermeture de la connexion. Rien de modifié sur console.

La variante 2 tient aussi compte de la dernière ligne visible derrière chaque image de l’autoradio. Elle est prête pour une mesure temporaire. Copies dans /tmp/ss-zoom.e2qxYd, port et port2 respectivement, binaires zoom1 et zoom2, game.js associé à zoom2. Comparaison des 183 images HD identiques sur PC en rendu déterministe et contrôle sur ARM émulé par échantillonnage sur ces 183 images. Pause, passage de l’intro, retour au menu et départ validés sur PC. Les versions du port et de la console restent en 0.3.7.

### 26 décembre, 06 h 43 UTC — conclusion sur le zoom HD

Sur deux décomptes, la variante 2 du zoom HD atteint 59,35 i/s, contre 59,40 pour la première. Comparaison prolongée du premier prototype et de la 0.3.7 sur six décomptes chacun. 1 439 images en 24,178 s contre 1 437 en 24,179 s, soit 59,52 contre 59,43 i/s. La pire valeur du 95e centile sur les fenêtres de deux secondes monte de 24,0 à 26,1 ms. Le gain de deux images sur six départs est trop faible pour justifier une mise à jour. La 0.3.7 reste installée et les deux sources de production sont inchangées. MENU et nettoyage confirmés, connexion fermée.

Le dossier experiments/tape-zoom du port conserve les deux variantes sous forme de correctifs indépendants, les mesures et les scénarios. Aucun exécutable expérimental distribué.

### 26 décembre, 06 h 52 UTC — guide et contrôles de la version stable

Guide hors ligne guide-sunstreak.html complété par un neuvième chapitre illustré, Sprint dans Frostbite Pass pour travailler les virages sur glace sans trafic ni chrono éliminatoire. Précisions sur le passage de la cassette, la qualification Rival et les commandes tactiles. Version imprimable avec les neuf chapitres et les trois configurations de commandes. Tests de navigation, des images HD, du lien vers index.html et des douze seuils de médaille dans Chromium à 320, 390, 500 et 1 280 pixels de large. Test reproductible tools/tests/guide-check.js.

index.html reconstruit avec la même empreinte. Tests navigateur réussis pour le tactile, la cassette, Sprint, les fantômes, Rival et ses secteurs, les bonus, l’aspiration, les portes, les frôlements, les médailles, la restauration des sauvegardes et les 24 secteurs de campagne. Les 331 empreintes de référence correspondent. Profil et reprise après échec validés dans Node. PC natif SD et HD 0.3.7 sur profils temporaires, tests du décompte, des objets destructibles, des commandes, de la campagne, des records des huit mondes, des bonus et des reprises d’écriture. Les refus d’écriture dans le journal sont provoqués par le test. Aucune intervention sur console. Journaux /tmp/ss-final.5zrq2a.

### 26 décembre, 07 h 01 UTC — contrôle des fichiers livrés

Version 0.3.7 dans le port et les deux arborescences de carte. Les fichiers sources du jeu et index.html sont identiques dans NEWG et la copie de construction. Les deux game.js recréés à partir de NEWG dans un répertoire temporaire correspondent à ceux des cartes et du PC. Les 20 empreintes locales concordent avec celles de l’installation vérifiée. Le port conserve la liste dans checksums/0.3.7.sha256. Liens locaux du guide, du storyboard et des fichiers Markdown vérifiés. Aucun nouveau transfert, aucune publication ni commit.

## 0.5.0 · Grand Tour · 26 décembre 2026

Freiner en braquant pendant 12 pas à partir de 40 m/s, puis relâcher le frein et accélérer au signal GAS! pour une poussée de 48 pas. Une balise indique un passage secret de 420 m dans le deuxième secteur de chaque monde. Le jour, le crépuscule, la nuit et l’aube suivent la distance. Après la troisième étape, Hydro Rush propose douze portes en 30 secondes, trois vies et jusqu’à 12 000 points et six secondes. Les deux vols restent disponibles après les étapes 2 et 4. Le jeu conserve les anciens records par parcours.

Le navigateur et les deux exécutables PC ont terminé cinq étapes, trois bonus et cinq duels avec un score identique de 11 537 578. Les tests de conduite vérifient les huit itinéraires et la relecture des records entre les deux résolutions. Les 331 références visuelles classiques restent inchangées.

Mesures sur MiSTer via `tools/tests/tour-050-live.js` du port et profil temporaire. Chaque fenêtre couvre environ cinq secondes. Le scénario vérifie aussi le drift, le saut de 420 m, le temps gelé et deux portes réussies. Les quatre valeurs sont des mesures d’images nouvelles. La SD a été testée avant une modification de la boucle qui parcourt les étoiles. Le MiSTer était occupé lors de la tentative de répétition après installation. Les chiffres HD correspondent au rendu retenu.

| Scène | SD (i/s) | HD (i/s) |
|---|---:|---:|
| Hydro Rush | 60,00 | 60,00 |
| Neon City de nuit | 60,00 | 46,53 |
| Cendres de Dino Volcano | 59,20 | 58,27 |
| Tempête ionique | 60,00 | 51,92 |

Sur la même séquence HD à Neon City, le contrôle sans coloration du ciel a donné 52,09 i/s. La variante à six bandes a atteint 48,18 i/s mais a réduit la cadence des deux autres mondes. Le dégradé complet reste actif. Les fenêtres courtes ne garantissent pas 60 i/s sur une course complète.

Les 20 empreintes installées ont été relues après publication sur la carte locale. Les quatre fichiers remplacés restent disponibles dans `/media/fat/.ss-perf.nOSV25/previous`. Sauvegarde du port avant mise à jour dans `../work/sunstreak-backup-0.4.1.zbeED0`.

Voir [GBA 0.5.0](GBA-0.5.0.md) pour le protocole et les résultats du cœur GBA.

## 0.4.0 · Grand Tour · 26 décembre 2026

Installée en SD et HD sur le MiSTer à 07 h 42 UTC et synchronisée avec les deux versions PC. Depuis Start Game, deux fois Haut puis validation. La carte est un aperçu. Le choix au portique dépend de la position de la voiture. Trois choix binaires donnent huit parcours de cinq mondes. Le Grand Tour a cinq duels et deux vols facultatifs, après les étapes 2 et 4. Le championnat classique, Sprint et les cinq modes Bonus restent séparés.

La table tourRecords du profil partage les huit meilleurs scores entre les éditions SD et HD. Elle est facultative. Les tests croisés relisent les huit entrées dans l’autre résolution après un changement de volume. Sur PC et dans Chromium, le pilote automatique a parcouru les cinq étapes et les deux raids sans saut ni ajout artificiel de temps. Les huit itinéraires ont aussi été testés par franchissements simulés sur PC, dans Chromium et sous QEMU ARM. Les 331 empreintes du navigateur concordent après modification de la seule référence du menu, indice 324. Les tests classiques, les commandes tactiles simulées, la reprise après échec d’écriture et les profils temporaires passent.

Sur le MiSTer, le scénario accéléré tour-live.js a déclenché le duel de Luz, une sortie gauche, une sortie droite, Sunset Raid et la reprise à Neon City. Moyennes des 15 fenêtres avec transitions, 59,88 i/s en SD et 59,45 i/s en HD. La carte fixe est réutilisée entre les appuis. Sur la première fenêtre HD, 56,86 i/s contre 49,25 avant cette modification. Sur Cosmic Highway, la copie du ciel derrière les portions opaques de la route a été réduite, sans changer l’image sur 160 comparaisons déterministes. Essai isolé de ce rendu avec les données précédentes, 59,42 i/s sur 50,07 s, contre 59,34 lors du précédent passage. Cet écart est trop faible pour conclure à lui seul. Les 60 i/s ne sont pas garanties en permanence.

Retour arrière vérifié. Les cinq fichiers remplacés ont une copie sous /media/fat/.ss-perf.S9XgJi/previous/pinedra sur le MiSTer. Les archives locales port.tar et work.tar sont dans /home/sukoshi/Documents/MisterPI/doujin/work/sunstreak-backup-0.3.7.eEftl3. Les 20 empreintes de la version précédente ont été vérifiées avant transfert. Les 20 nouvelles ont été contrôlées deux fois, les cinq fichiers sauvegardés également. Les profils du joueur sont hors des paquets et des essais.

Vérification finale sur le binaire HD installé, sans substitution. Huit échantillons de six secondes en conduite classique après deux secondes de stabilisation par monde, 2 864 images en 48,06 s, soit 59,60 i/s. La mesure précédente de la 0.3.7 était de 59,90. Le MiSTer est revenu au menu et les fichiers temporaires ont été nettoyés. Aucun redémarrage nécessaire.

Le [plan du projet](GRAND-TOUR.md) couvre les choix, les huit pilotes et les tests. Le [guide illustré](guide-sunstreak.html#tour) contient les treize chapitres. La GBA reste sur la version antérieure avec la musique du monde 2 et les chronos du monde 4. Aucun commit ni publication.

## 0.4.1 · Aspiration et météo · 26 décembre 2026

Dans Grand Tour, rester une demi-seconde derrière la même voiture du trafic puis déboîter sous les gaz dès que PULL OUT! apparaît. La poussée dure 1,8 s. Le test atteint 337 km/h sur les deux éditions MiSTer. Les huit mondes ont chacun deux fronts météo liés à la distance. Les particules utilisent un générateur indépendant pour conserver le même trafic. L’adhérence et les règles de la campagne classique restent inchangées.

Sur MiSTer, le scénario `tools/tests/boost-live.js` du port vérifie le turbo puis mesure les images nouvelles sur 3,5 s par monde après une seconde de stabilisation dans le premier front. Moyennes pondérées de 59,99 i/s en SD et 59,72 en HD. Dino Volcano reste à surveiller. Les mesures courtes ne garantissent pas 60 i/s sur une course complète.

| Monde | SD (i/s) | HD (i/s) |
|---|---:|---:|
| Azure Coast | 59,99 | 60,04 |
| Redrock Canyon | 60,00 | 60,01 |
| Sakura Highlands | 60,00 | 59,71 |
| Frostbite Pass | 60,01 | 60,03 |
| Neon City | 60,00 | 59,92 |
| Dino Volcano | 60,00 | 58,24 |
| The Abyss | 59,92 | 60,00 |
| Cosmic Highway | 60,00 | 59,84 |

Les chiffres du compteur sont précalculés jusqu’à la vitesse maximale du turbo sur Pinedra. Sur Cosmic Highway en HD, la référence longue donnait 59,42 i/s, la variante de route 59,30 et le ciel réutilisé 59,40. Les deux essais ont été écartés. Le moteur C reste identique à la 0.4.0.

Tests PC SD et HD avec profils temporaires. Huit parcours validés, records relus dans l’autre résolution, cinq étapes continues à 12 127 238 points et quatre duels gagnés. Tests turbo et météo validés aussi sous Chromium et QEMU ARM. Les 331 références visuelles de la campagne restent inchangées.

Après installation, huit échantillons de six secondes en conduite classique ont donné 59,89 i/s en HD. Les 20 empreintes de la version 0.4.1 ont été contrôlées sur la carte. Retour à la 0.4.0 possible avec les quatre fichiers conservés dans `/media/fat/.ss-perf.sbtmv7/previous`. Sauvegarde locale du port dans `../work/sunstreak-backup-0.4.0.8s1NXD`.
