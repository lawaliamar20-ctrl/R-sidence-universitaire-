#pragma once

#include "DemandeLogement.hpp"
#include "Loyer.hpp"

#include <string>
#include <vector>

// Gestion de la persistance des demandes de logement.
void sauvegarderDemandes(
    const std::string& chemin,
    const std::vector<DemandeLogement>& demandes
);

std::vector<DemandeLogement> chargerDemandes(
    const std::string& chemin
);

// Gestion de la persistance des loyers.
void sauvegarderLoyers(
    const std::string& chemin,
    const std::vector<Loyer>& loyers
);

std::vector<Loyer> chargerLoyers(
    const std::string& chemin
);
