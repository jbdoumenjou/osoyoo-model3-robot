# Leçon 4 — Ne Me Touche Pas

**Page officielle :** <https://osoyoo.com/2020/05/22/osoyoo-model-3-robot-learning-kit-lesson-4-dont-touch-me/>

## Objectif

Donner au robot un « sens de l'espace personnel » : un capteur ultrasonique surveille les objets devant lui, le robot recule quand quelque chose s'approche trop près, fait sonner un buzzer en reculant, et sinon avance doucement pour garder une distance à peu près constante.

## Composants

| Élément | Qté |
|---------|-----|
| Tout le matériel des leçons précédentes | 1 |
| Capteur ultrasonique HC-SR04 | 1 |
| Servomoteur SG90 (oriente le capteur) | 1 |
| Support/fixation du capteur ultrasonique | 1 |
| Module buzzer | 1 |
| Vis et écrous M1.4×8 | selon besoin |
| Câble femelle-femelle 20 broches (15cm) | 1 |

## Câblage

1. Fixer le capteur ultrasonique sur son support, attaché au palonnier du servo.
2. Connecter le servo au port servo du Shield Moteur.
3. Connecter le VCC/GND du HC-SR04 au 5V/GND, et ses broches Trig/Echo à l'Arduino.
4. Connecter la broche signal du module buzzer à l'Arduino.
5. **Ne retirer aucun câblage de la Leçon 1** — les connexions moteur restent telles quelles.

## Logiciel

