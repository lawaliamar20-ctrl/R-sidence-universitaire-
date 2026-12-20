#include "Montant.hpp"

#include <limits>
#include <ostream>
#include <stdexcept>

Montant::Montant(long long valeur)
    : valeur_(valeur)
{
    if (valeur_ < 0)
    {
        throw std::invalid_argument("Un montant ne peut pas etre negatif.");
    }
}

long long Montant::valeur() const noexcept
{
    return valeur_;
}

Montant& Montant::operator+=(const Montant& autre)
{
    if (autre.valeur_ > std::numeric_limits<long long>::max() - valeur_)
    {
        throw std::overflow_error("Depassement lors de l'addition des montants.");
    }

    valeur_ += autre.valeur_;
    return *this;
}

Montant& Montant::operator-=(const Montant& autre)
{
    if (autre.valeur_ > valeur_)
    {
        throw std::underflow_error("Le resultat d'une soustraction ne peut pas etre negatif.");
    }

    valeur_ -= autre.valeur_;
    return *this;
}

Montant operator+(Montant gauche, const Montant& droite)
{
    gauche += droite;
    return gauche;
}

Montant operator-(Montant gauche, const Montant& droite)
{
    gauche -= droite;
    return gauche;
}

std::ostream& operator<<(std::ostream& os, const Montant& montant)
{
    return os << montant.valeur_ << " FCFA";
}
