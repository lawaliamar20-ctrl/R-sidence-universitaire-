#include "CsvLogement.hpp"
#include "SituationSociale.hpp"
#include "../chambre.hpp"
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

// Découpe une ligne CSV en utilisant le séparateur ;
static std::vector<std::string> decouperLigne(const std::string& ligne)
{
    std::vector<std::string> champs;
    std::stringstream flux(ligne);
    std::string champ;

    while (std::getline(flux, champ, ';')) {
        champs.push_back(champ);
    }

    if (!ligne.empty() && ligne.back() == ';') {
        champs.emplace_back();
    }

    return champs;
}
// Convertir TypeChambre en texte pour le CSV
static std::string typeChambreVersTexte(TypeChambre type)
{
    switch (type) {
        case TypeChambre::Simple:
            return "Simple";

        case TypeChambre::Double:
            return "Double";
    }

    throw std::invalid_argument("Type de chambre invalide.");
}

// Convertir le texte du CSV en TypeChambre
static TypeChambre typeChambreDepuisTexte(const std::string& texte)
{
    if (texte == "Simple")
        return TypeChambre::Simple;

    if (texte == "Double")
        return TypeChambre::Double;

    throw std::invalid_argument("Type de chambre inconnu : " + texte);
}

// Convertit un texte en entier en vérifiant toute la chaîne.
static int lireEntier(const std::string& texte)
{
    std::size_t position = 0;
    int valeur;

    try {
        valeur = std::stoi(texte, &position);
    } catch (...) {
        throw std::invalid_argument("Nombre entier invalide : " + texte);
    }

    if (position != texte.size()) {
        throw std::invalid_argument("Nombre entier invalide : " + texte);
    }

    return valeur;
}

static long long lireGrandEntier(const std::string& texte)
{
    std::size_t position = 0;
    long long valeur;

    try {
        valeur = std::stoll(texte, &position);
    } catch (...) {
        throw std::invalid_argument("Montant invalide : " + texte);
    }

    if (position != texte.size()) {
        throw std::invalid_argument("Montant invalide : " + texte);
    }

    return valeur;
}

// ==================== DEMANDES ====================

void sauvegarderDemandes(
    const std::string& chemin,
    const std::vector<DemandeLogement>& demandes)
{
    std::ofstream fichier(chemin);

    if (!fichier) {
        throw std::runtime_error(
            "Impossible de créer le fichier : " + chemin);
    }

    fichier << "matricule;distanceKm;situationSociale;moyenne;"
               "numeroDepot;typeChambre;boursier;domicileHorsRegion\n";

    for (const auto& demande : demandes) {
        fichier
            << demande.matricule() << ';'
            << demande.distanceKm() << ';'
            << versTexte(demande.situationSociale()) << ';'
            << demande.moyenne() << ';'
            << demande.numeroDepot() << ';'
            << typeChambreVersTexte(demande.typeChambre()) << ';'
            << (demande.boursier() ? "1" : "0") << ';'
            << (demande.domicileHorsRegion() ? "1" : "0")
            << '\n';
    }

    if (!fichier) {
        throw std::runtime_error(
            "Erreur pendant la sauvegarde des demandes.");
    }
}

std::vector<DemandeLogement> chargerDemandes(
    const std::string& chemin)
{
    std::ifstream fichier(chemin);

    if (!fichier) {
        throw std::runtime_error(
            "Impossible d'ouvrir le fichier : " + chemin);
    }

    std::string ligne;

    const std::string entete =
        "matricule;distanceKm;situationSociale;moyenne;"
        "numeroDepot;typeChambre;boursier;domicileHorsRegion";

    if (!std::getline(fichier, ligne) || ligne != entete) {
        throw std::runtime_error(
            "En-tête CSV des demandes invalide.");
    }

    std::vector<DemandeLogement> demandes;
    int numeroLigne = 1;

    while (std::getline(fichier, ligne)) {
        ++numeroLigne;

        if (ligne.empty()) {
            continue;
        }

        try {
            const auto champs = decouperLigne(ligne);

            if (champs.size() != 8) {
                throw std::invalid_argument(
                    "Nombre de champs incorrect.");
            }

            if (champs[6] != "0" && champs[6] != "1") {
                throw std::invalid_argument(
                    "Valeur boursier invalide.");
            }

            if (champs[7] != "0" && champs[7] != "1") {
                throw std::invalid_argument(
                    "Valeur domicileHorsRegion invalide.");
            }

            demandes.emplace_back(
                champs[0],
                lireEntier(champs[1]),
                depuisTexte(champs[2]),
                lireEntier(champs[3]),
                lireEntier(champs[4]),
                typeChambreDepuisTexte(champs[5]),
                champs[6] == "1",
                champs[7] == "1"
            );

        } catch (const std::exception& erreur) {
            throw std::runtime_error(
                "Erreur dans demandes.csv, ligne "
                + std::to_string(numeroLigne)
                + " : " + erreur.what());
        }
    }

    return demandes;
}


// ==================== LOYERS ====================

void sauvegarderLoyers(
    const std::string& chemin,
    const std::vector<Loyer>& loyers)
{
    std::ofstream fichier(chemin);

    if (!fichier) {
        throw std::runtime_error("Impossible de créer le fichier : " + chemin);
    }

    fichier << "matricule;annee;mois;montantDu;montantPaye\n";

    for (const auto& loyer : loyers) {
        fichier
            << loyer.matricule() << ';'
            << loyer.mois().annee() << ';'
            << loyer.mois().mois() << ';'
            << loyer.montantDu().valeur() << ';'
            << loyer.montantPaye().valeur() << '\n';
    }

    if (!fichier) {
        throw std::runtime_error("Erreur pendant la sauvegarde des loyers.");
    }
}

std::vector<Loyer> chargerLoyers(const std::string& chemin)
{
    std::ifstream fichier(chemin);

    if (!fichier) {
        throw std::runtime_error("Impossible d'ouvrir le fichier : " + chemin);
    }

    std::string ligne;

    if (!std::getline(fichier, ligne) ||
        ligne != "matricule;annee;mois;montantDu;montantPaye") {
        throw std::runtime_error("En-tête CSV des loyers invalide.");
    }

    std::vector<Loyer> loyers;
    int numeroLigne = 1;

    while (std::getline(fichier, ligne)) {
        ++numeroLigne;

        if (ligne.empty()) {
            continue;
        }

        try {
            const auto champs = decouperLigne(ligne);

            if (champs.size() != 5) {
                throw std::invalid_argument("Nombre de champs incorrect.");
            }

            const std::string& matricule = champs[0];
            const int annee = lireEntier(champs[1]);
            const int numeroMois = lireEntier(champs[2]);

            if (numeroMois < 1 || numeroMois > 12) {
                throw std::invalid_argument("Numéro de mois invalide.");
            }

            const Montant montantDu(lireGrandEntier(champs[3]));
            const Montant montantPaye(lireGrandEntier(champs[4]));

            if (montantPaye > montantDu) {
                throw std::invalid_argument(
                    "Le montant payé dépasse le montant dû."
                );
            }

            Loyer loyer(
                matricule,
                Mois(annee, static_cast<unsigned int>(numeroMois)),
                montantDu
            );

            loyer.payer(montantPaye);
            loyers.push_back(loyer);

        } catch (const std::exception& erreur) {
            throw std::runtime_error(
                "Erreur dans loyers.csv, ligne "
                + std::to_string(numeroLigne) + " : " + erreur.what()
            );
        }
    }

    return loyers;
}
