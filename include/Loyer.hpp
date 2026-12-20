#pragma once

#include "Montant.hpp"
#include "Mois.hpp"

#include <string>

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
