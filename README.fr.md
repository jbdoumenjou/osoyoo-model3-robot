# Kit Robot OSOYOO Model-3 — Expériences & Notes

Un journal d'apprentissage bilingue (français/anglais) pour les expériences en père et fils avec le [Kit Robot OSOYOO Model-3 V2.0](https://osoyoo.com/2020/05/22/osoyoo-model-3-v2-0-robot-learning-kit/).

**Objectif :** Assembler, programmer et faire évoluer la voiture robot tout en documentant chaque étape pour pouvoir revenir en arrière, partager ce qu'on a appris et aider d'autres personnes.

---

## Présentation du kit

Le OSOYOO Model-3 est une plateforme de voiture robot compatible Arduino qui couvre :

- Les bases de la programmation Arduino
- Le contrôle moteur (moteurs CC via un shield moteur)
- Le contrôle servo
- L'intégration de capteurs (ultrasonique, infrarouge, suivi de ligne)
- La télécommande sans fil (infrarouge)
- Les comportements autonomes (évitement d'obstacles, suivi de ligne)

Page d'introduction officielle : <https://osoyoo.com/2020/05/22/osoyoo-model-3-v2-0-robot-learning-kit/>

---

## Structure du dépôt

```
osoyoo-model3-robot/
├── lessons/
│   ├── lesson-1-assembly/           # Assemblage & premier test moteur
│   ├── lesson-2-ir-remote/          # Télécommande infrarouge
│   ├── lesson-3-line-tracking/      # Mode suivi de ligne
│   ├── lesson-4-dont-touch-me/      # Alerte ultrasonique « ne me touche pas »
│   ├── lesson-5-obstacle-avoidance/ # Évitement d'obstacles autonome
│   └── lesson-6-bluetooth/          # Contrôle via smartphone Bluetooth
├── code/                            # Programmes Arduino (.ino)
├── notes/                           # Notes générales, conseils, dépannage
└── assets/
    └── images/                      # Photos, schémas, câblages
```

Chaque dossier de leçon contient :
- `README.md` — notes en anglais
- `README.fr.md` — notes en français

---

## Avancement

| Leçon | Sujet | Statut |
|-------|-------|--------|
| 1 | Assemblage & test moteur | Non commencé |
| 2 | Télécommande infrarouge | Non commencé |
| 3 | Suivi de ligne | Non commencé |
| 4 | Ne me touche pas (alerte ultrasonique) | Non commencé |
| 5 | Évitement d'obstacles | Non commencé |
| 6 | Contrôle Bluetooth via smartphone | Non commencé |

---

## Comment utiliser ce dépôt

1. Cloner le dépôt et ouvrir un dossier de leçon.
2. Lire les notes en anglais (`README.md`) ou en français (`README.fr.md`).
3. Téléverser le programme correspondant depuis `code/` vers l'Arduino.
4. S'amuser — et prendre des notes quand quelque chose de surprenant se produit !

---

*Ce projet est un journal d'apprentissage personnel, pas une ressource officielle OSOYOO.*
