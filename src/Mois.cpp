#include "Mois.hpp"

#include <ostream>
#include <stdexcept>

// Exception justifiee : ordre fixe et documente, chaque valeur est validee
// NOLINTNEXTLINE(bugprone-easily-swappable-parameters)
Mois::Mois(int annee, unsigned int mois) : annee_(annee), mois_(mois) {
    if (annee_ < 1) {
        throw std::invalid_argument("L'annee doit etre positive.");
    }

    if (mois_ < 1 || mois_ > 12) {
        throw std::invalid_argument("Le mois doit etre compris entre 1 et 12.");
    }
}

int Mois::annee() const noexcept {
    return annee_;
}

unsigned int Mois::mois() const noexcept {
    return mois_;
}

Mois Mois::suivant() const {
    if (mois_ == 12) {
        return {annee_ + 1, 1};
    }

    return {annee_, mois_ + 1};
}

std::ostream& operator<<(std::ostream& os, const Mois& mois) {
    return os << mois.annee_ << '/' << mois.mois_;
}
