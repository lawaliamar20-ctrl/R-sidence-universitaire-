#pragma once

#include "SituationSociale.hpp"

#include <string>

class DemandeLogement
{
private:
    std::string matricule_;
    int distanceKm_;
    SituationSociale situationSociale_;
    int moyenne_;
    int numeroDepot_;
    bool boursier_;
    std::string region_;
    std::string typeChambre_;

public:
    DemandeLogement(const std::string& matricule,
                    int distanceKm,
                    SituationSociale situationSociale,
                    int moyenne,
                    int numeroDepot,
                    bool boursier,
                    const std::string& region,
                    const std::string& typeChambre);

    [[nodiscard]] const std::string& matricule() const noexcept;
    [[nodiscard]] int distanceKm() const noexcept;
    [[nodiscard]] SituationSociale situationSociale() const noexcept;
    [[nodiscard]] int moyenne() const noexcept;
    [[nodiscard]] int numeroDepot() const noexcept;
    [[nodiscard]] bool boursier() const noexcept;
    [[nodiscard]] const std::string& region() const noexcept;
    [[nodiscard]] const std::string& typeChambre() const noexcept;
};
