# R-sidence-universitaire-
Application de gestion des résidences universitaires en C++ moderne. Projet intégrateur réalisé en équipe de trois étudiants.

## Menu de gestion

```bash
cmake -S . -B build -G Ninja && cmake --build build
mkdir -p donnees && cp -n exemple/chambres.csv donnees/
./build/menu            # options : --donnees DOSSIER, --aide, --version
```
