// node tools/page.mjs @tools/tests/guide.js /tmp/ss-guide/
// node tools/guide.mjs /tmp/ss-guide
import fs from 'node:fs';
import path from 'node:path';
const shots=process.argv[2];
const data=fs.readFileSync('src/10_arcade.js','utf8');
const thresholds=JSON.parse(data.match(/const medalGoals = (\[.*?\]);/s)[1]);
const pages=[
 ['tape','Prise en main','Départ','La main du pilote glisse la cassette Azure Breeze dans l’autoradio.',
  'Lancez <b>Start Game</b> sur Azure Coast pour voir la cassette. Maintenez l’accélérateur pendant le décompte pour partir en mouvement au feu vert.',
  'Pour passer la cassette, appuyez sur <b>A</b> ou <b>Entrée</b>, ou touchez le coin supérieur droit. Le feu vert arrive au même instant et le chrono ne démarre qu’au départ.'],
 ['coast','Campagne','8 mondes · 24 secteurs','Route côtière d’Azure Coast avec palmiers et mer.',
  'Franchissez chaque point de contrôle avant la fin du chrono. Le temps restant se reporte sur le secteur suivant. Sur le menu de départ, gauche et droite permettent de reprendre dans un monde déjà atteint.',
  'En démarrant directement dans Frostbite Pass, le quatrième monde, vous disposez de 82 secondes au premier secteur. Gardez une marge pour les virages sur la glace.'],
 ['tour','Grand Tour','0.4 · 5 étapes · 8 itinéraires','Carte de la sixième route, par Sakura, Frostbite et les Abysses.',
  'Depuis <b>Start Game</b>, appuyez deux fois sur Haut et validez. Les flèches permettent de consulter les huit itinéraires et leurs records. Validez pour partir sur Azure Coast.',
  'Le tracé jaune est un aperçu. C’est en conduisant que vous choisissez vos trois bifurcations. Tous les chemins se rejoignent sur Cosmic Highway. Le classement du Grand Tour est indépendant de la campagne classique.'],
 ['fork','Bifurcations','Grand Tour · Panorama ou points','Le panneau de gauche est actif à 41 mètres de Redrock Canyon.',
  'À 500 mètres du portique, deux panneaux apparaissent. Placez la voiture du côté voulu et surveillez le trait jaune. Au franchissement, <b>gauche</b> ajoute cinq secondes et <b>droite</b> rapporte 50 000 points.',
  'Pour rejoindre le monde de glace, prenez à gauche au deuxième choix. À la première bifurcation, vous pouvez passer par Redrock Canyon ou Sakura Highlands.'],
 ['duel','Duels','Grand Tour · 3 km lancés','Luz et sa voiture jaune devancent le joueur sur Azure Coast.',
  'Un pilote vous attend au premier kilomètre de chaque étape. Son nom apparaît au-dessus de sa voiture. Le casque indique votre écart, la distance à parcourir et le temps qu’il vous reste pour gagner.',
  'Franchissez le quatrième kilomètre avant lui pour marquer <b>25 000 points</b>. Le rival peut changer de file. Il ne vous fait pas perdre le contrôle, mais attention aux autres véhicules.'],
 ['flight','Vols bonus','Grand Tour · Étapes 2 et 4','Briefing de Sunset Raid avec choix entre vol et passage direct.',
  'Choisissez <b>Fly</b> pour jouer ou <b>Skip</b> pour repartir directement. Le chrono de conduite est gelé. Sur écran tactile, touchez la moitié gauche pour voler ou la droite pour passer.',
  'Chaque tranche de 4 000 points vaut une seconde, jusqu’à dix secondes. Abattez le boss pour deux secondes de plus. Vous conservez le score du vol terminé. Passer le vol en pause annule ses gains.'],
 ['turbo','Turbo','Grand Tour · Aspiration','Le turbo est actif après un déboîtement sur Azure Coast.',
  'Gardez les gaz dans le sillage d’une voiture du trafic pendant <b>une demi-seconde</b>. Quand la jauge passe du cyan au jaune et affiche <b>Pull Out!</b>, déboîtez avant de la dépasser.',
  'Vous avez 1,4 seconde pour sortir du sillage. La poussée dure 1,8 seconde et peut vous amener à <b>337 km/h</b>. Freiner, lâcher les gaz, toucher une voiture ou quitter la piste interrompt la poussée.'],
 ['storm3','Météo','Grand Tour · Visibilité','La neige gagne la route de Frostbite Pass.',
  'Deux épisodes météo traversent chaque étape. Surveillez le pictogramme en haut à gauche et servez-vous des bandes de rive quand la visibilité baisse.',
  'De la pluie côtière aux tempêtes ioniques, les conditions évoluent avec la distance parcourue. <b>L’adhérence reste la même</b> et le chronomètre continue de tourner.'],
 ['drift','Drift','Grand Tour · Sortie de virage','La voiture glisse dans un nuage de fumée.',
  'Au-dessus de 147 km/h, freinez et braquez du même côté pendant au moins <b>0,2 seconde</b>. Attendez le signal jaune <b>GAS!</b>.',
  'Relâchez le frein et accélérez aussitôt. <b>Slingshot</b> indique une poussée de 0,8 seconde. Un choc ou une sortie de piste l’annule.'],
 ['pass','Passages secrets','Grand Tour · Deuxième secteur','Une balise indique le côté où se trouve le passage secret.',
  'Surveillez les doubles chevrons et le point d’interrogation. Ils apparaissent <b>320 m avant l’entrée</b>. Rapprochez-vous du bord indiqué jusqu’à ce que le repère devienne jaune.',
  'Restez sur la chaussée et franchissez la balise de ce côté. Vous ressortez <b>420 m plus loin</b>. Il existe un passage par monde.'],
 ['night','Jour et nuit','Grand Tour · Lumière','Le ciel nocturne au-dessus d’Azure Coast.',
  'Chaque étape passe du jour au crépuscule, puis à la nuit et à l’aube. La lumière dépend de la distance parcourue.',
  'Les deux fronts météo continuent de traverser le décor. Fiez-vous aux bandes latérales pour lire les virages dans la pénombre.'],
 ['hydro','Hydro Rush','Grand Tour · Après la troisième étape','Le hors-bord s’approche de la première porte.',
  'Choisissez <b>Race</b> au briefing. Le hors-bord accélère seul. Dirigez-le à gauche ou à droite entre les fanions. Évitez les bouées et les îlots. Trois chocs mettent fin à la course.',
  'Le chrono de conduite est gelé pendant les 30 secondes du bonus. Chaque porte vaut 1 000 points et chaque paire rapporte une seconde. Passez les douze pour gagner <b>12 000 points et 6 secondes</b>.'],
 ['sprint','Sprint','Entraînement · 4,3 km','La décapotable traverse le paysage enneigé de Frostbite Pass. Il reste 3 307 mètres.',
  'Dans <b>Sprint</b>, choisissez l’un des huit mondes avec gauche et droite, même si vous ne l’avez pas encore atteint en campagne. Entraînez-vous sur son premier secteur sans circulation ni limite de temps.',
  'Essayez <b>Frostbite Pass</b> pour apprivoiser la glace. Un record de cinq minutes ou moins enregistre votre fantôme. Au prochain essai, un écart négatif sous <b>Best</b> indique votre avance au même endroit.'],
 ['title','Accès aux bonus','Menu principal','Menu principal et ligne Bonus en bas de l’écran.',
  'Depuis <b>Start Game</b>, appuyez une fois sur <b>Haut</b> pour atteindre <b>Bonus</b>. Parcourez les cinq défis avec gauche et droite, puis validez. Au bilan, validez pour rejouer ou choisissez un autre défi.',
  'Les quatre défis à points ont chacun leur record. Sélectionnez-en un pour voir votre médaille et le prochain seuil. Les anciens scores comptent déjà.'],
 ['sunset','Sunset Raid','01 / 05 · Tir automatique','La décapotable ailée affronte une formation au coucher du soleil.',
  'Pilotez dans les quatre directions. Détruisez quatre ennemis sans prendre de coup pour passer au <b>tir triple</b>. Le centre de la voiture est vulnérable, les extrémités des ailes peuvent frôler les tirs.',
  'Laissez un projectile longer une aile puis éloignez-vous. Un passage propre rapporte <b>150 points</b> après la sortie du projectile. Le bouclier suspend ce bonus.'],
 ['neon','Neon Raid','02 / 05 · Tir automatique','Le boss Volt Manta tire en éventail sur la ville de nuit.',
  'Traversez les sept vagues puis abattez <b>Volt Manta</b> avant la fin des 38 secondes. Dès que sa barre de vie vire au rose, ses salves accélèrent.',
  'Reculez pour ouvrir les espaces entre les tirs. Un boss détruit rapporte <b>10 000 points</b>, plus une prime qui dépend du temps restant.'],
 ['convoy','Convoy Express','03 / 05 · 60 secondes','La jauge jaune indique le moment de déboîter derrière un camion.',
  'Doublez les douze camions avant le tunnel. Accélérez dans le sillage d’un camion pendant une demi-seconde. Quand <b>Pull out!</b> apparaît, déboîtez et terminez le dépassement sans contact.',
  'Un dépassement vaut <b>1 000 points</b>. Ajoutez 250 pour l’aspiration et 250 pour un passage rapproché. Les deux bonus se cumulent.'],
 ['sun','Sun Chaser','04 / 05 · 70 secondes','Portes bleue et or et repère blanc du guide au-dessus de la route.',
  'Visez les dix-huit paires de portes. Le curseur blanc montre la position de la voiture. La petite flèche jaune annonce le côté de la <b>prochaine</b> porte dorée.',
  'Une porte dorée monte le multiplicateur de ×2 à ×5. Une porte bleue rapporte 100 points sans casser la série. Rater les deux ramène le multiplicateur à ×1.'],
 ['rival','Rival','05 / 05 · Contre la montre','Le fantôme cyan devance la voiture jaune et rouge de douze mètres.',
  'Choisissez un monde dans <b>Sprint</b>, puis ouvrez <b>Rival</b> dans les bonus. Sans record, votre première course fixe le temps à battre. La barre jaune suit votre voiture et la cyan votre fantôme. Vous pouvez le traverser.',
  'À chaque tiers du parcours, un écart jaune indique le temps gagné sur ce tronçon et le rose le temps perdu. <b>Even</b> signifie égalité. Au bilan, gauche et droite changent de monde.']
];
const articles=pages.map(([id,title,tag,alt,lead,tip],i)=>{
 const img=fs.readFileSync(path.join(shots,id+'.png')).toString('base64');
 const medals=thresholds[['sunset','neon','convoy','sun'].indexOf(id)];
 return `<article id="${id}" ${i?'hidden':''}><figure><img alt="${alt}" width="640" height="360" src="data:image/png;base64,${img}"></figure>
 <section><small>${tag}</small><h2>${title}</h2><p>${lead}</p><p>${tip}</p>
 ${medals?'<div class="goals">'+medals.map((v,j)=>'<div>'+['Bronze','Argent','Or'][j]+'<strong>'+v.toLocaleString('fr-FR')+'</strong></div>').join('')+'</div>':''}</section></article>`;
}).join('\n');
const links=pages.map(([id,title],i)=>`<a href="#${id}">${title}</a>`).join('');
fs.writeFileSync('guide-sunstreak.html',`<!doctype html>
<html lang="fr"><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>SUNSTREAK · Guide de pilotage</title>
<style>
*{box-sizing:border-box}body{margin:auto;padding:30px 4vw 50px;max-width:1340px;background:#100d24;color:#fff4ec;font:17px/1.53 Arial,sans-serif}
header,footer,.switch{display:flex;align-items:center;justify-content:space-between;gap:16px;flex-wrap:wrap}
h1,h2,p{margin:0}h1{font:italic 1000 clamp(32px,5vw,68px)/1 Arial;letter-spacing:-.05em;color:#ffe66a;text-shadow:0 3px #f55670,0 6px #973671}h2{font-size:clamp(28px,3vw,42px);line-height:1.04;font-style:italic;letter-spacing:-.04em;margin:8px 0 18px}
small,.switch,b,strong,nav a,header a{font:bold 14px/1.4 monospace;text-transform:uppercase;letter-spacing:.045em}
small,b{color:#74f9ee}header a{background:#ffdf62;color:#130c29;padding:11px 17px;text-decoration:none}
nav{display:flex;flex-wrap:wrap;margin:30px 0 24px;border-block:1px solid #524568;padding:8px 0;gap:3px}
nav a{font-size:13px;color:#d4c7e9;text-decoration:none;padding:9px 10px}
nav a:hover,button:hover{background:#41305c}nav a[aria-current]{background:#ff7f9b;color:#170e2a}a:focus-visible,button:focus-visible{outline:3px solid #7af7ef;outline-offset:2px}
article:not([hidden]){display:grid;grid-template-columns:1.24fr 1fr;gap:4%;align-items:center}
figure{margin:0;box-shadow:0 5px #fc7396,0 10px #6b3579}img{display:block;width:100%;height:auto;image-rendering:pixelated}
p+p{margin-top:13px;color:#d2c7e5}.goals{display:flex;gap:12%;color:#e2af90;margin-top:18px;font:14px monospace}
.goals div:nth-child(2){color:#dde7ff}.goals div:last-child{color:#ffe66a}strong{display:block;font-size:18px}
.switch{border-top:1px solid #524568;margin:34px 0 12px;padding-top:18px}
button{color:#f9edff;border:1px solid #75618f;background:transparent;padding:7px 11px;font:bold 14px monospace;cursor:pointer}
button[aria-pressed=true]{color:#150e2a;background:#74f9ee;border-color:#74f9ee}
aside,footer{font-size:15px;color:#d4c7e9}footer{margin-top:22px;border-top:1px solid #524568;padding-top:18px}footer b{color:#ff95ae}
@media(max-width:850px){body{padding-top:24px}article:not([hidden]){grid-template-columns:1fr;gap:26px}nav{margin:24px 0 16px}nav a{font-size:12px;padding:7px 6px}header a{font-size:12px;padding:8px}figure{max-width:640px}}
@media print{body{color:black;background:white;font-size:12pt}nav,button,header a{display:none}aside p[hidden]{display:block}aside p:before{font-weight:bold}aside p:nth-child(1):before{content:"MiSTer · "}aside p:nth-child(2):before{content:"Clavier · "}aside p:nth-child(3):before{content:"Tactile · "}article[hidden],article:not([hidden]){display:block;break-inside:avoid;margin-bottom:20px}figure{float:left;width:42%;margin:0 20px 10px 0}article:after{content:'';display:block;clear:both}h1{color:black;text-shadow:none}p+p,small,b,aside,footer,strong,.goals div,footer b,.switch{color:black!important}}
</style>
<header><div><small>Guide de pilotage</small><h1>SUNSTREAK</h1></div><a href="index.html">Jouer ↗</a></header>
<nav aria-label="Chapitres">${links}</nav>
<main aria-live="polite">${articles}</main>
<div class="switch">Commandes<div><button aria-pressed="true">MiSTer</button> <button aria-pressed="false">Clavier</button> <button aria-pressed="false">Tactile</button></div></div>
<aside aria-live="polite">
<p>Dirigez avec la croix ou le stick. <b>A</b> valide, <b>A ou R</b> accélère, <b>B, X ou L</b> freine. <b>Start</b> met en pause et <b>Select</b> revient en arrière. Les entrées Sunstreak et Sunstreak HD partagent les mêmes records. Dans le <b>Jukebox</b>, utilisez gauche et droite pour écouter les dix morceaux.</p>
<p hidden>Utilisez les flèches pour conduire. <b>Entrée</b> valide, <b>P ou Échap</b> met en pause. <b>H</b> change la résolution depuis le menu, <b>C</b> bascule le filtre CRT et <b>M</b> coupe ou réactive la musique.</p>
<p hidden>Touchez le centre d’une ligne pour valider ou ses côtés pour choisir. Maintenez un côté pour tourner en accélérant, le bas au centre pour freiner. En vol, glissez verticalement pour monter ou descendre. Touchez le haut au centre pour la pause. Au bilan d’un défi, touchez en bas à gauche pour rejouer ou en bas à droite pour revenir au menu.</p>
</aside>
<footer><span><b>Progress not saved</b> ou <b>Replay not saved</b> ? Gardez le jeu ouvert. Rétablissez l’accès au stockage puis revenez au menu pour réessayer.</span></footer>
<script>
const chapters=[...document.querySelectorAll('article')], tabs=[...document.querySelectorAll('nav a')];
function select(){
 const i=Math.max(0,chapters.findIndex(c=>'#'+c.id===location.hash));
 chapters.forEach((c,n)=>{c.hidden=n!==i;if(n===i)tabs[n].setAttribute('aria-current','page');else tabs[n].removeAttribute('aria-current')});
}
tabs.forEach(t=>t.onclick=e=>{e.preventDefault();history.replaceState(null,'',t.hash);select()});
addEventListener('hashchange',select);select();
const controls=[...document.querySelectorAll('button')],help=document.querySelectorAll('aside p');
controls.forEach((b,i)=>b.onclick=()=>controls.forEach((a,n)=>{a.setAttribute('aria-pressed',String(n===i));help[n].hidden=n!==i}));
</script></html>`);
