#pragma once
#include <ostream>
#include <string>

enum class SituationSociale { Normale, Modeste, Precaire };

// Role : demande de logement d'un etudiant.
// Invariant : matricule non vide, distance positive ou nulle.
class DemandeLogement {
public:
    DemandeLogement(std::string matricule, double distanceKm, SituationSociale situation);

    const std::string& matricule() const;
    double distanceKm() const;
    SituationSociale situation() const;

private:
    std::string matricule_;
    double distanceKm_;
    SituationSociale situation_;
};

std::ostream& operator<<(std::ostream& os, const DemandeLogement& d);
