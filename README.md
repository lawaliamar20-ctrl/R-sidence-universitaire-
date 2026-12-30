# R-sidence-universitaire-
Application de gestion des résidences universitaires en C++ moderne. Projet intégrateur réalisé en équipe de trois étudiants.

## Menu de gestion

```bash
cmake -S . -B build -G Ninja && cmake --build build
./build/menu            # options : --donnees DOSSIER, --aide, --version
```

Au premier lancement depuis la racine du projet, le menu copie `exemple/chambres.csv` dans `donnees/`.

Le projet est en **C++23** (GCC 14 ou plus récent, vérifié avec GCC 15.2 ; CMake 3.28 ou plus récent).

### Modifier les données

Les fichiers CSV sont lus au lancement : **pas besoin de recompiler**. Le menu travaille sur
`donnees/chambres.csv` ; `exemple/chambres.csv` n'est copié qu'au premier lancement. Une ligne
s'écrit `batiment;numero;type;etat;occupants` (type `Simple` ou `Double`, état `Libre` ou
`Maintenance`, occupants vides : les chambres occupées passent par les options 1 et 3 du menu).

### Qualité

`.clang-format` et `.clang-tidy` sont à la racine :

```bash
clang-format -i src/*.cpp include/*.hpp verification/*.cpp
clang-tidy -p build src/*.cpp   # apres cmake -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
```
