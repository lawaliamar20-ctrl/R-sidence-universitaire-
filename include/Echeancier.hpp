#pragma once

#include "Loyer.hpp"

#include <vector>
#include <string>

class Echeancier
{
private:
    std::vector<Loyer> loyers_;

public:
    void emettre(const Loyer& loyer);

    void payer(const std::string& matricule,
               const Mois& mois,
               const Montant& montant);

    [[nodiscard]] std::vector<Loyer> impayes(const Mois& mois) const;

    [[nodiscard]] std::size_t nombreLoyers() const noexcept;

    // Tous les loyers, pour la sauvegarde.
    [[nodiscard]] const std::vector<Loyer>& loyers() const noexcept { return loyers_; }
};
