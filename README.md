# TowerDefense (C++17 + SDL2)

Projet de tower defense "light" inspire de Infinitodes 2.

## Objectif du projet

- Jeu temps reel avec vagues d'ennemis.
- Carte chargee depuis fichiers ASCII.
- Placement/upgrade de tours avec economie.
- Types d'ennemis et de tours differencies.
- Code moderne (STL, classes, polymorphisme, smart pointers).
  
## Preview

<p align="center">
  <img src="./images/demo.png" width="800"/>
</p>

## Build

Prerequis:

- CMake >= 3.16
- compilateur C++17
- SDL2

Commandes:

```bash
cmake -S . -B build
cmake --build build -j4
```

## Lancement

```bash
./build/TowerDefense
```

## Controles

- `1..5`: selection du type de tour (Basic, Sniper, Cannon, Freezing, Antiair)
- `Fleches`: deplacement du curseur de case
- `P`: poser une tour sur la case selectionnee (mode clavier) ou upgrade si une tour existe deja
- `Espace`: pause / reprise
- `B`: entrer/sortir du mode placement
- `Clic gauche`: interaction shop, selection tour, upgrade, placement
- `Second clic gauche sur une tour selectionnee`: alterner ciblage `NEAR` / `STRONG`
- `Echap`: quitter

## Format des cartes ASCII

Les cartes sont stockees dans `cartes/Level*.txt`.

Symboles:

- `#` : mur / zone non jouable
- `.` : chemin
- `S` : depart ennemis
- `E` : arrivee/base
- `B` : case constructible

Contraintes actuelles:

- 1 seul `S`
- 1 seul `E`
- carte rectangulaire

## Architecture (resume)

- `Map` / `Tile`: chargement ASCII, grille logique, extraction de chemin.
- `Enemy` + derives: deplacement, PV, resistances, rendu.
- `Tower` + derives: ciblage, tir, ralentissement, XP, orientation.
- `Projectile`: suivi de cible via `std::weak_ptr<Enemy>`.
- `Game`: boucle principale, input, vagues, economie, rendu HUD/shop.

## Rotation des tours

- `Tower` garde un `angle_` courant en degres.
- A chaque `update()`, une tour avec cible calcule `dx = enemyX - towerX` et `dy = enemyY - towerY`.
- `std::atan2(dy, dx)` donne l'angle du vecteur vers la cible. Contrairement a `atan(dy / dx)`, `atan2` gere correctement les quatre quadrants et le cas `dx == 0`.
- L'angle cible et l'ecart sont normalises autour de `[-180, 180]` pour eviter les sauts quand la cible passe de `179 degres` a `-179 degres`.
- La rotation appliquee par frame est bornee par `rotationSpeed * deltaTime`, donc la tour pivote progressivement au lieu de s'aligner instantanement.
- Sans texture, le rendu dessine un canon oriente avec `SDL_RenderDrawLine`; sa longueur est proportionnelle a la portee de la tour. Avec une texture, `getDirectionTour()` peut etre passe a `SDL_RenderCopyEx`.

## Placement des tours

- `Game::loadLevel()` remet `towers_` a vide avec `towers_.clear()`: aucune tour n'est placee gratuitement au debut d'un niveau.
- L'argent de depart est initialise dans `Game::loadLevel()` a partir de la configuration du niveau: 40 au niveau 1, 60 a partir du niveau 2.
- Le premier placement est detecte simplement avec `towers_.empty()`: tant que le vecteur est vide, aucune tour n'a encore ete achetee et posee.
- Le message UI "Achetez et placez une tour pour commencer" est dessine avec SDL dans `renderMessagePlacementInitial()`, via un rectangle de fond et `dessinerTextePixel()`.
- Les seules creations de tours passent par `PlacementTrouSouris()` ou `PlacementTrouClavier()`, qui verifient la case constructible et retirent le cout de la tour de `money_`.

## Controles clavier SDL

