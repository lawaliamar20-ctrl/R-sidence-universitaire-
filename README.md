# R-sidence-universitaire-
Application de gestion des résidences universitaires en C++ moderne. Projet intégrateur réalisé en équipe de trois étudiants.

## Menu de gestion

```bash
cmake -S . -B build -G Ninja && cmake --build build
./build/menu            # options : --donnees DOSSIER, --aide, --version
```

Au premier lancement depuis la racine du projet, le menu copie `exemple/chambres.csv` dans `donnees/`.
