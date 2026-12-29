#pragma once

#include "PolitiqueAttribution.hpp"

// Barème : les poids d'une politique. Ils vivent dans la politique, pas dans le code de calcul,
// pour pouvoir comparer plusieurs politiques (consigne de l'enseignant).
struct Bareme {
    int pointsBoursier;        // situation sociale : boursier
    int pointsDifficultes;     // situation sociale : non boursier avec difficultés justifiées
    int pointsHorsRegion;      // distance : domicile hors de la région de Niamey
    int pointsDistanceMoyenne; // distance : domicile à plus de seuilDistanceKm
    int seuilDistanceKm;       // au-delà : pointsDistanceMoyenne (20 km dans la règle de référence)
    int seuilHorsRegionKm;     // HYPOTHÈSE : au-delà, on considère le domicile hors de la région
    int pointsMoyenneMax;      // points obtenus avec la moyenne maximale (20)
};

// Rôle : règles de référence données par l'enseignant (score sur 100, entiers).
//   situation sociale (40) + distance (30) + résultats académiques (30).
// Invariant : barème cohérent (points >= 0, seuils croissants, total maximal <= 100),
//             établi par le constructeur, donc le score ne dépasse jamais 100.
//
// [HYPOTHÈSES à justifier dans le dossier de conception, DemandeLogement ne fournit pas ces données
// :]
//   - Precaire = boursier ; Modeste = non boursier avec difficultés justifiées ; Aucune = autre.
//   - « hors de la région de Niamey » est approché par la distance (seuilHorsRegionKm).
class PolitiqueReference final : public PolitiqueAttribution {
  public:
    PolitiqueReference();
    // Lève std::invalid_argument si le barème est incohérent.
    explicit PolitiqueReference(const Bareme& bareme);

    [[nodiscard]] static Bareme baremeReference();
    [[nodiscard]] const Bareme& bareme() const {
        return bareme_;
    }
    [[nodiscard]] std::string nom() const override;

  private:
    [[nodiscard]] int calculerScore(const DemandeLogement& demande) const override;

    Bareme bareme_;
};
