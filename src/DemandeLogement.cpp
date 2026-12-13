#include "DemandeLogement.hpp"
#include <stdexcept>
#include <utility>

DemandeLogement::DemandeLogement(std::string matricule, double distanceKm,
                                 SituationSociale situation)
    : matricule_{std::move(matricule)}, distanceKm_{distanceKm}, situation_{situation}
{
    if (matricule_.empty())
        throw std::invalid_argument{"Matricule vide"};
    if (!(distanceKm_ >= 0.0))
        throw std::invalid_argument{"Distance negative"};
}

const std::string& DemandeLogement::matricule() const { return matricule_; }
double DemandeLogement::distanceKm() const { return distanceKm_; }
SituationSociale DemandeLogement::situation() const { return situation_; }

std::ostream& operator<<(std::ostream& os, const DemandeLogement& d)
{
    return os << d.matricule() << " (" << d.distanceKm() << " km)";
}
