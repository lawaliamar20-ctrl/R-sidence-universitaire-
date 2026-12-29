#pragma once

#include <compare>
#include <iosfwd>

// Rôle : note d'une demande de logement, produite par une politique d'attribution.
// Invariant : minimum <= valeur() <= maximum, vrai pendant toute la vie de l'objet.
class Score {
  public:
    static constexpr int minimum{0};
    static constexpr int maximum{100};

    // Lève std::invalid_argument si valeur est hors de [minimum ; maximum].
    explicit Score(int valeur);

    [[nodiscard]] int valeur() const {
        return valeur_;
    }

    friend auto operator<=>(const Score&, const Score&) = default;
    friend std::ostream& operator<<(std::ostream& flux, const Score& score);

  private:
    int valeur_;
};
