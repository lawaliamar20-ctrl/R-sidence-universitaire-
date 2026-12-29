#include "verifier.hpp"

#include "DemandeLogement.hpp"
#include "PolitiqueReference.hpp"
#include "SituationSociale.hpp"

#include <stdexcept>

namespace {

DemandeLogement demande(int km, SituationSociale situation, int moyenne) {
    return DemandeLogement{"ETU001", km, situation, moyenne, 1, TypeChambre::Simple, false, false};
}

// Vrai si construire une politique avec ce barème lève std::invalid_argument.
bool bareme_refuse(const Bareme& bareme) {
    try {
        const PolitiqueReference politique{bareme};
        [[maybe_unused]] const int taille{politique.bareme().seuilDistanceKm};
    } catch (const std::invalid_argument&) {
        return true;
    }
    return false;
}

} // namespace

int main() {
    using verification::verifier;
    const PolitiqueReference politique{};

    // Situation sociale : 40 / 25 / 0 (distance 0 km, moyenne 0).
    verifier(politique.score(demande(0, SituationSociale::Precaire, 0)) == Score{40},
             "boursier seul -> 40");
    verifier(politique.score(demande(0, SituationSociale::Modeste, 0)) == Score{25},
             "difficultes seules -> 25");
    verifier(politique.score(demande(0, SituationSociale::Aucune, 0)) == Score{0},
             "aucune situation, 0 km, 0 -> 0");

    // Distance : > 20 km -> 15 ; au-dela du seuil de region (hypothese 100 km) -> 30.
    verifier(politique.score(demande(20, SituationSociale::Aucune, 0)) == Score{0},
             "20 km -> 0 (seuil exclu)");
    verifier(politique.score(demande(21, SituationSociale::Aucune, 0)) == Score{15}, "21 km -> 15");
    verifier(politique.score(demande(100, SituationSociale::Aucune, 0)) == Score{15},
             "100 km -> 15");
    verifier(politique.score(demande(101, SituationSociale::Aucune, 0)) == Score{30},
             "101 km -> 30");

    // Moyenne : moyenne * 30 / 20, arrondie a l'entier inferieur.
    verifier(politique.score(demande(0, SituationSociale::Aucune, 20)) == Score{30},
             "moyenne 20 -> 30");
    verifier(politique.score(demande(0, SituationSociale::Aucune, 13)) == Score{19},
             "moyenne 13 -> 19 (19,5 arrondi vers le bas)");
    verifier(politique.score(demande(0, SituationSociale::Aucune, 1)) == Score{1},
             "moyenne 1 -> 1 (1,5 arrondi vers le bas)");
    verifier(politique.score(demande(0, SituationSociale::Aucune, 10)) == Score{15},
             "moyenne 10 -> 15");

    // Combinaisons : 25 + 30 + 19 = 74 ; maximum 40 + 30 + 30 = 100.
    verifier(politique.score(demande(150, SituationSociale::Modeste, 13)) == Score{74},
             "difficultes, 150 km, 13 -> 74");
    verifier(politique.score(demande(150, SituationSociale::Precaire, 20)) == Score{100},
             "demande maximale -> 100");

    // Barème : les poids sont des données de la politique.
    const Bareme social{.pointsBoursier = 60,
                        .pointsDifficultes = 30,
                        .pointsHorsRegion = 20,
                        .pointsDistanceMoyenne = 10,
                        .seuilDistanceKm = 20,
                        .seuilHorsRegionKm = 100,
                        .pointsMoyenneMax = 20};
    const PolitiqueReference autre{social};
    verifier(autre.score(demande(0, SituationSociale::Precaire, 0)) == Score{60},
             "autre bareme : boursier -> 60");
    verifier(politique.score(demande(0, SituationSociale::Precaire, 0)) !=
                 autre.score(demande(0, SituationSociale::Precaire, 0)),
             "deux baremes donnent deux scores differents");

    Bareme trop_grand{PolitiqueReference::baremeReference()};
    trop_grand.pointsMoyenneMax = 31;
    verifier(bareme_refuse(trop_grand), "bareme de total 101 refuse");

    Bareme negatif{PolitiqueReference::baremeReference()};
    negatif.pointsBoursier = -1;
    verifier(bareme_refuse(negatif), "bareme a points negatifs refuse");

    Bareme seuils{PolitiqueReference::baremeReference()};
    seuils.seuilHorsRegionKm = 10;
    verifier(bareme_refuse(seuils), "seuils de distance incoherents refuses");

    verifier(politique.nom() == "Reference", "nom() de PolitiqueReference");

    const DemandeLogement declare{
        "ETU002", 1, SituationSociale::Aucune, 0, 2, TypeChambre::Simple, false, true};
    verifier(politique.score(declare) == Score{30}, "domicile declare hors region -> 30");

    return verification::bilan();
}
