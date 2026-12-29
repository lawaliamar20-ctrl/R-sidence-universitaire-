#pragma once

#include <compare>
#include <iosfwd>
/**
 * Rôle :
 * Représenter un mois et une année valides afin de gérer
 * les échéances et les périodes de paiement.
 *
 * Invariant :
 * L'année est supérieure ou égale à 1 et le mois est compris
 * entre 1 et 12.
 */
class Mois {
  private:
    int annee_;
    unsigned int mois_;

  public:
    // Un Mois doit représenter une date valide.
    Mois(int annee, unsigned int mois);

    [[nodiscard]] int annee() const noexcept;
    [[nodiscard]] unsigned int mois() const noexcept;

    [[nodiscard]] Mois suivant() const;

    auto operator<=>(const Mois&) const = default;

    friend std::ostream& operator<<(std::ostream& os, const Mois& mois);
};
