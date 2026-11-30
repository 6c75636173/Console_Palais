<div align="center">

# Console DMX

**Deux projecteurs à gobos et une boule disco LED, pilotés depuis une seule fenêtre.**

![Qt](https://img.shields.io/badge/Qt-5%20%7C%206-41CD52?logo=qt&logoColor=white)
![C++](https://img.shields.io/badge/C%2B%2B-00599C?logo=cplusplus&logoColor=white)
![ArtNet](https://img.shields.io/badge/ArtNet-%E2%86%92%20DMX-8A2BE2)
![Licence](https://img.shields.io/badge/licence-MIT-green)

</div>

---

## Principe

```mermaid
flowchart LR
    A["Console DMX<br/>(ordinateur)"] -- réseau --> B["Passerelle<br/>ArtNet"]
    B -- câble DMX --> C["Gobo 1<br/>Legend 150R"]
    B -- câble DMX --> D["Gobo 2<br/>Legend 150R"]
    B -- câble DMX --> E["Boule disco<br/>Eurolite BC-6"]

    style A fill:#7c3aed,color:#fff,stroke:none
    style B fill:#475569,color:#fff,stroke:none
    style C fill:#db2777,color:#fff,stroke:none
    style D fill:#db2777,color:#fff,stroke:none
    style E fill:#2563eb,color:#fff,stroke:none
```

Gobos : motif, couleur, obturateur, rotation, position. Boule disco : mode, couleur RVB, strobo, fade, rotation.

## Démarrage

1. Ouvrir `consoledmx.pro` dans **Qt Creator** (Qt 5 ou 6), compiler, exécuter.
2. Menu **Configuration** : saisir l'**adresse IP** de la passerelle et le **canal de départ** de chaque appareil (identique à celui réglé sur l'appareil, sans chevauchement).

<p align="center">
  <img src="./doc/canaux-dmx.svg" alt="Canaux DMX : Gobo 1 de 1 à 6, Gobo 2 de 7 à 12, Boule disco de 13 à 21" width="720">
</p>

## Presets

```mermaid
flowchart LR
    A["Réglages<br/>actuels"] --> B["Enregistrer nouveau"]
    B --> C["Donner un nom"]
    C --> D["Cocher les réglages<br/>à conserver"]
    D --> E{"Nom<br/>déjà utilisé ?"}
    E -- oui --> F["Confirmer le<br/>remplacement"]
    E -- non --> G[("presets.json")]
    F --> G
    G --> H["Liste"]
    H -- double-clic --> I["Appliquer"]
    H --> J["Supprimer"]

    style A fill:#7c3aed,color:#fff,stroke:none
    style G fill:#475569,color:#fff,stroke:none
    style I fill:#16a34a,color:#fff,stroke:none
    style J fill:#dc2626,color:#fff,stroke:none
```

## Dépannage

Rien ne bouge : vérifier l'IP, le câble réseau, la passerelle et les canaux de départ. Un appareil réagit à la place d'un autre : les canaux se chevauchent.

---

Notices : [Legend 150R](./doc/Legend_150R.pdf) · [Eurolite BC-6](./doc/Eurolite_bc-6_ENG.pdf) — Licence MIT.
