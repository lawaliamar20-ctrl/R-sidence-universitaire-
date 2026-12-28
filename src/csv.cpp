#include <utility>
#include "csv.hpp"
#include <fstream>
#include <sstream>
#include <vector>
#include <stdexcept>

namespace csv
{
    bool sauvegarderChambres(
        const Residence& residence,
        const std::string& chemin
    )
    {
        std::ofstream fichier(chemin);

        if (!fichier.is_open())
            return false;

        fichier << "batiment;numero;type;etat;occupants\n";

        for (const auto& batiment : residence.getBatiments())
        {
            for (const auto& chambre : batiment.getChambres())
            {
                fichier << batiment.getNom() << ";";
                fichier << chambre.getNumero() << ";";

                fichier << (
                    chambre.getType() == TypeChambre::Simple
                    ? "Simple" : "Double"
                ) << ";";

                switch (chambre.getEtat())
                {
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

                for (std::size_t i = 0; i < occupants.size(); ++i)
                {
                    if (i > 0)
                        fichier << "|";

                    fichier << occupants[i];
                }

                fichier << "\n";
            }
        }

        return fichier.good();
    }

    bool chargerChambres(
    Residence& residence,
    const std::string& chemin
)
{
    std::ifstream fichier(chemin);

    if (!fichier.is_open())
        return false;

    std::string ligne;

    if (!std::getline(fichier, ligne))
        return false;

    if (!ligne.empty() && ligne.back() == '\r')
        ligne.pop_back();

    if (ligne != "batiment;numero;type;etat;occupants")
        return false;

    // Copie temporaire pour eviter les modifications partielles
    Residence copie = residence;

    try
    {
        while (std::getline(fichier, ligne))
        {
            if (!ligne.empty() && ligne.back() == '\r')
                ligne.pop_back();

            if (ligne.empty())
                continue;

            std::stringstream ss(ligne);

            std::string nomBatiment;
            std::string numeroTexte;
            std::string typeTexte;
            std::string etatTexte;
            std::string occupantsTexte;

            if (!std::getline(ss, nomBatiment, ';') ||
                !std::getline(ss, numeroTexte, ';') ||
                !std::getline(ss, typeTexte, ';') ||
                !std::getline(ss, etatTexte, ';'))
                return false;

            std::getline(ss, occupantsTexte);

            // Le batiment est cree a sa premiere chambre
            if (nomBatiment.empty())
                return false;

            if (copie.rechercherBatiment(nomBatiment) == nullptr)
                copie.ajouterBatiment(Batiment(nomBatiment));

            int numero = std::stoi(numeroTexte);

            TypeChambre type;

            if (typeTexte == "Simple")
                type = TypeChambre::Simple;
            else if (typeTexte == "Double")
                type = TypeChambre::Double;
            else
                return false;

            EtatChambre etat;

            if (etatTexte == "Libre")
                etat = EtatChambre::Libre;
            else if (etatTexte == "Occupee")
                etat = EtatChambre::Occupee;
            else if (etatTexte == "Maintenance")
                etat = EtatChambre::Maintenance;
            else
                return false;

            Chambre chambre(
                numero,
                type,
                etat == EtatChambre::Maintenance
                    ? EtatChambre::Maintenance
                    : EtatChambre::Libre
            );

            if (!occupantsTexte.empty())
            {
                std::stringstream liste(occupantsTexte);
                std::string matricule;

                while (std::getline(liste, matricule, '|'))
                {
                    if (!chambre.ajouterOccupant(matricule))
                        return false;
                }
            }

            if (chambre.getEtat() != etat)
                return false;

            if (!copie.ajouterChambre(nomBatiment, chambre))
                return false;
        }
    }
    catch (const std::exception&)
    {
        return false;
    }

    if (fichier.bad())
        return false;

    residence = std::move(copie);

    return true;
}

}