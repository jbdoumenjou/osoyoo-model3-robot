# Leçon 6 — Contrôle Bluetooth via Smartphone

**Page officielle :** <https://osoyoo.com/2020/05/22/osoyoo-model-3-v2-0-robot-car-lesson-6-imitation-driving-with-bluetooth/>

## Objectif

Piloter le robot depuis un smartphone : un volant virtuel et une commande avant/arrière dans l'application OSOYOO imitent les commandes d'une vraie voiture, envoyées au robot via Bluetooth.

## Composants

Une seule nouvelle pièce par rapport à la Leçon 5.

| Élément | Qté |
|---------|-----|
| Tout le matériel des leçons précédentes | 1 |
| Module Bluetooth HC-02 (inclus dans le kit) | 1 |
| Smartphone avec l'application OSOYOO de conduite simulée | 1 |

## Câblage

1. Brancher le module HC-02 dans son emplacement dédié sur le Shield Moteur.
2. **Déplacer les deux cavaliers (jumper caps) sur la position D11/D4 avant de téléverser.** Ils sont livrés positionnés sur D1/D0, ce qui place le module sur les mêmes broches que l'UART matériel utilisé par l'USB — avec les cavaliers laissés là, le téléversement échoue (`avrdude: ... not in sync: resp=0x00`, ou le port devient inaccessible) car le HC-02 interfère avec la ligne de téléversement. Déplacer d'abord les deux cavaliers sur D11/D4, puis téléverser.
3. **Ne retirer aucun câblage de la Leçon 1** — les connexions moteur restent telles quelles.

Le module communique avec l'Arduino via `SoftwareSerial` sur D11 (RX, relié au TX du module) et D4 (TX, relié au RX du module) — séparé de l'UART matériel (D0/D1) utilisé par `Serial`/USB, donc le téléversement et le contrôle Bluetooth ne rentrent pas en conflit.

## Logiciel

