# Leçon 1 — Assemblage de Base de la Voiture Robot

**Page officielle :** <https://osoyoo.com/2020/05/22/osoyoo-model-3-v2-0-robot-car-lesson-1-basic-robot-car-assembly/>

## Objectif

Assembler le châssis OSOYOO Model-3 et vérifier que les moteurs, le shield moteur, la carte et le boîtier de piles fonctionnent tous ensemble correctement.

Séquence de test attendue après le téléversement : **avant → arrière → virage gauche → virage droite → stop**.

## Composants

| Élément | Qté |
|---------|-----|
| Carte OSOYOO Basic Board (compatible Arduino UNO R3) | 1 |
| Shield Moteur OSOYOO V1.1/V1.2 | 1 |
| Voltmètre | 1 |
| Châssis | 1 |
| Moteur avec câbles | 4 |
| Roues | 4 |
| Roue universelle (roue folle) | 1 |
| Boîtier de pile 9V | 1 |
| Pile 9V | 1 |
| Tournevis Phillips | 1 |
| Tournevis hexagonal | 1 |
| Câble femelle-femelle 20 broches (15 cm) | 1 |
| Câble femelle-femelle 3 broches (15 cm) | 1 |

## Étapes d'assemblage

1. Retirer le film protecteur du châssis.
2. Fixer les 4 moteurs sous le châssis avec des vis M3 hexagonales et des écrous.
3. Installer la roue universelle avec des vis M3 et des piliers en cuivre.
4. Fixer la roue universelle sur la base du châssis.
5. Monter la carte OSOYOO UNO avec des vis M3 plastique, des piliers et des écrous.
6. Fixer le boîtier de pile avec des vis M3 Phillips et des écrous.
7. Empiler le Shield Moteur sur la carte UNO.
8. Installer le voltmètre avec des vis M3 plastique, des piliers et des écrous.
9. Monter les roues sur les axes des moteurs.

## Câblage

- Fils des moteurs → ports moteur du Shield Moteur
- Boîtier de pile → bornes d'alimentation du Shield Moteur
- Voltmètre → Shield Moteur via câble 3 broches

## Correspondance des broches (configuration par défaut des cavaliers)

| Broche | Fonction |
|--------|----------|
| D5  | ENA — contrôle de vitesse moteurs K1/K2 (PWM) |
| D6  | ENB — contrôle de vitesse moteurs K3/K4 (PWM) |
| D7  | IN1 — contrôle de direction K1/K2 |
| D8  | IN2 — contrôle de direction K1/K2 |
| D9  | IN3 — contrôle de direction K3/K4 |
| D10 | IN4 — contrôle de direction K3/K4 |

## Logique de contrôle moteur

| IN1 | IN2 | Moteurs K1/K2 |
|-----|-----|---------------|
| HIGH | LOW | Avant |
| LOW | HIGH | Arrière |

| IN3 | IN4 | Moteurs K3/K4 |
|-----|-----|---------------|
| HIGH | LOW | Avant |
| LOW | HIGH | Arrière |

Les valeurs PWM sur ENA/ENB (0–255) règlent la vitesse.

## Logiciel

- Arduino IDE 1.1.16 ou version ultérieure
- Programme : `../../code/lesson1/lesson1.ino`
  - Source : <https://osoyoo.com/picture/2WD_Car_V2.0/code/lesson-1.zip>
  - Note : le programme utilise `delay(1000)` (1 s par mouvement), et non 2 s comme indiqué dans le texte du tutoriel.

## Procédure de test

1. S'assurer que l'interrupteur du Shield Moteur est sur **OFF**.
2. Insérer la pile 9V — **vérifier la polarité** (une polarité inversée peut endommager la carte).
3. Poser la voiture sur le sol.
4. Mettre l'interrupteur du Shield Moteur sur **ON**.
5. La voiture doit enchaîner : avant → arrière → gauche → droite → stop.

## Points importants

- La pile doit fournir au minimum **7,2 V** pour un fonctionnement correct — surveiller le voltmètre.
- **Débrancher la pile ou le câble USB avant de téléverser le programme.**
- Les six cavaliers sur le Shield Moteur définissent la configuration des broches par défaut ; ils peuvent être repositionnés pour des configurations personnalisées.
- Référence Shield Moteur : <https://osoyoo.com/2023/01/16/introduction-of-osoyoo-motor-shield-v1-1-v1-2/>

## Nos notes

<!-- Ajouter vos observations ici -->

## Ce qu'on a appris

<!-- À remplir après avoir terminé la leçon -->

## Problèmes & solutions

<!-- Documenter les problèmes rencontrés et comment ils ont été résolus -->
