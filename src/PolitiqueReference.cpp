#include "PolitiqueReference.hpp"

#include "DemandeLogement.hpp"
#include "SituationSociale.hpp"

#include <algorithm>
#include <stdexcept>

namespace {

constexpr int moyenneMaximale{20}; // borne haute de DemandeLogement::moyenne()
constexpr int scoreMaximal{100};

void verifierBareme(const Bareme& b)
{
    const bool positifs{b.pointsBoursier >= 0 && b.pointsDifficultes >= 0 && b.pointsHorsRegion >= 0
                        && b.pointsDistanceMoyenne >= 0 && b.pointsMoyenneMax >= 0};
    if (!positifs) {
        throw std::invalid_argument("Bareme invalide : points negatifs.");
    }
    if (b.seuilDistanceKm < 0 || b.seuilHorsRegionKm < b.seuilDistanceKm) {
        throw std::invalid_argument("Bareme invalide : seuils de distance incoherents.");
    }
    const int total{std::max(b.pointsBoursier, b.pointsDifficultes)
                    + std::max(b.pointsHorsRegion, b.pointsDistanceMoyenne) + b.pointsMoyenneMax};
    if (total > scoreMaximal) {
        throw std::invalid_argument("Bareme invalide : total maximal superieur a 100.");
    }
}

} // namespace

Bareme PolitiqueReference::baremeReference()
{
    return Bareme{.pointsBoursier = 40,
                  .pointsDifficultes = 25,
                  .pointsHorsRegion = 30,
                  .pointsDistanceMoyenne = 15,
                  .seuilDistanceKm = 20,
                  .seuilHorsRegionKm = 100,
                  .pointsMoyenneMax = 30};
}

PolitiqueReference::PolitiqueReference() : PolitiqueReference{baremeReference()} {}

PolitiqueReference::PolitiqueReference(const Bareme& bareme) : bareme_{bareme}
{
    verifierBareme(bareme_);
}

std::string PolitiqueReference::nom() const
{
    return "Reference";
}

int PolitiqueReference::calculerScore(const DemandeLogement& demande) const
{
    int social{0};
    switch (demande.situationSociale()) {
        case SituationSociale::Precaire:
            social = bareme_.pointsBoursier;
            break;
        case SituationSociale::Modeste:
            social = bareme_.pointsDifficultes;
            break;
        case SituationSociale::Aucune:
            break;
    }

    int distance{0};
    if (demande.domicileHorsRegion() || demande.distanceKm() > bareme_.seuilHorsRegionKm) {
        distance = bareme_.pointsHorsRegion;
    } else if (demande.distanceKm() > bareme_.seuilDistanceKm) {
        distance = bareme_.pointsDistanceMoyenne;
    }

    // moyenne * poids / 20, division entière : arrondi à l'entier inférieur (moyenne >= 0).
    const int academique{demande.moyenne() * bareme_.pointsMoyenneMax / moyenneMaximale};

    return social + distance + academique;
}
