#pragma once
#include "DemandeLogement.hpp"
#include "Paiement.hpp"
#include <string>
#include <vector>

void sauvegarderDemandes(const std::string& chemin, const std::vector<DemandeLogement>& demandes);
std::vector<DemandeLogement> chargerDemandes(const std::string& chemin);

void sauvegarderLoyers(const std::string& chemin, const std::vector<Loyer>& loyers);
std::vector<Loyer> chargerLoyers(const std::string& chemin);

void sauvegarderPaiements(const std::string& chemin, const std::vector<Paiement>& paiements);
std::vector<Paiement> chargerPaiements(const std::string& chemin);
