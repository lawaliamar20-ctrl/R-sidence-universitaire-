#pragma once

#include "Mois.hpp"

#include <iosfwd>
#include <string>

// Rôle : décision d'attribution, enregistrée une fois prise (objet valeur, immuable).
// Elle dit QUI (matricule), OÙ (numéro de chambre), à quel rang du classement
// et à partir de quel mois. L'occupation courante d'une chambre reste connue de Chambre.
// Invariants : matricule non vide ; numeroChambre >= 1 ; rang >= 1.
class Attribution {
  public:
    // Lève std::invalid_argument si un invariant n'est pas respecté.
    Attribution(const std::string& matricule, int numeroChambre, int rang, const Mois& entree);

    [[nodiscard]] const std::string& matricule() const noexcept {
        return matricule_;
    }
    [[nodiscard]] int numeroChambre() const noexcept {
        return numeroChambre_;
    }
    [[nodiscard]] int rang() const noexcept {
        return rang_;
    }
    [[nodiscard]] const Mois& entree() const noexcept {
        return entree_;
    }

    friend bool operator==(const Attribution&, const Attribution&) = default;
    friend std::ostream& operator<<(std::ostream& flux, const Attribution& attribution);

  private:
    std::string matricule_;
    int numeroChambre_;
    int rang_;
    Mois entree_;
};
