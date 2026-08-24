# Leçon 2 — Télécommande Infrarouge

**Page officielle :** <https://osoyoo.com/fr/2020/05/22/osoyoo-model-3-v2-0-robot-car-lesson-2-ir-remote-controlled/>

## Objectif

Piloter la voiture robot (avant, arrière, gauche, droite, stop) avec une télécommande infrarouge, au lieu d'une séquence fixe.

## Composants

| Élément | Qté |
|---------|-----|
| Tout le matériel de la Leçon 1 | 1 |
| Module récepteur IR | 1 |
| Télécommande infrarouge | 1 |

## Câblage

Le récepteur IR se branche directement sur le connecteur 3 broches dédié du Shield Moteur V1.1/V1.2 (signal / VCC / GND) — pas besoin de câbles volants. La broche signal est reliée à la broche **D12** de l'Arduino.

## Logiciel

- Arduino IDE 1.1.16 ou version ultérieure
- Bibliothèque requise : **IRremote** (v4.3.1 ou ultérieure) — à installer via Croquis → Inclure une bibliothèque → Gérer les bibliothèques, rechercher "IRremote"
- Programme : `../../code/lesson2/lesson2.ino`
  - Source : <https://osoyoo.com/picture/2WD_Car_V2.0/code/lesson2.zip>
- Sketch de dépannage : `../../code/lesson2_irdemo/irdemo2.ino` (dans son propre dossier de sketch — l'IDE Arduino ne compile pas deux sketches ayant `setup()`/`loop()` dans le même dossier)
  - Source : <https://osoyoo.com/wp-content/uploads/samplecode/irdemo2.ino>

## Correspondance des boutons

Les codes ci-dessous sont codés en dur dans `lesson2.ino` et correspondent à la télécommande fournie avec ce kit. Si votre télécommande n'est pas détectée, voir **Dépannage**.

| Bouton | Commande | Code (décimal) |
|--------|----------|-----------------|
| ▲ | Avant | 24 |
| ▼ | Arrière | 82 |
| ◄ | Tourner à gauche | 8 |
| ► | Tourner à droite | 90 |
| OK | Stop | 28 |
| # | Petit virage à gauche | 13 |

## Procédure de test

1. S'assurer que l'interrupteur du Shield Moteur est sur **OFF** avant de téléverser.
2. Téléverser `lesson2.ino` (débrancher pile/USB comme à la Leçon 1).
3. Allumer et appuyer sur chaque bouton de la télécommande — la voiture doit bouger seulement pendant l'appui, et s'arrêter peu après le relâchement.

## Dépannage

Si les boutons ne font rien, votre télécommande envoie probablement des codes différents de ceux codés en dur ci-dessus :

1. Téléverser `irdemo2.ino` à la place.
2. Ouvrir le Moniteur Série (9600 bauds).
3. Appuyer sur chaque bouton de la télécommande et noter le code décimal affiché.
4. Remplacer les valeurs `IR_ADVANCE`, `IR_BACK`, `IR_LEFT`, `IR_RIGHT`, `IR_STOP`, `IR_turnsmallleft` dans `lesson2.ino` par les codes observés, puis re-téléverser.

## Nos notes

<!-- Ajouter vos observations ici -->

## Ce qu'on a appris

<!-- À remplir après avoir terminé la leçon -->

## Problèmes & solutions

<!-- Documenter les problèmes rencontrés et comment ils ont été résolus -->
