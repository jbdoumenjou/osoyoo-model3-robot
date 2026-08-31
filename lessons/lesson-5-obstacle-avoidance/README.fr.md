# Leçon 5 — Évitement d'Obstacles

**Page officielle :** <https://osoyoo.com/2020/05/22/osoyoo-model-3-v2-0-robot-car-lesson-5-obstacle-avoidance/>

## Objectif

Transformer le « sens de l'espace personnel » de la Leçon 4 en véritable navigation : le robot avance, et dès qu'un obstacle s'approche trop, il s'arrête, scanne à gauche/droite avec le capteur ultrasonique monté sur le servo, et choisit de tourner (ou de reculer) selon les directions réellement dégagées.

## Composants

Aucun nouveau matériel — cette leçon réutilise le montage de la Leçon 4 tel quel.

| Élément | Qté |
|---------|-----|
| Tout le matériel de la Leçon 4 (châssis, moteurs, HC-SR04, servo SG90, buzzer) | 1 |

## Câblage

Même câblage que la Leçon 4 — rien à ajouter ni à déplacer. Si le montage de la Leçon 4 est déjà assemblé, le laisser tel quel.

## Logiciel

- Arduino IDE 1.1.16 ou version ultérieure
- Nécessite la bibliothèque `Servo` (fournie avec l'IDE Arduino)
- Programme : `../../code/lesson5/lesson5.ino`
  - Source : <https://osoyoo.com/picture/2WD_Car_V2.0/code/lesson5.zip>

## Correspondance des broches

Identique à la Leçon 4 :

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

## Fonctionnement

Au démarrage, le servo centre le capteur (position 90°) et maintient pendant 2 secondes — **le capteur doit être orienté bien droit devant lui à ce moment-là**, même exigence qu'en Leçon 4.

La boucle principale (`auto_avoidance()`) alterne entre deux modes :

- **Avance en ligne droite** : pendant `LPT` (2) itérations de boucle, le robot avance simplement à `SPEED`.
- **Scan** (`watchsurrounding()`) : toutes les `LPT` itérations, le robot s'arrête et balaie le servo sur 5 angles fixes — centre (90°) → diagonale gauche (120°) → gauche (170°) → centre à nouveau (90°) → diagonale droite (40°) → droite (0°) — en mesurant la distance à chaque arrêt. Toute mesure inférieure à `distancelimit` (30cm, ou `sidedistancelimit` pour les deux angles latéraux) marque cette direction comme bloquée, et fait sonner le buzzer. Le résultat est encodé dans une chaîne de 5 bits (un bit par direction) décrivant lesquelles des 5 directions sont obstruées.

`auto_avoidance()` compare ensuite cette chaîne de 5 bits à une table de cas : un seul côté bloqué → accélère la roue opposée pour se faufiler (« SLIT right/left ») ; des combinaisons plutôt de face → pivote à droite ou à gauche (`go_Right()`/`go_Left()` pendant `turntime` ms) ; la plupart ou toutes les directions bloquées → recule, en biaisant vers le coin arrière le plus dégagé. Après avoir agi, le servo se recentre à 90° et le robot reprend sa marche en avant.

Par sécurité, chaque cycle prend aussi une mesure supplémentaire droit devant : si elle est inférieure à `distancelimit`, le robot recule immédiatement, et si cela se produit sur 25 cycles consécutifs, il s'arrête complètement — ce qui rattrape les obstacles que le scan périodique pourrait manquer entre deux balayages.

Les mesures de distance et l'action choisie sont affichées sur le port Série pour le débogage.

## Procédure de test

1. Téléverser `lesson5.ino`.
2. Allumer et attendre le centrage initial du servo (2 secondes) — s'assurer que le capteur pointe bien droit devant pendant cette étape. Si ce n'est pas le cas, éteindre/rallumer et refaire l'alignement.
3. Placer des obstacles devant et sur les côtés du robot dans un espace dégagé (une pièce avec des objets sur une table convient bien, selon le tutoriel officiel). Vérifier que le robot avance quand la voie est libre, s'arrête et scanne quand quelque chose est à moins de ~30cm devant lui, et tourne ou recule de manière appropriée selon le côté bloqué.

## Nos notes

<!-- Ajouter vos observations ici -->

## Ce qu'on a appris

<!-- À remplir après avoir terminé la leçon -->

## Problèmes & solutions

- **Le robot ne faisait que pivoter sur place, sans jamais avancer.** Une des deux roues (la gauche) ne tournait tout simplement pas, alors que l'autre fonctionnait normalement — symptôme classique d'une motricité asymétrique. On a écrit un petit programme de diagnostic, `../../code/diagnostics/motor_test/motor_test.ino`, qui fait tourner chaque moteur indépendamment (droit seul, puis gauche seul, puis les deux ensemble) pour repérer un côté mort ou faible d'un coup d'œil.
  - Au final, rien d'électrique : une pelote de cheveux s'était enroulée autour du mécanisme de la roue et le bloquait physiquement. Une fois retirée, la roue a retrouvé sa liberté de mouvement, sans avoir besoin de retoucher au câblage.
  - Bon réflexe à avoir avant de partir chasser un bug de câblage ou de code : vérifier d'abord que les roues tournent librement à la main. Un blocage physique — cheveux, bout de collier de serrage égaré, moutons de poussière — peut ressembler exactement à un moteur mort ou une mauvaise connexion.
