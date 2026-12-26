#include "Attribution.hpp"

#include <ostream>
#include <stdexcept>

Attribution::Attribution(const std::string& matricule, int numeroChambre, int rang,
                         const Mois& entree)
    : matricule_{matricule}, numeroChambre_{numeroChambre}, rang_{rang}, entree_{entree}
{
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

std::ostream& operator<<(std::ostream& flux, const Attribution& attribution)
{
    return flux << attribution.matricule_ << " -> chambre " << attribution.numeroChambre_
                << " (rang " << attribution.rang_ << ", entree " << attribution.entree_ << ')';
}
