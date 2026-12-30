#include "csv.hpp"
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <utility>
#include <vector>

namespace csv {
bool sauvegarderChambres(const Residence& residence, const std::string& chemin) {
    std::ofstream fichier(chemin);

    if (!fichier.is_open()) {
        return false;
    }

    fichier << "batiment;numero;type;etat;occupants\n";

    for (const auto& batiment : residence.getBatiments()) {
        for (const auto& chambre : batiment.getChambres()) {
            fichier << batiment.getNom() << ";";
            fichier << chambre.getNumero() << ";";

            fichier << (chambre.getType() == TypeChambre::Simple ? "Simple" : "Double") << ";";

            switch (chambre.getEtat()) {
            case EtatChambre::Libre:
                fichier << "Libre";
                break;

            case EtatChambre::Occupee:
                fichier << "Occupee";
                break;

            case EtatChambre::Maintenance:
                fichier << "Maintenance";
                break;
            }

            fichier << ";";

            const auto& occupants = chambre.getOccupants();

            for (std::size_t i = 0; i < occupants.size(); ++i) {
                if (i > 0) {
                    fichier << "|";
                }

                fichier << occupants[i];
            }

            fichier << "\n";
        }
    }

    return fichier.good();
}

// Exception justifiee : lecture CSV : une verification par champ, gardee en un bloc
// NOLINTNEXTLINE(readability-function-cognitive-complexity)
bool chargerChambres(Residence& residence, const std::string& chemin, std::string* cause) {
    int numeroLigne{1};
    const auto echec = [&cause, &numeroLigne](const std::string& raison) {
        if (cause != nullptr) {
            *cause = "ligne " + std::to_string(numeroLigne) + " : " + raison;
        }
        return false;
    };
    std::ifstream fichier(chemin);

    if (!fichier.is_open()) {
        return echec("fichier impossible a ouvrir");
    }

    std::string ligne;

    if (!std::getline(fichier, ligne)) {
        return echec("fichier vide");
    }

    // Certains editeurs Windows ajoutent une marque UTF-8 invisible en tete de fichier
    if (ligne.starts_with("\xEF\xBB\xBF")) {
        ligne.erase(0, 3);
    }

    if (!ligne.empty() && ligne.back() == '\r') {
        ligne.pop_back();
    }

    if (ligne != "batiment;numero;type;etat;occupants") {
        return echec("en-tete attendu : batiment;numero;type;etat;occupants");
    }

    // Copie temporaire pour eviter les modifications partielles
    Residence copie = residence;

    try {
        while (std::getline(fichier, ligne)) {
            ++numeroLigne;
            if (!ligne.empty() && ligne.back() == '\r') {
                ligne.pop_back();
            }

            if (ligne.empty()) {
                continue;
            }

            std::stringstream ss(ligne);

            std::string nomBatiment;
            std::string numeroTexte;
            std::string typeTexte;
            std::string etatTexte;
            std::string occupantsTexte;

            if (!std::getline(ss, nomBatiment, ';') || !std::getline(ss, numeroTexte, ';') ||
                !std::getline(ss, typeTexte, ';') || !std::getline(ss, etatTexte, ';')) {
                return echec("il faut batiment;numero;type;etat;occupants");
            }

            std::getline(ss, occupantsTexte);

            // Le batiment est cree a sa premiere chambre
            if (nomBatiment.empty()) {
                return echec("nom de batiment vide");
            }

            if (copie.rechercherBatiment(nomBatiment) == nullptr) {
                copie.ajouterBatiment(Batiment(nomBatiment));
            }

            int numero = std::stoi(numeroTexte);

            TypeChambre type;

            if (typeTexte == "Simple") {
                type = TypeChambre::Simple;
            } else if (typeTexte == "Double") {
                type = TypeChambre::Double;
            } else {
                return echec("type inconnu (Simple ou Double) : " + typeTexte);
            }

            EtatChambre etat;

            if (etatTexte == "Libre") {
                etat = EtatChambre::Libre;
            } else if (etatTexte == "Occupee") {
                etat = EtatChambre::Occupee;
            } else if (etatTexte == "Maintenance") {
                etat = EtatChambre::Maintenance;
            } else {
                return echec("etat inconnu (Libre, Occupee ou Maintenance) : " + etatTexte);
            }

            Chambre chambre(numero, type,
                            etat == EtatChambre::Maintenance ? EtatChambre::Maintenance
                                                             : EtatChambre::Libre);

            if (!occupantsTexte.empty()) {
                std::stringstream liste(occupantsTexte);
                std::string matricule;

                while (std::getline(liste, matricule, '|')) {
                    if (!chambre.ajouterOccupant(matricule)) {
                        return echec("occupant refuse (capacite, maintenance ou doublon)");
                    }
                }
            }

            if (chambre.getEtat() != etat) {
                return echec("l'etat ne correspond pas aux occupants");
            }

            if (!copie.ajouterChambre(nomBatiment, chambre)) {
                return echec("numero de chambre en double");
            }
        }
    } catch (const std::exception&) {
        return echec("numero de chambre invalide");
    }

    if (fichier.bad()) {
        return echec("erreur de lecture");
    }

    residence = std::move(copie);

    return true;
}

} // namespace csv