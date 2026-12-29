#pragma once

#include <compare>
#include <iosfwd>
/**
 * Rôle :
 * Représenter un montant monétaire en FCFA et permettre
 * les opérations arithmétiques ainsi que les comparaisons.
 *
 * Invariant :
 * Le montant est toujours non négatif.
 * Les additions ne provoquent pas de dépassement et
 * les soustractions ne produisent pas de résultat négatif.
 */
class Montant {
  private:
    long long valeur_;

  public:
    // Un montant ne peut jamais être négatif.
    explicit Montant(long long valeur);

    [[nodiscard]] long long valeur() const noexcept;

    Montant& operator+=(const Montant& autre);
    Montant& operator-=(const Montant& autre);

    auto operator<=>(const Montant& autre) const = default;

    friend Montant operator+(Montant gauche, const Montant& droite);
    friend Montant operator-(Montant gauche, const Montant& droite);

    friend std::ostream& operator<<(std::ostream& os, const Montant& montant);
};

static_assert(sizeof(Montant) == sizeof(long long));
