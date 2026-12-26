# SUNSTREAK 0.5.1 · Performances sur MiSTer

## GBA · Dino Volcano

Dans le cœur GBA, charger `/media/usb0/games/GBA/SUNSTREAK-051-9e800e4f.gba`. [ROM locale](gba/sunstreak.gba) · [Commandes et Grand Tour](GBA-0.5.0.md#jouer). La ROM 0.5.0 reste disponible séparément. Comme le nom change, le cœur peut créer une nouvelle sauvegarde. Aucun transfert de scores n’a été effectué.

SHA-256 sur les deux machines `9e800e4fb60555c64a77a115883a1e1d61a86179c037f1e4b4670450e4e0acee`.

Les cendres et les chiffres réutilisent de nombreuses petites images. Le moteur cherchait leurs tuiles dans une liste de plus en plus longue. [Le nouveau code](gba/src/main.c) indexe les images dans 128 cases remises à zéro à chaque trame. Il compare les identifiants complets en cas de collision et vérifie chaque palette avant de la réutiliser. La pose des sprites se fait en mémoire interne rapide. La densité des particules, les limites matérielles et l’ordre des transferts restent identiques.

| Contrôle | 0.5.0 | 0.5.1 |
|---|---:|---:|
| mGBA, rafraîchissements répétés pour 3 550 changements de tampon | 148 | 0 |
| mGBA, relevés de surcharge sur les secteurs 15, 16, 17 | 242 / 21 / 4 | 0 / 0 / 0 |
| MiSTer, interruptions verticales manquées sur les 3 600 pas de Dino Volcano | non mesuré | 0 |
| MiSTer, ensemble du diagnostic étendu de 8 727 pas | non mesuré | 0 |

Les deux premières lignes mesurent des choses différentes. Le test court compte les changements du tampon affiché. Le parcours continu échantillonne le compteur de charge, qui peut conserver une valeur pendant plusieurs relevés. Les quatre captures du test court sont identiques octet pour octet après le même nombre de changements de tampon. Les huit itinéraires ont passé le test des scores.

Le MiSTer a lancé la ROM jouable, puis une ROM instrumentée distincte. Cette dernière pilote les deux branches extrêmes, raccourcit les lignes droites et garde une minute continue sur Dino Volcano. Le compteur de trames manquées couvre cette séquence précise. Le diagnostic et ses raccourcis de lancement ont été retirés après le contrôle.

[Résultats et journaux](gba/evidence/051/) · [Avant](gba/evidence/051/before.log) · [Après](gba/evidence/051/after.log) · [Campagne](gba/evidence/051/continuous51.log)

![Dino Volcano sous les cendres](gba/evidence/051/post51.png)
![Résultat sur le cœur GBA](gba/evidence/051/result51.png)

### Reproduire sur PC

Depuis `gba/`, avec libmgba et les symboles de chaque compilation, utiliser deux dossiers de sortie distincts.

```sh
bash tools/dino.sh build/qa/before backups/050/sunstreak.gba backups/050/game.sym
bash tools/dino.sh build/qa/after
for f in entry ash lava exit; do cmp build/qa/before/$f.ppm build/qa/after/$f.ppm; done
python3 tools/test-tour.py
bash tools/build-check.sh
```

Le dernier script crée uniquement la ROM de diagnostic sous `build/hardware/`. La version de jeu reste dans `gba/sunstreak.gba`.

## Pinedra · SD et HD

Les deux éditions Pinedra portent le même numéro. En SD, seul le fichier VERSION change. Le code de jeu et le binaire SD sont identiques à ceux mesurés en début de session. La HD garde sa définition de 640 × 360.

Dans la version HD, les dix bandes du cycle jour/nuit sont appliquées pendant la copie du ciel, en conservant la source pour les reflets. Le tampon des teintes est réutilisé à éclairage constant. Les 66 étoiles utilisent le catalogue du jeu et sont dessinées en C. Le voile de brume ne réécrit que les pixels sélectionnés par le tramage. La route mouillée ou vitrée utilise un ton médian et un reflet à parts égales. Les grandes façades de Neon City sont échantillonnées par paires de colonnes. Ces deux simplifications modifient légèrement le détail du décor. La circulation, les particules, les commandes et les règles de course sont conservées.

Le scénario `tools/tests/tour-050-live.js` compte les nouvelles images dessinées sur 300 pas par scène avec le son et les effets actifs. Les changements forcés de monde sont en dehors des fenêtres. La moyenne de chaque fenêtre ne garantit pas 60 i/s à chaque instant.

| Grand Tour, images/s | SD | HD 0.5.0 | HD 0.5.1 |
|---|---:|---:|---:|
| Hydro Rush | 60,00 | 60,00 | 60,00 |
| Neon City de nuit | 60,00 | 46,53 | 59,37 |
| Dino Volcano sous les cendres | 60,00 | 58,27 | 59,37 |
| Cosmic Highway | 59,80 | 51,92 | 59,32 |

Sur le scénario HD complet, y compris les mises en place et les sauts artificiels entre mondes, le rapport donne 58,89 images/s en moyenne sur les fenêtres de deux secondes, avec un minimum de 52,24. Les 60 i/s constants restent à atteindre.

Contrôles annexes effectués sur PC et sous QEMU Cortex-A9. Les huit itinéraires et le partage des scores passent sur PC. La conduite continue aboutit à 11 537 578 points dans les deux résolutions. Les tests ARM smoke, daylight, tour et sky-mask passent aussi. Le test gloss couvre 11 264 combinaisons de reflet et de découpage. Les 19 captures PC comparent les optimisations de ciel à la variante qui avait déjà les simplifications de route et de façades.

Les 20 fichiers installés ont été vérifiés deux fois par SHA-256. Les quatre fichiers remplacés ont été revérifiés dans `/media/fat/.ss-perf.9War0R/previous`. Les archives locales sont dans `/home/sukoshi/Documents/MisterPI/doujin/work/sunstreak-backup-0.5.0.Vfp5Ln`. Les essais Pinedra utilisent un profil temporaire.

[Mesures détaillées](benchmarks/051/grand-tour.csv) · [Journal SD](benchmarks/051/sd.log) · [Journal HD](benchmarks/051/hd.log)

En course classique HD installée, `tools/tests/steady.js` compte 2 876 images sur 48,04 s, soit 59,86 i/s. Les huit fenêtres de six secondes donnent dans l’ordre 60,00 · 59,66 · 60,00 · 59,50 · 59,85 · 60,03 · 60,00 · 59,86 i/s. Avec les mises en place, le minimum sur deux secondes est de 57,94 i/s. Le transfert vidéo moyen prend 3,37 ms.

[Journal des huit mondes](benchmarks/051/steady.log)
