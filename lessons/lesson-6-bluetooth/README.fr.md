# Leçon 6 — Contrôle Bluetooth via Smartphone

## Objectif

Contrôler la voiture robot depuis un smartphone via le module Bluetooth et l'application OSOYOO de simulation de conduite.

## Composants utilisés

- Module Bluetooth (HC-05 ou équivalent, inclus dans le kit)
- Smartphone avec l'application OSOYOO installée
- Tout le matériel des leçons précédentes

## Étapes

1. Connecter le module Bluetooth aux broches UART de l'Arduino (TX→RX, RX→TX, VCC, GND).
2. Téléverser le programme Bluetooth depuis `../../code/lesson6_bluetooth/`.
3. Appairer le smartphone avec le module Bluetooth (PIN par défaut : généralement `1234` ou `0000`).
4. Ouvrir l'application OSOYOO et se connecter au module.
5. Tester toutes les commandes directionnelles depuis l'application.

## Notes

<!-- Ajouter vos observations ici -->

## Correspondance des broches

| Composant  | Broche Arduino |
|------------|---------------|
| BT TX      | RX (0)        |
| BT RX      | TX (1)        |

## Infos application

- Nom de l'app : <!-- ex. « OSOYOO Robot Car » -->
- Plateforme : <!-- Android / iOS -->
- Lien de téléchargement : <!-- ajouter le lien -->

## Ce qu'on a appris

<!-- À remplir après avoir terminé la leçon -->

## Problèmes & solutions

<!-- Documenter les problèmes rencontrés et comment ils ont été résolus -->
