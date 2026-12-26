# Jeu d'avertissements strict, partagé par toutes les cibles du projet.
# Usage : target_compile_options(<cible> PRIVATE ${OPTIONS_AVERTISSEMENTS_STRICTES})
set(OPTIONS_AVERTISSEMENTS_STRICTES
    -Wpedantic -Wshadow -Wconversion -Wsign-conversion
    -Wold-style-cast -Wnon-virtual-dtor -Woverloaded-virtual
    -Wnull-dereference -Wformat=2 -Wdouble-promotion
)
