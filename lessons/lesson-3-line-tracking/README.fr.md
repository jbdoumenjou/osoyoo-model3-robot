# Leçon 3 — Suivi de Ligne

**Page officielle :** <https://osoyoo.com/2020/05/22/osoyoo-model-3-v2-0-robot-car-lesson-3-line-tracking/>

## Objectif

Faire suivre au robot, de façon autonome, une ligne noire (largeur 20–30mm, virages pas plus serrés que 90°) sur un sol blanc, à l'aide d'un capteur de suivi de ligne à 5 canaux.

## Composants

| Élément | Qté |
|---------|-----|
| Tout le matériel des leçons précédentes | 1 |
| Module capteur de suivi de ligne 5 canaux | 1 |
| Câble femelle-femelle 7 broches 25cm | 1 |
| Vis hexagonales M3×10, piliers cuivre M3×30+6, écrous M3 | selon besoin |
| Tournevis hexagonal | 1 |

## Câblage

1. Fixer le module capteur sous l'avant du châssis avec les vis M3×10 et les piliers en cuivre.
2. Relier GND/VCC du capteur à GND/5V du Shield Moteur.
3. Relier les 5 broches signal du capteur (IR1–IR5, de gauche à droite) aux broches Arduino **A0, A1, A2, A3, A4** via le câble 7 broches.

## Logiciel

- Arduino IDE 1.1.16 ou version ultérieure
- Pas de bibliothèque supplémentaire nécessaire — le contrôle moteur utilise `digitalWrite`/`analogWrite` classiques, comme à la Leçon 1
- Programme : `../../code/lesson3/lesson3.ino`
  - Source : <https://osoyoo.com/picture/V2.0_Model_3_Robot/code/lesson3.zip>
  - Note : le commentaire d'en-tête du fichier est copié-collé d'un tutoriel OSOYOO WiFi sans rapport — sans conséquence, le code en dessous est bien la logique de suivi de ligne.

## Correspondance des broches capteur

| Capteur (gauche → droite) | Broche Arduino |
|----------------------------|-----------------|
| IR1 | A0 |
| IR2 | A1 |
| IR3 | A2 |
| IR4 | A3 |
| IR5 | A4 |

## Fonctionnement

À chaque boucle, `read_sensor_values()` construit une chaîne de 5 caractères faite de 1 (noir détecté) et de 0 (blanc), par exemple `"10000"` signifie que seul le capteur le plus à gauche voit la ligne. `auto_tracking()` fait correspondre ce motif à une décision : virage franc à gauche/droite, correction légère de trajectoire, ou arrêt complet quand les 5 capteurs voient du noir (`"11111"`, utilisé comme ligne d'arrêt en fin de piste). Les lectures des capteurs sont affichées sur le port Série pour le débogage.

## Procédure de test

1. Préparer une piste : ruban noir (largeur 20–30mm) sur un sol blanc/clair, sans virage plus serré que 90°.
2. Téléverser `lesson3.ino`.
3. Placer la voiture avec le capteur centré sur la ligne et allumer — elle doit suivre la ligne et s'arrêter en atteignant une ligne d'arrêt entièrement noire.

## Nos notes

<!-- Ajouter vos observations ici -->

## Ce qu'on a appris

<!-- À remplir après avoir terminé la leçon -->

## Problèmes & solutions

<!-- Documenter les problèmes rencontrés et comment ils ont été résolus -->
