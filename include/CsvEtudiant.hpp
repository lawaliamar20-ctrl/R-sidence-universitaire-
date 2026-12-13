#pragma once
#include "Etudiant.hpp"
#include <string>
#include <vector>

void sauvegarderEtudiants(const std::string& chemin, const std::vector<Etudiant>& etudiants);
std::vector<Etudiant> chargerEtudiants(const std::string& chemin);
