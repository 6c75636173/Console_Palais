# Console DMX

Une petite console de pilotage lumière, sur ordinateur, pour commander **deux projecteurs à gobos** et **une boule disco LED** depuis une seule fenêtre, à la souris.

Le logiciel n'est pas branché directement aux projecteurs : il envoie ses ordres sur le réseau à une **passerelle ArtNet** (un boîtier qui traduit le réseau en signal DMX, le langage des projecteurs).

```
Ordinateur (cette console)  ──réseau──►  Passerelle ArtNet  ──câble DMX──►  Projecteurs
```

---

## Ce que la console permet de piloter

### Gobo 1 et Gobo 2 (projecteurs Chauvet Legend 150R)
Les deux projecteurs sont identiques et ont chacun leur panneau de commandes :

| Zone | À quoi ça sert |
|---|---|
| **Motifs** | Choisir la forme projetée (rond, donut, cercle de points, barre, 4 points, triangle, spirale…) |
| **Couleurs** | Choisir la couleur (violet, rose, bleu, vert, orange, jaune, blanc, menthe…) |
| **Vitesse de rotation des motifs / couleurs** | Faire tourner automatiquement les motifs ou les couleurs |
| **Obturateur** | Ouvrir ou fermer la lumière, régler le stroboscope et le « Gobo Shake » (effet de tremblement) |
| **Rotation du motif** | Faire tourner le motif vers la gauche ou vers la droite, ou l'arrêter |
| **Position** | Déplacer le faisceau horizontalement et verticalement |
| **Vers le ciel** | Un bouton qui envoie le projecteur vers le haut d'un seul clic |
| **Reset** | Remet tous les réglages du projecteur à zéro |

### Boule disco (Eurolite LED BC-6)
| Zone | À quoi ça sert |
|---|---|
| **Modes** | Éteint, contrôle par le son, automatique, ou pilotage manuel (DMX) |
| **Couleurs** | Trois curseurs rouge / vert / bleu pour composer la couleur |
| **Effets LED** | Sélection de couleurs et changements de couleurs automatiques |
| **Stroboscope** | Éteint, automatique ou piloté par le son |
| **Fade** | Passage progressif d'une couleur à l'autre (éteint, automatique, son) |
| **Rotation** | Activer ou arrêter la rotation de la boule et régler sa vitesse |

---

## Premier démarrage : bien régler la connexion

Au lancement, **la console ne sait pas encore à quelle passerelle parler**. Il faut lui indiquer deux choses dans le menu **Configuration** :

1. **Adresse IP** : l'adresse de la passerelle ArtNet sur le réseau (par exemple `192.168.1.50`).
2. **Canal de départ** de chaque appareil (Gobo 1, Gobo 2, Boule disco) : le numéro DMX à partir duquel l'appareil écoute. Ce numéro doit être **le même que celui réglé sur l'appareil lui-même** (sur son petit écran).

> Si le message « Echec : l'adresse ne peut être résolue » apparaît au démarrage, c'est normal tant que l'adresse IP n'a pas été saisie.

**Astuce :** deux appareils ne doivent pas se « chevaucher ». Un gobo utilise 6 canaux et la boule disco en utilise 9. Par exemple : Gobo 1 au canal 1, Gobo 2 au canal 7, Boule disco au canal 13.

---

## Les presets (réglages mémorisés)

Pour ne pas tout refaire à la main, on peut **enregistrer une ambiance** et la rappeler plus tard. Les presets sont dans le menu **Presets**, séparément pour Gobo 1, Gobo 2 et Boule disco.

- **Enregistrer nouveau** : donne un nom à l'ambiance actuelle (par exemple « Ciel étoilé »). Une liste de cases à cocher permet de choisir quels réglages sont conservés. Un réglage décoché est enregistré à zéro.
- **Liste** : affiche les presets enregistrés. On peut en **appliquer** un (double-clic) ou le **supprimer**.
- Les deux gobos partagent la même liste, puisque ce sont les mêmes machines.
- Si le nom existe déjà, la console demande avant de remplacer.

Les presets sont sauvegardés automatiquement dans un fichier `presets.json` sur l'ordinateur, dans le dossier de données de l'application. Cela ne dépend pas du dossier du projet.

---

## Installer et lancer le projet

Le projet est écrit avec **Qt** (en C++). Pour le lancer :

1. Installer **Qt Creator** (avec Qt 5 ou Qt 6).
2. Ouvrir le fichier `consoledmx.pro`.
3. Cliquer sur **Compiler**, puis **Exécuter** (le triangle vert).
4. Dans la fenêtre : **Configuration → Adresse IP**, puis régler les canaux de départ.

---

## Contenu du projet

| Fichier | Rôle |
|---|---|
| `mainwindow.ui` | Le dessin de la fenêtre (boutons, curseurs, menus) |
| `mainwindow.cpp / .h` | Ce que fait chaque bouton : il envoie la bonne valeur au bon canal |
| `dmx.cpp / .h` | La communication avec la passerelle ArtNet |
| `presets.cpp / .h` | L'enregistrement et le rappel des ambiances |
| `res.qrc` et dossier `res` | Les images (motifs, textures…) |
| `consoledmx.pro` | Le fichier qui décrit le projet à Qt Creator |
| `doc/` | Les notices des appareils |

---

## Documentation des équipements

- [Gobo Legend 150R](./doc/Legend_150R.pdf)
- [Beam Effect Eurolite BC-6](./doc/Eurolite_bc-6_ENG.pdf)

---

## Problèmes fréquents

| Problème | Piste |
|---|---|
| Rien ne bouge sur les projecteurs | Vérifier l'adresse IP, le câble réseau, la passerelle, et que les canaux de départ correspondent à ceux des appareils |
| Un appareil réagit à la place d'un autre | Les canaux de départ se chevauchent |
| Le menu du haut n'apparaît pas (certains PC Linux) | Le menu est peut-être envoyé vers une barre de menu globale inexistante : voir `setNativeMenuBar(false)` dans `mainwindow.cpp` |
| Les textes ont un fond gris | Le style global de la fenêtre doit mettre un fond transparent aux étiquettes |

---

## Licence

Projet sous licence **MIT** : libre d'utilisation, de modification et de partage. Voir le fichier `LICENSE`.
