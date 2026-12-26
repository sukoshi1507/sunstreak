# SUNSTREAK · Face A, Azure Breeze

[Ouvrir l’animatique interactive](intro-sunstreak.html) · [Jouer à SUNSTREAK](index.html)

Le conducteur choisit son morceau en insérant la cassette. Les trois témoins de l’autoradio se retrouvent à la même place dans le cadre que les trois lampes du départ. Quand le chien et le conducteur apparaissent, on reconnaît la décapotable que l’on va piloter.

**Durée avant la prise de contrôle de la voiture — 4,00 s.** L’animatique muette couvre aussi les 1,40 s qui suivent. La version jouable intègre cette scène au décompte de la campagne sur Azure Coast. Une nouvelle pression sur Entrée, Espace ou le bouton de validation, ou un toucher en haut à droite, ramène à la grille sans avancer les feux. La musique originale du jeu continue au vert.

## Un seul mouvement de caméra

Le point de vue initial est entre les sièges, tourné vers l’avant et incliné vers l’autoradio. La caméra se redresse pour cadrer la route à travers le verre. Elle recule ensuite au-dessus des appuie-têtes, dans l’ouverture de la décapotable. En gardant le portique au centre, on évite de traverser le pare-brise dans le mauvais sens ou d’inverser la route.

| Temps et images à 60 Hz | Cadrage et animation | Son | Interface et action |
|---|---|---|---|
| 0,00–0,52 s · 0–30 | Gros plan. L’avant-bras du conducteur arrive de gauche. Son pouce redresse la cassette crème à bandes corail. Une ligne de lumière court sur le bord du boîtier. | Fondu très court du titre, moteur au ralenti, frottement de plastique. | L’étiquette A / AZURE BREEZE sert de titre. Accélérateur déjà actif. |
| 0,52–1,00 s · 31–59 | Le dernier centimètre de bande disparaît brusquement. La main libère la console. L’appareil se redresse vers les trois témoins. | Clic mécanique et attaque du morceau ensemble. La voix Ready reste à 0,90 s. | Les barres cyan réagissent au premier temps. Le numéro 01 et le nom du morceau s’allument. |
| 1,00–2,00 s · 60–119 | Le tableau de bord descend hors du champ. La côte, les palmiers et le portique apparaissent à travers le verre. Le reflet ambré s’efface. | Premier bip à 1,00 s. La musique perd son filtrage d’autoradio et prend toute sa largeur. | GET READY et première lampe. Le centre de la chaussée ne bouge pas. |
| 2,00–3,00 s · 120–179 | La caméra franchit la ligne des épaules. Le chien apparaît à droite et tourne l’oreille au bip. On découvre la poupe rouge. Le ciel passe du corail au bleu du premier secteur. | Deuxième bip. Le régime suit la pression du joueur. | 2 et deuxième lampe. Le HUD apparaît progressivement à partir de l’image 148. |
| 3,00–4,00 s · 180–239 | Vue de conduite strictement fixe. Le conducteur se penche légèrement. La voiture reste sur la ligne. | Troisième bip. Laisser de l’espace à la voix du départ. | 1 et trois lampes. Temps, score, monde, régime, rapport et vitesse à leur place définitive. |
| 4,00–5,40 s · 240–324 | La caméra est déjà celle de la course. Le portique grandit au rythme de la vitesse réelle. | Vert, bip aigu et Go sur le premier temps de la troisième mesure. Le morceau continue. | GO! La simulation prend le relais. À 5,30 s, le bandeau existant présente Azure Coast et le morceau. |

## Principes de réalisation

1. Dans `src/14_main.js`, conserver la durée de `ready`, les commandes, les bips à 1, 2 et 3 s et le passage à `race` à 4 s. Décaler seulement le premier `audio.song(st)` de la séquence spéciale. Déclencher le clic une fois au franchissement de l’instant prévu. Une pause fige la chronologie. Un retour au titre annule le lancement.
2. Pour **Azure Breeze**, le tempo du morceau du jeu est de 138 BPM. Huit temps occupent 3,47826 s. Le clic est donc placé à **4 − 8 × 60 / 138 = 0,52174 s**. L’image 31 en est la plus proche. Sur le Web, programmer le son sur l’horloge audio au début du départ. Sur le port natif, caler l’événement au prochain pas de simulation disponible. À 4 s, éviter tout second déclenchement de la musique.
3. Dans `src/11_screens.js`, dessiner d’abord la route avec le moteur existant, puis les éléments de décor et l’habitacle par couches. La main, la cassette, la façade et le volant peuvent utiliser des sprites indexés avec une animation par poses. Un masque horizontal à la hauteur de la fente fait disparaître la bande. Entre les images 80 et 178, réduire la taille apparente de la voiture et ramener son point d’ancrage à celui de `drawHero()`. Utiliser une interpolation lissée en entrée et en sortie.
4. Le soleil bas et le ciel violet proviennent de la dernière clé d’Azure Coast dans `src/06_stages.js`. Interpoler les couleurs pour la vue d’intro seulement. L’animatique relève légèrement le soleil pour qu’il reste visible derrière le portique. À l’image 180, appeler directement `drawScene(); hud(); lights(G.t)`. Conserver `CAMH = 2.35`, `CARZ = 4.75` et la focale du mode courant. Ne modifier ni la position sur la route ni l’heure du chrono.
5. Pour le MiSTer, préparer les sprites avant le premier départ. Employer les primitives natives de copie et de masquage, puis réutiliser les feux existants. L’animatique embarque des captures pour être consultable hors ligne. Ces captures ne sont pas à charger dans le port.
6. Réserver la scène complète au départ de la campagne sur Azure Coast. Les reprises, Sprints, duels et bonus conservent leur rythme. En cas d’extension aux autres mondes, afficher le vrai titre de leur morceau et conserver leur paysage. Par exemple, la cassette de Redrock Canyon porterait MESA RUNNER. À 128 BPM, le même calcul donne un clic à 0,25 s.

## Adaptation jouable

Le fichier `src/11_intro.js` dessine la main, la cassette et la console. La route est calculée en direct et le conducteur comme le chien font partie du sprite de la voiture. Ils ne disposent pas de poses supplémentaires dans ce premier montage. La révélation du tableau de bord utilise une trame de Bayer. Le synthétiseur élargit progressivement la stéréo après le clic. La pause suspend la bande pendant la scène.

Le test `tools/tests/intro.js` couvre les deux résolutions, le temps et la position avant le feu vert, l’accélération, la pause, l’annulation, le passage à la grille et les départs sans cassette. Lancer `node tools/page.mjs @tools/tests/intro.js /tmp/intro-`.

## Vérification

À l’image 180, la vue et le HUD doivent coïncider avec ceux d’un départ ordinaire. Essayer avec et sans accélération, en pause avant et après le clic, puis avec retour au titre. Au feu vert, le jeu doit produire la même vitesse et le même temps restant qu’auparavant. Sur MiSTer, mesurer les images réellement calculées et le coût de la première apparition des sprites.

Pour reconstruire la maquette à partir des ressources du jeu, depuis la racine du projet, utiliser un répertoire temporaire vide.

```bash
node build.mjs
plates=$(mktemp -d)
node tools/page.mjs @tools/intro/plates.js "$plates/"
node tools/intro/build.mjs "$plates"
```
