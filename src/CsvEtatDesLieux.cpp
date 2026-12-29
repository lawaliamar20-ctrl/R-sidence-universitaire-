#include "CsvEtatDesLieux.hpp"

#include <charconv>
#include <fstream>
#include <sstream>
#include <stdexcept>

namespace {

const char* const entete{"type;matricule;numeroChambre;observations"};

EtatDesLieux analyser(const std::string& ligne) {
    std::istringstream flux{ligne};
    std::string type;
    std::string matricule;
    std::string numero;
    std::string observations;
    std::string reste;
    if (!std::getline(flux, type, ';') || !std::getline(flux, matricule, ';') ||
        !std::getline(flux, numero, ';') || !std::getline(flux, observations, ';') ||
        std::getline(flux, reste, ';')) {
        throw std::invalid_argument("4 champs attendus");
    }
    if (type != "Entree" && type != "Sortie") {
        throw std::invalid_argument("type inconnu : " + type);
    }
    int chambre{};
    const char* const fin{numero.data() + numero.size()};
    const auto resultat{std::from_chars(numero.data(), fin, chambre)};
    if (resultat.ec != std::errc{} || resultat.ptr != fin) {
        throw std::invalid_argument("numero de chambre invalide : " + numero);
    }
    return EtatDesLieux{type == "Entree" ? TypeEtat::Entree : TypeEtat::Sortie, matricule, chambre,
                        observations};
}

} // namespace

void sauvegarderEtats(const std::string& chemin, const std::vector<EtatDesLieux>& etats) {
    for (const EtatDesLieux& etat : etats) {
        if ((etat.matricule() + etat.observations()).find_first_of(";\r\n") != std::string::npos) {
            throw std::invalid_argument("Etat des lieux : ';' et retour a la ligne interdits.");
        }
    }
    std::ofstream fichier{chemin};
    fichier << entete << '\n';
    for (const EtatDesLieux& etat : etats) {
        fichier << (etat.type() == TypeEtat::Entree ? "Entree" : "Sortie") << ';'
                << etat.matricule() << ';' << etat.numeroChambre() << ';' << etat.observations()
                << '\n';
    }
    fichier.flush();
    if (!fichier) {
        throw std::runtime_error("Impossible d'enregistrer " + chemin);
    }
}

std::vector<EtatDesLieux> chargerEtats(const std::string& chemin) {
    std::ifstream fichier{chemin};
    std::string ligne;
    if (!std::getline(fichier, ligne) || ligne != entete) {
        throw std::runtime_error(chemin + ", ligne 1 : en-tete incorrect");
    }
    std::vector<EtatDesLieux> etats;
    for (int numero{2}; std::getline(fichier, ligne); ++numero) {
        try {
            etats.push_back(analyser(ligne));
        } catch (const std::invalid_argument& erreur) {
            throw std::runtime_error(chemin + ", ligne " + std::to_string(numero) + " : " +
                                     erreur.what());
        }
    }
    return etats;
}
