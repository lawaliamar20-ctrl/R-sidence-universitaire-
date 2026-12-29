#pragma once

#include "Score.hpp"

#include <string>

class DemandeLogement;

// Rôle : base abstraite des règles de notation d'une demande de logement.
// Invariant : score() renvoie toujours un Score valide (entre 0 et 100), quelle que
//             soit la politique concrète : la vérification est faite ici, une seule fois.
// Idiome NVI : l'interface publique est non virtuelle, la variation est privée.
// Les poids du barème appartiennent aux politiques concrètes, jamais à cette base.
class PolitiqueAttribution {
  public:
    virtual ~PolitiqueAttribution() = default;

    // Lève std::invalid_argument si la politique concrète produit une valeur hors de [0 ; 100].
    [[nodiscard]] Score score(const DemandeLogement& demande) const;

    [[nodiscard]] virtual std::string nom() const = 0;

  protected:
    // Copie protégée : on copie une politique concrète, jamais à travers la base (slicing).
    PolitiqueAttribution() = default;
    PolitiqueAttribution(const PolitiqueAttribution&) = default;
    PolitiqueAttribution& operator=(const PolitiqueAttribution&) = default;

  private:
    [[nodiscard]] virtual int calculerScore(const DemandeLogement& demande) const = 0;
};
