#include "Departage.hpp"

#include "DemandeLogement.hpp"
#include "PolitiqueAttribution.hpp"

#include <tuple>

namespace {

// Rang croissant avec la gravité : Aucune < Modeste < Precaire.
int rangSocial(const DemandeLogement& demande) {
    return static_cast<int>(demande.situationSociale());
}

} // namespace

bool passeAvant(const DemandeLogement& a, const DemandeLogement& b,
                const PolitiqueAttribution& politique) {
    const int scoreA{politique.score(a).valeur()};
    const int scoreB{politique.score(b).valeur()};

    // Le premier critère où les deux demandes diffèrent décide. Pour les critères où « plus grand
    // passe avant » (score, situation, distance), on compare (b, a) ; pour les autres, (a, b).
    return std::forward_as_tuple(scoreB, rangSocial(b), b.distanceKm(), a.numeroDepot(),
                                 a.matricule()) <
           std::forward_as_tuple(scoreA, rangSocial(a), a.distanceKm(), b.numeroDepot(),
                                 b.matricule());
}
