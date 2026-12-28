#pragma once

#include "Montant.hpp"
#include "Mois.hpp"

#include <string>
/**
 * Rôle :
 * Représenter le loyer d'un étudiant pour un mois donné,
 * suivre les paiements effectués et calculer le reste à payer.
 *
 * Invariant :
 * Le matricule est non vide, le montant payé ne dépasse jamais
 * le montant dû et les montants sont non négatifs.
 */
class Loyer
{
private:
    std::string matricule_;
    Mois mois_;
    Montant montantDu_;
    Montant montantPaye_;

public:
    Loyer(const std::string& matricule,
          const Mois& mois,
          const Montant& montantDu);

    [[nodiscard]] const std::string& matricule() const noexcept;
    [[nodiscard]] const Mois& mois() const noexcept;
    [[nodiscard]] const Montant& montantDu() const noexcept;
    [[nodiscard]] const Montant& montantPaye() const noexcept;

    [[nodiscard]] Montant impaye() const;
    [[nodiscard]] bool estSolde() const noexcept;

    void payer(const Montant& montant);
};