- Arduino IDE 1.1.16 ou version ultérieure
- Aucune bibliothèque supplémentaire au-delà de `SoftwareSerial` (fournie avec l'IDE)
- Programme : `../../code/lesson6/lesson6.ino`
  - Source : <https://osoyoo.com/driver/lesson6a.zip>
- Application : **OSOYOO Imitation Driving**
  - Android : Google Play, ou APK direct sur <https://osoyoo.com/test/mockdrive.apk>
  - iOS : Apple App Store

## Correspondance des broches

| Composant | Broche Arduino |
|-----------|---------------|
| Bluetooth (SoftwareSerial RX, ← TX du module) | D11 |
| Bluetooth (SoftwareSerial TX, → RX du module) | D4 |
| Moteur droit direction IN1 | D7 |
| Moteur droit direction IN2 | D8 |
| Moteur gauche direction IN3 | D9 |
| Moteur gauche direction IN4 | D10 |
| Vitesse moteur droit (ENA) | D5 |
| Vitesse moteur gauche (ENB) | D6 |

## Fonctionnement

`do_Uart_Tick()` (appelée à chaque `loop()`) accumule les octets reçus sur la ligne `SoftwareSerial` jusqu'à ce qu'environ 100ms passent sans nouvelle donnée, puis analyse le paquet accumulé avec `get_status()` : l'octet 0 est une lettre de commande, suivie d'un angle de direction signé sur un chiffre, d'un nombre de vitesse de longueur variable, et d'un chiffre de direction final, séparés par des virgules.

La lettre de commande sélectionne une action moteur :
- `M` : avance à `SPEED`.
- `B` : recule à `SPEED`.
- `L` / `R` : tourne à gauche/droite, en pondérant la vitesse des roues selon l'angle du volant virtuel (`cs.angle` 1 ou 2).
- `X` / `Y` : recule en tournant (arrière-gauche / arrière-droite), même pondération par l'angle.
- `E` / `J` : arrêt.

`SPEED` et `TURNSPEED` sont recalculées à chaque tick à partir du curseur de vitesse de l'app (`cs.speed`), plafonnées à 250.

## Appairage & procédure de test

1. Déplacer les cavaliers sur D11/D4, puis téléverser `lesson6.ino`.
2. Installer l'application OSOYOO de conduite simulée sur le téléphone.
3. **Android** : appairer d'abord l'appareil `HC02` dans les réglages Bluetooth du téléphone (code `1234`), puis ouvrir l'app et appuyer sur **BT Search** pour se connecter.
   **iOS** : ouvrir l'app, appuyer sur Connect, et choisir `HC02` dans la liste — pas d'étape d'appairage séparée au niveau du système.
4. Activer le bouton Engine dans l'app, puis utiliser le volant virtuel et la commande avant/arrière pour piloter. Vérifier que les quatre directions de virage et les deux sens de marche répondent.

## Nos notes

- Le premier essai de téléversement a échoué avec les cavaliers encore sur D1/D0 (voir Problèmes & solutions) — les déplacer sur D11/D4 a réglé les erreurs de synchronisation.
- Ensuite, les téléversements ont continué d'échouer par intermittence avec le port qui disparaissait complètement (`/dev/ttyACM0: No such file or directory`), en boucle connexion/déconnexion. Il s'est avéré qu'on alimentait le robot uniquement via le port USB de l'ordinateur, batterie du robot débranchée. Brancher la batterie du robot (moteurs + HC-02 alimentés par elle plutôt que par l'USB) a stabilisé le port et les téléversements/tests ont fonctionné normalement.
- Une fois les deux corrections en place, l'appairage et la conduite depuis l'application OSOYOO ont fonctionné comme prévu — les quatre directions de virage et les deux sens de marche répondaient.

## Ce qu'on a appris

- **Un port USB seul ne peut souvent pas alimenter tout le robot.** La logique de l'Arduino se contente bien de l'USB, mais dès que des moteurs (et un module Bluetooth) entrent en jeu, les pics d'appel de courant peuvent dépasser ce que le port USB de l'hôte peut fournir, provoquant une chute de tension et une boucle de déconnexion/reconnexion de la carte. Garder la batterie propre du robot branchée (shield allumé) dès que les moteurs risquent de tourner — pendant le téléversement, elle peut rester éteinte, mais pour conduire/tester, alimenter les moteurs depuis la batterie, pas depuis l'USB du PC.
- **Un échec de téléversement peut avoir deux causes très différentes qui se ressemblent** au premier abord : un souci de câblage (cavaliers mal positionnés, bloquant l'UART) donne des erreurs de synchronisation alors que le port existe toujours ; un souci d'alimentation (chute de tension de la carte) fait disparaître/réapparaître le port complètement. Vérifier si `/dev/ttyACM0` (ou équivalent) existe tout court est un moyen rapide de les distinguer.

## Problèmes & solutions

- **Les tests d'angle de direction sont toujours vrais.** Dans `get_status()`, les comparaisons `cs.angle` du sketch officiel utilisent `=` au lieu de `==` (ex. `if(cs.angle=1)`), ce qui *assigne* au lieu de comparer — la condition est donc toujours vraie, et la première branche correspondante à l'intérieur de chaque cas de virage se déclenche toujours, quel que soit l'angle réel du volant. Laissé tel quel ici pour coller au sketch officiel/d'origine ; à corriger en `==` si on veut que les deux niveaux de vitesse de virage fonctionnent réellement.
- **Le téléversement échoue avec `avrdude: ... not in sync: resp=0x00`.** Les cavaliers étaient encore sur D1/D0 au lieu de D11/D4 (voir Câblage ci-dessus) — le HC-02 se trouvait sur les mêmes broches que la ligne de téléversement USB et interférait avec elle. Correction : déplacer les deux cavaliers sur D11/D4.
- **Le téléversement échoue avec le port qui disparaît complètement** (`OS error: cannot open port /dev/ttyACM0: No such file or directory`, boucle de connexion/déconnexion côté système). Pas un souci de sketch ni de cavaliers — le robot était alimenté uniquement par le port USB de l'ordinateur, et l'appel de courant combiné de l'Arduino + des moteurs + du HC-02 faisait chuter la tension du port, provoquant des redémarrages en boucle de la carte. Correction : brancher la batterie propre du robot (interrupteur d'alimentation du shield sur ON) pour que moteurs/module soient alimentés par elle plutôt que par l'USB ; l'USB n'a alors plus qu'à alimenter la logique de l'Arduino.
