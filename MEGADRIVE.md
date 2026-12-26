# SUNSTREAK sur Mega Drive

**Statut — projet en attente.** Reprendre uniquement sur demande. Aucun prototype ni essai matériel à ce stade.

## Premier objectif

Construire une ROM Mega Drive jouable d’**Azure Coast**, puis la tester sur le MiSTer avec le cœur Mega Drive. La version SD de SUNSTREAK 0.4.1 sert de référence pour la conduite et l’aspect. Le port Pinedra existant reste indépendant.

### Démonstration jouable proposée

1. Partir du premier secteur d’Azure Coast, soit 1 080 segments de 4 m jusqu’au premier checkpoint. Conserver les courbes et le relief qui donnent son rythme au tracé.
2. Afficher la décapotable de dos, le littoral, les palmiers et les bandes de rive. Garder la route lisible au sommet des côtes.
3. Proposer un départ au feu, une direction progressive, l’accélération, le freinage et le ralentissement hors piste. Commandes à essayer sur une manette trois boutons, avec la croix pour tourner, B pour accélérer, A pour freiner et Start pour la pause.
4. Ajouter quelques voitures à dépasser, une collision avec perte de vitesse, le chrono et le compteur. Au portique ou à expiration du temps, afficher le résultat et permettre de rejouer sans redémarrage.

Valider la conduite sur ce secteur avant d’étendre Azure Coast aux trois secteurs. L’intro cassette, les autres mondes, le Grand Tour, le turbo et la météo dynamique pourront attendre cette validation.

## Repères pour la reprise

- [Tracé et paramètres](src/06_stages.js), [conduite](src/10_game.js) et [projection de la route](src/07_render.js) donnent la référence SD. Relever les temps de passage et la vitesse sur un trajet reproductible.
- Étudier le [moteur C de la GBA](gba/src/main.c) pour ses calculs de conduite et [ses routines de rendu](gba/src/fast.c) pour la projection. Isoler les calculs des accès au matériel GBA.
- Piste à évaluer au démarrage du chantier — C avec SGDK, calculs en virgule fixe, décor en tuiles, défilement horizontal par ligne pour les courbes et tailles de véhicules précalculées. Tester d’abord une route dégagée, puis mesurer le coût du trafic. Prévoir un budget pour les palettes, les tuiles, les sprites par ligne et les transferts vidéo.

## Recette sur MiSTer à exécuter plus tard

1. Vérifier le démarrage et le redémarrage de la ROM dans un émulateur. Identifier précisément la ROM testée par sa version et son empreinte SHA-256.
2. Attendre que le MiSTer soit libre au menu. Vérifier le cœur Mega Drive disponible et son répertoire de jeux. Placer la ROM sous un nom distinct, sans remplacer de fichier existant ni toucher aux installations Pinedra ou aux sauvegardes.
3. Démarrer depuis le cœur Mega Drive. Noter sa version, la région et la manette. En mode 60 Hz, viser une mise à jour par rafraîchissement. Compter les images manquées dans le jeu, car la fréquence de sortie vidéo seule ne permet pas de les détecter.
4. Faire trois essais à la manette — une arrivée propre, un dépassement avec trafic dense en courbe, puis une sortie de route et une collision. Vérifier aussi pause, temps écoulé et nouvelle tentative. Surveiller les disparitions de sprites et les ruptures de chaussée.
5. Revenir au menu et consigner ici les mesures, les défauts et le ressenti de conduite. Décider ensuite si le premier secteur est prêt à être étendu.

| ROM et empreinte | Cœur et région | Parcours et durée | Images manquées | Commandes et défauts | Décision |
|---|---|---|---|---|---|
| À renseigner au premier essai | | | | | |
