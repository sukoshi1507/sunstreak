# SUNSTREAK 1.0 — passation pour la publication

**Terminée le 26 décembre 2026.** Les deux releases v1.0.1 sont en ligne. Ce document reste comme trace de la procédure, ne pas la relancer.

## Mission

Préparer deux commits, pousser les deux branches main et leurs tags, puis publier deux releases GitHub liées. Le propriétaire doit autoriser ces opérations externes dans ta session. Les modifications et téléchargements sont prêts sur le PC de développement. Aucun commit de publication, push, tag ou brouillon GitHub n’a été créé pendant la préparation.

**Nom public retenu par le propriétaire — SUNSTREAK 1.0.** Version technique proposée et préparée — **1.0.1**, tag commun **v1.0.1**. Le dépôt principal publie déjà une ancienne release v1.0.0 sur le commit 3805f878d5ee0271183821f2564888c8a91eac11. Contrôle effectué le 26 décembre 2026. Préserver son tag, ses notes et ses deux téléchargements. Ne jamais déplacer un tag, écraser une release ou forcer un push. Si le propriétaire exige le tag exact v1.0.0, suspendre la publication pour arbitrage.

| Dépôt GitHub | Branche | HEAD local et distant à la préparation |
|---|---|---|
| [sukoshi1507/sunstreak](https://github.com/sukoshi1507/sunstreak) | main | 6203566f21054073a103dc4e2400b57bcec198ba |
| [sukoshi1507/sunstreak-pinedra](https://github.com/sukoshi1507/sunstreak-pinedra) | main | 71311f2668c132ff3444e849a2f9a6bb64af2712 |

Le premier dépôt contient le navigateur, la GBA et les documents. Le second contient le port Pinedra SD et HD. Ne pas modifier le gameplay, reconstruire les ROM ou binaires ARM, déployer sur le MiSTer ou toucher aux profils. La Mega Drive reste hors périmètre. Les notes de release en anglais sont prêtes dans `releases/` du dépôt principal.

## 1. Reprendre le travail local

Utiliser le même shell Bash pour les blocs suivants. Les deux arbres contiennent des modifications locales indispensables. Une copie fraîche de GitHub ne les contient pas. Si ces chemins sont indisponibles, récupérer les deux arbres modifiés, les cartes et leurs manifestes avant de continuer.

```bash
set -euo pipefail
G=/home/sukoshi/Documents/5Customs/sunstreak
P=/home/sukoshi/Documents/MisterPI/doujin/sunstreak-pinedra
A=sukoshi1507/sunstreak
B=sukoshi1507/sunstreak-pinedra
T=v1.0.1
D="$G/dist/1.0.1"
gh auth status
for repo in "$G" "$P"; do
  git -C "$repo" remote get-url origin
  git -C "$repo" status -sb --untracked-files=all
  git -C "$repo" diff --check
  test "$(git -C "$repo" branch --show-current)" = main
  git -C "$repo" fetch origin main
  test "$(git -C "$repo" rev-parse HEAD)" = "$(git -C "$repo" rev-parse FETCH_HEAD)"
  test -z "$(git -C "$repo" tag -l "$T")"
  tags=$(git -C "$repo" ls-remote --tags origin "refs/tags/$T")
  test -z "$tags"
done
for r in "$A" "$B"; do gh release list -R "$r" --limit 30; done
```

Comparer les origines, HEAD et publications à la table avant de poursuivre. Si la branche a avancé ou si un tag ou brouillon existe, vérifier les écarts. En reprise partielle, contrôler le SHA et les assets existants puis reprendre uniquement les étapes manquantes. Ne pas faire de reset, de nettoyage global ou de stash automatique.

## 2. Vérifier les livrables

```bash
cd "$G"
python3 tools/pack-1.0.py "$P"
for folder in "$D/game" "$D/pinedra"; do
  (cd "$folder" && sha256sum -c SHA256SUMS)
done
check=$(mktemp -d)
for z in "$D/pinedra/"*.zip; do unzip -qn "$z" -d "$check"; done
(cd "$check" && sha256sum -c "$D/pinedra/1.0.1.sha256")
node "$P/tools/report.mjs" steady "$G/benchmarks/051/steady.log"
```

Le script requiert Python 3, Node et les dossiers `../work/sunstreak-card` et `../work/sunstreak-card-hd` situés à côté du port. Il reconstruit uniquement le HTML en zone temporaire et compare les octets. Il contrôle les SHA-256 du HTML et de la ROM, limite les archives aux 20 fichiers du manifeste et refuse de remplacer une distribution différente. Un écart exige une investigation avant publication. Les fichiers de travail et le MiSTer gardent le marquage historique 0.5.1. Dans les deux ZIP, seuls les fichiers VERSION changent pour 1.0.1.

| Fichier publié | SHA-256 de référence |
|---|---|
| sunstreak.html | `6445c26c90b4802acf1c1a10bb6a6d1953a2bb883224e8c12593d2c3e9a84d5d` |
| sunstreak.gba | `9e800e4fb60555c64a77a115883a1e1d61a86179c037f1e4b4670450e4e0acee` |

Les [mesures](PERF-0.5.1.md) documentent la référence 0.5.1. La HD atteint 59,86 i/s en moyenne sur huit fenêtres de course classique. Le Grand Tour HD varie de 59,32 à 60,00 sur quatre scènes. Ne pas promettre 60 i/s constants. Le diagnostic GBA sur MiSTer compte zéro trame manquée sur 3 600 dans Dino Volcano et sur 8 727 au total. La ROM jouable a été testée séparément. Ne pas revendiquer une validation sur console GBA physique.

## 3. Préparer et relire les deux commits

Vérifier que l’index ne contient aucun travail étranger. Relire les fichiers non suivis, notamment les journaux et captures. Exclure les sauvegardes, secrets, fichiers temporaires, archives de travail et dossiers de compilation. L’ancienne ROM 0.5.0 et ses symboles sont les témoins du test comparatif GBA. Ne jamais joindre la ROM de diagnostic à la release.

```bash
git -C "$G" diff --cached --quiet
git -C "$P" diff --cached --quiet
cd "$G"
git add -- .gitignore VERSION README.md NOTES.md PASSATION-1.0.md PERF-0.5.1.md GBA-0.5.0.md \
  tools/pack-1.0.py releases/1.0.1-{game,pinedra}.md benchmarks/051/{grand-tour.csv,hd.log,sd.log,steady.log} \
  gba/src/main.c gba/sunstreak.gba gba/tools/{build-check.sh,dino.sh,emu.c,hardware-check.h} \
  gba/backups/050/{game.sym,sunstreak.gba} gba/evidence/051/*.{log,png}
cd "$P"
git add -- VERSION README.md NOTES.md checksums/{0.5.1,1.0.1}.sha256 \
  src/{main.c,render.c,render.h} tools/bundle.mjs tools/tests/{gloss.c,sky-mask.js}
for repo in "$G" "$P"; do
  git -C "$repo" diff --cached --stat
  git -C "$repo" diff --cached --check
  git -C "$repo" status -sb
done
```

Les journaux bruts peuvent avoir des espaces finaux générés par les outils. Les normaliser avant le commit si nécessaire. Examiner les diffs et les fichiers binaires prévus avant de valider.

```bash
git -C "$G" commit -m "SUNSTREAK 1.0.1: fix Dino Volcano frame pacing on GBA and document MiSTer tests"
git -C "$P" commit -m "SUNSTREAK 1.0.1: optimize HD road reflections, daylight and weather on MiSTer"
for repo in "$G" "$P"; do
  git -C "$repo" log -1 --oneline
  git -C "$repo" tag -a "$T" -m "SUNSTREAK 1.0.1" HEAD
  git -C "$repo" push --dry-run --atomic origin HEAD:refs/heads/main "refs/tags/$T"
done
```

## 4. Pousser et publier

Effectuer les deux simulations avant le premier push réel. Les dépôts sont indépendants. Si un push échoue, conserver l’autre intact, diagnostiquer et reprendre. Respecter les protections de branche. Si une PR est imposée, attendre le merge et cibler le commit fusionné avant de publier le tag.

```bash
for repo in "$G" "$P"; do
  git -C "$repo" push --atomic origin HEAD:refs/heads/main "refs/tags/$T"
  git -C "$repo" ls-remote origin refs/heads/main "refs/tags/$T^{}"
done
```

Comparer les SHA de main et des tags résolus aux commits locaux. Créer les deux brouillons, puis vérifier les titres, le contenu des notes et les pièces jointes. Le jeu principal conserve les noms des téléchargements historiques.

```bash
gh release create "$T" -R "$B" --verify-tag --draft --title "SUNSTREAK 1.0.1 — MiSTer SD & HD" \
  --notes-file "$G/releases/1.0.1-pinedra.md" \
  "$D/pinedra/SUNSTREAK-1.0.1-MiSTer-SD.zip" "$D/pinedra/SUNSTREAK-1.0.1-MiSTer-HD.zip" \
  "$D/pinedra/1.0.1.sha256" "$D/pinedra/SHA256SUMS"
gh release create "$T" -R "$A" --verify-tag --draft --title "SUNSTREAK 1.0.1 — Browser & GBA" \
  --notes-file "$G/releases/1.0.1-game.md" \
  "$D/game/sunstreak.html" "$D/game/sunstreak.gba" "$D/game/SHA256SUMS"
for r in "$B" "$A"; do gh release view "$T" -R "$r" --json isDraft,name,tagName,assets; done
```

Publier le port puis le jeu. Télécharger les deux distributions depuis GitHub et comparer leurs empreintes aux manifestes locaux.

```bash
gh release edit "$T" -R "$B" --draft=false --latest
gh release edit "$T" -R "$A" --draft=false --latest
for folder in pinedra game; do
  r="$B"; if [[ "$folder" == game ]]; then r="$A"; fi
  gh release view "$T" -R "$r" --json url,isDraft,isPrerelease,tagName
  verify=$(mktemp -d)
  gh release download "$T" -R "$r" -D "$verify"
  cmp "$verify/SHA256SUMS" "$D/$folder/SHA256SUMS"
  (cd "$verify" && sha256sum -c "$D/$folder/SHA256SUMS")
done
```

Rendre au propriétaire les deux URL publiques, les deux SHA de commit, le tag, la liste des sept pièces jointes, le résultat de la vérification et tout écart restant. Confirmer que la publication historique v1.0.0 reste accessible.