- `Game::processEvents()` appelle `SDL_PollEvent()` dans une boucle pour vider la file d'evenements SDL a chaque frame.
- Les evenements clavier sont detectes avec `event.type == SDL_KEYDOWN`, puis delegues a `Game::handleInput()`.
- `handleInput()` ignore `keyEvent.repeat != 0` pour eviter qu'une touche maintenue relance plusieurs vagues ou bascule plusieurs fois la pause.
- `1..5` changent `selectedTowerType_`; le shop compare ce type a chaque entree pour surligner la tour selectionnee.
- `Espace` active/desactive `isPaused_`; pendant la pause, `update()` retourne immediatement et `renderOverlayPause()` dessine "PAUSE".

## Vagues automatiques

- `timeBetweenWaves_` vaut 5 secondes et `waveTimer_` compte le temps restant entre deux vagues.
- La premiere vague demarre sans timer initial; les vagues suivantes gardent un delai de 5 secondes.
- Une vague est terminee quand `enemiesToSpawn_ == 0` et que `enemies_` est vide: il ne reste plus d'ennemi a creer ni d'ennemi actif sur la carte.
- Quand aucune vague n'est en cours, `waveTimer_` augmente avec `deltaTime`; quand il atteint `timeBetweenWaves_`, `lancerVagueSuivante()` demarre la prochaine vague et remet le timer a zero.
- `lancerVagueSuivante()` refuse de demarrer si `waveEnCours_` est deja vrai, ce qui evite de relancer plusieurs fois la meme vague.
- `currentWave_` augmente a chaque vague; le nombre d'ennemis augmente via `ennemisParVagueIncrement_` et les PV augmentent deja de 10% par vague.
- Le HUD affiche `VAGUE X` et, entre deux vagues, le compte a rebours `PROCHAINE VAGUE DANS 3.2S`.

## Gameplay avance

- Les comportements communs des ennemis restent dans `Enemy`: PV, vitesse, etat vivant/explosion/mort, ralentissement, `isFlying_` et multiplicateur de degats recus.
- Les ennemis specialises utilisent le polymorphisme pour leur rendu (`renderAlive`) et leur constructeur pour leurs stats: Fast est rapide avec peu de PV, Strong a beaucoup de PV, Armored prend 70% des degats, Heli et Jet sont volants.
- `Enemy::subirDegats()` applique le multiplicateur de degats avant de retirer les PV. Quand un ennemi tombe a 0 PV, il passe en etat `Exploding`, puis `Dead`.
- `FreezingTower` applique `appliquerRalentissement(0.55f, 1.2f)` sur sa cible: la vitesse est reduite pendant une courte duree, puis restauree automatiquement dans `Enemy::update()`.
- Le ciblage intelligent est porte par `Tower`: `TargetingMode::Nearest` choisit l'ennemi le plus proche, `TargetingMode::Strongest` choisit celui qui a le plus de PV.
- Un clic sur une tour la selectionne; un second clic sur la meme tour alterne le mode de ciblage entre `NEAR` et `STRONG`.
- Les upgrades sont progressifs: chaque niveau augmente degats, portee et vitesse d'attaque. `Tower::getPrixUpgrade()` calcule un cout croissant selon le niveau.
- L'interface affiche le type de tour selectionne, le niveau et le mode de ciblage d'une tour selectionnee, le niveau au-dessus de chaque tour, et `NOT ENOUGH MONEY` quand l'achat ou l'upgrade est impossible.
- Les projectiles sont desactives apres impact ou si leur cible disparait; `Game::nettoyerProjectilesInactifs()` les retire proprement du vector.

## Etat des fonctionnalites

Deja implemente:

- Chargement des niveaux depuis ASCII.
- Placement seulement sur cases `Buildable`.
- 5 tours + 6 ennemis.
- Vagues, recompenses, objectifs.
- Upgrade payant des tours.
- XP des tours + paliers majeurs (4, 7, 10, ...).
- Orientation visuelle tours + ennemis.

Pistes d'amelioration:

- Equilibrage des valeurs XP/stats.
- Refactor supplementaire du rendu/HUD.
- Editeur de cartes et/ou modifiers de tours (bonus).
