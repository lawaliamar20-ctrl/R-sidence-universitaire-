#pragma once

#include "EtatDesLieux.hpp"

#include <string>
#include <vector>

// Persistance des etats des lieux : type;matricule;numeroChambre;observations
// Leve std::invalid_argument si un champ contient ';', std::runtime_error si l'ecriture echoue.
void sauvegarderEtats(const std::string& chemin, const std::vector<EtatDesLieux>& etats);

// Tout est analyse avant de rendre le resultat. Leve std::runtime_error (fichier, ligne, cause).
[[nodiscard]] std::vector<EtatDesLieux> chargerEtats(const std::string& chemin);
