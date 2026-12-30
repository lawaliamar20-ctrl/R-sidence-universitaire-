#include "Attribution.hpp"

#include <ostream>
#include <stdexcept>
#include <utility>

// Exception justifiee : ordre fixe et documente, chaque valeur est validee
// NOLINTNEXTLINE(bugprone-easily-swappable-parameters)
Attribution::Attribution(std::string matricule, int numeroChambre, int rang, const Mois& entree)
    : matricule_{std::move(matricule)}, numeroChambre_{numeroChambre}, rang_{rang},
      entree_{entree} {
    if (matricule_.empty()) {
        throw std::invalid_argument("Attribution : le matricule ne peut pas etre vide.");
    }
    if (numeroChambre_ < 1) {
        throw std::invalid_argument("Attribution : le numero de chambre doit etre positif.");
    }
    if (rang_ < 1) {
        throw std::invalid_argument("Attribution : le rang doit etre positif.");
    }
}

std::ostream& operator<<(std::ostream& flux, const Attribution& attribution) {
    return flux << attribution.matricule_ << " -> chambre " << attribution.numeroChambre_
                << " (rang " << attribution.rang_ << ", entree " << attribution.entree_ << ')';
}
