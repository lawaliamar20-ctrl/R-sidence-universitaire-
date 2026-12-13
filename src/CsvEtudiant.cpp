#include "CsvEtudiant.hpp"
#include <fstream>
#include <sstream>
#include <stdexcept>

void sauvegarderEtudiants(const std::string& chemin, const std::vector<Etudiant>& etudiants)
{
    std::ofstream fichier{chemin};
    if (!fichier)
        throw std::runtime_error{"Ecriture impossible : " + chemin};

    fichier << "matricule;nom;moyenne\n";
    for (const Etudiant& e : etudiants)
        fichier << e.matricule() << ';' << e.nom() << ';' << e.moyenne() << '\n';
}

std::vector<Etudiant> chargerEtudiants(const std::string& chemin)
{
    std::ifstream fichier{chemin};
    if (!fichier)
        throw std::runtime_error{"Lecture impossible : " + chemin};

    std::vector<Etudiant> etudiants;
    std::string ligne;
    std::getline(fichier, ligne);  // on saute l'en-tete

    while (std::getline(fichier, ligne)) {
        std::istringstream flux{ligne};
        std::string matricule, nom, moyenne;
        if (!std::getline(flux, matricule, ';') || !std::getline(flux, nom, ';')
            || !std::getline(flux, moyenne))
            throw std::runtime_error{"Ligne invalide : " + ligne};
        etudiants.emplace_back(matricule, nom, std::stod(moyenne));
    }
    return etudiants;
}
