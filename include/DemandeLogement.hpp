#pragma once
#include "SituationSociale.hpp"
#include "../chambre.hpp"

#include <string>
/**
 * Rôle :
 * Représenter une demande de logement déposée par un étudiant
 * et fournir les informations nécessaires à l'étude de son dossier.
 *
 * Invariant :
 * Le matricule est non vide, la distance est positive ou nulle,
 * la moyenne est comprise entre 0 et 20, le numéro de dépôt
 * est supérieur ou égal à 1, et la situation sociale ainsi
 * que le type de chambre sont valides.
 */
class DemandeLogement
{
private:
    std::string matricule_;
    int distanceKm_;
    SituationSociale situationSociale_;
    int moyenne_;
    int numeroDepot_;
    TypeChambre typeChambre_;
    bool boursier_;
    bool domicileHorsRegion_;

public:
    DemandeLogement(const std::string& matricule,
                    int distanceKm,
                    SituationSociale situationSociale,
                    int moyenne,
                    int numeroDepot,
                    TypeChambre typeChambre,
                    bool boursier,
                    bool domicileHorsRegion);

    [[nodiscard]] const std::string& matricule() const noexcept;
    [[nodiscard]] int distanceKm() const noexcept;
    [[nodiscard]] SituationSociale situationSociale() const noexcept;
    [[nodiscard]] int moyenne() const noexcept;
    [[nodiscard]] int numeroDepot() const noexcept;
    [[nodiscard]] TypeChambre typeChambre() const noexcept;
    [[nodiscard]] bool boursier() const noexcept;
    [[nodiscard]] bool domicileHorsRegion() const noexcept;
};
