#pragma once

#include <cstdint>
#include <iosfwd>
#include <string>
enum class TypeEtat : std::uint8_t { Entree, Sortie };
/**
 * Rôle :
 * Représenter un état des lieux d'entrée ou de sortie
 * d'un étudiant dans une chambre de résidence universitaire.
 *
 * Invariant :
 * Le type est Entree ou Sortie, le matricule est non vide,
 * le numéro de chambre est positif et les observations
 * ne sont pas vides.
 */
class EtatDesLieux {
  private:
    TypeEtat type_;
    std::string matricule_;
    int numeroChambre_;
    std::string observations_;

  public:
    EtatDesLieux(TypeEtat type, std::string matricule, int numeroChambre, std::string observations);

    [[nodiscard]] TypeEtat type() const noexcept;
    [[nodiscard]] const std::string& matricule() const noexcept;
    [[nodiscard]] int numeroChambre() const noexcept;
    [[nodiscard]] const std::string& observations() const noexcept;
    friend std::ostream& operator<<(std::ostream& os, const EtatDesLieux& etat);
};
