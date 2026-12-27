#pragma once

#include "Attribution.hpp"

#include <string>
#include <vector>

// Persistance des attributions dans un fichier CSV (séparateur ';').
// Ligne 1 : prochainRang;N     Ligne 2 : matricule;numeroChambre;rang;annee;mois
// Le prochain rang est enregistré : le rang d'un étudiant sorti n'est jamais redonné.
struct SauvegardeAttributions {
    int prochainRang;
    std::vector<Attribution> attributions;
};

// Écrit toutes les attributions. Garantie forte : le fichier est d'abord écrit sous un nom
// temporaire puis renommé ; en cas d'échec, l'ancien fichier reste intact.
// Lève std::invalid_argument si un matricule contient ';' ou un retour à la ligne
// (le fichier ne pourrait pas être relu), std::runtime_error si l'écriture échoue.
void sauvegarderAttributions(const std::string& chemin,
                             const std::vector<Attribution>& attributions, int prochainRang);

// Relit un fichier. Tout est analysé avant de rendre le résultat : un fichier invalide ne donne
// jamais un import partiel. Lève std::runtime_error avec le fichier, la ligne et la cause si
// l'en-tête est incorrect, si une ligne est mal formée ou viole un invariant, ou si un matricule
// ou un rang apparaît deux fois.
[[nodiscard]] SauvegardeAttributions chargerAttributions(const std::string& chemin);