- Arduino IDE 1.1.16 ou version ultérieure
- Nécessite la bibliothèque `Servo` (fournie avec l'IDE Arduino)
- Programme : `../../code/lesson4/lesson4.ino`
  - Source : <https://osoyoo.com/picture/2WD_Car_V2.0/code/lesson4.zip>
- Variante stabilisée avec marche/arrêt télécommandé : `../../code/lesson4_stable/lesson4_stable.ino` (voir Problèmes & solutions ci-dessous) — nécessite aussi la bibliothèque **IRremote** (v4.3.1+) et le récepteur IR de la Leçon 2 câblé sur D12

## Correspondance des broches

| Composant | Broche Arduino |
|-----------|---------------|
| Signal servo | D11 |
| Buzzer | D13 |
| Echo ultrason | D2 |
| Trig ultrason | D3 |
| Moteur droit IN1 | D7 |
| Moteur droit IN2 | D8 |
| Moteur gauche IN3 | D9 |
| Moteur gauche IN4 | D10 |
| Vitesse moteur droit (ENA) | D5 |
| Vitesse moteur gauche (ENB) | D6 |
| Signal récepteur IR (`lesson4_stable.ino` uniquement) | D12 |

## Fonctionnement

Au démarrage, le servo centre le capteur ultrasonique (position 90°) et maintient pendant 2 secondes — **le capteur doit être orienté bien droit devant lui à ce moment-là**, sinon la détection d'obstacle sera décalée pour toute la session. `watch()` envoie ensuite des impulsions sur Trig et mesure la durée de l'impulsion Echo pour calculer la distance en cm (`pulseIn(...) * 0.01657`).

À chaque boucle, selon la distance mesurée `dist` comparée à `distancelimit` (8 cm) :
- `dist < 8` : trop proche — le buzzer sonne (actif à l'état bas : `LOW` = allumé) et le robot recule (`go_Back()`).
- `8 <= dist < 100` : buzzer éteint, le robot avance doucement (`go_Advance()`).
- `dist >= 100` : rien détecté dans la portée — le robot s'arrête (`stop_Stop()`).

Les mesures de distance sont affichées sur le port Série pour le débogage.

## Procédure de test

1. Téléverser `lesson4.ino`.
2. Allumer et attendre le centrage initial du servo (2 secondes) — s'assurer que le capteur pointe bien droit devant pendant cette étape.
3. Tenir une main ou un objet devant le capteur : le rapprocher à moins de ~8cm doit faire reculer le robot avec le buzzer qui sonne ; le maintenir entre 8cm et 100cm doit faire avancer doucement le robot ; l'éloigner hors de portée doit arrêter le robot.

## Nos notes

<!-- Ajouter vos observations ici -->

## Ce qu'on a appris

<!-- À remplir après avoir terminé la leçon -->

## Problèmes & solutions

- **Oscillation continue avant/arrière.** Le sketch d'origine avance dès que la distance dépasse 8cm, donc il dépasse sans cesse cette limite, recule, puis repart aussitôt en avant — un va-et-vient permanent pile à la limite.
  - Correction : `../../code/lesson4_stable/lesson4_stable.ino` remplace ça par une machine à états à 3 zones avec hystérésis :
    - `dist < 8cm` (`distanceBack`) → **RECULE** : recule, bip rapide.
    - `8–15cm` → **ARRÊTÉ** : reste immobile (atteint soit en reculant depuis moins de 8cm, soit par un obstacle qui s'approche de loin).
    - `dist > 15cm` (`distanceAdvance`) → **AVANCE** : avance doucement.
    
    Le point clé : l'état ARRÊTÉ ne repasse en AVANCE que lorsque l'obstacle a clairement dépassé les 15cm, pas dès qu'il n'est plus sous les 8cm — le robot réagit, se stabilise dans la zone neutre, et ne repart que lorsque l'obstacle s'est vraiment écarté (ou a été repoussé), au lieu d'osciller indéfiniment contre un obstacle fixe comme un mur. Même câblage et même correspondance des broches que ci-dessus, seul le programme change.
- **Pas de réaction à un obstacle qui s'approche mais encore loin.** Avec de simples seuils de distance, le robot ignore un obstacle qui se rapproche activement jusqu'à ce qu'il atteigne la limite dure des 8cm — il attend passivement plutôt que d'anticiper.
  - Correction : `lesson4_stable.ino` compare aussi chaque mesure à la précédente. Hors de la zone RECULE, si la distance a chuté de plus de 2cm depuis la dernière mesure (plus que le bruit habituel de ±1cm du HC-SR04), le robot considère que l'obstacle se rapproche et recule doucement (`SPEED_SLOW`, moitié de la vitesse normale) au lieu de garder son état courant. La limite dure des 8cm continue de déclencher un recul d'urgence à pleine vitesse comme avant.
- **Buzzer plat et monotone.** Le sketch d'origine allume/éteint simplement le buzzer — aucune variation dans le côté « urgent » du son, quelle que soit la proximité de l'objet.
  - Correction : `lesson4_stable.ino` remplace aussi ça par un bip de proximité — le rythme s'accélère à mesure que l'objet se rapproche (comme un radar de recul de voiture), silence au-delà de `distanceMax` (100cm). Le buzzer du kit étant un module actif (fréquence fixe, tout-ou-rien, piloté par `digitalWrite`), seul le *rythme* des bips peut être modulé, pas la tonalité.
- **`pulseIn` renvoie 0 quand rien n'est détecté.** `pulseIn()` renvoie 0 si l'écho n'arrive jamais (pas d'obstacle dans la portée du capteur), et `0 * 0.01657 = 0` — le code interprétait alors ça comme « objet à 0cm » et faisait reculer le robot en continu au lieu d'avancer quand rien n'est détecté.
  - Correction : dans `lesson4_stable.ino`, `watch()` utilise `pulseIn(Echo_PIN, HIGH, 30000UL)` (timeout 30ms) et traite explicitement une lecture à 0 comme « rien en portée » (`distanceMax`), pas « très proche ».
- **Pas de moyen de l'éteindre.** Le sketch d'origine se met à rouler dès la mise sous tension — gênant quand on veut juste le brancher sur l'établi.
  - Correction : `lesson4_stable.ino` intègre aussi le récepteur IR de la Leçon 2 (signal sur **D12**, même câblage qu'en Leçon 2, nécessite la bibliothèque `IRremote`) et démarre avec le comportement désactivé. Appuyer sur **OK** sur la télécommande bascule marche/arrêt — un appui sur OK pendant que c'est actif arrête immédiatement les moteurs et coupe le buzzer.
