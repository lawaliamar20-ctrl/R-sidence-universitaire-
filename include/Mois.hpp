#pragma once

#include <compare>
#include <iosfwd>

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
