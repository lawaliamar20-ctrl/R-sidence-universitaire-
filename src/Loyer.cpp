#include "Loyer.hpp"

#include <stdexcept>

Loyer::Loyer(const std::string& matricule,
             const Mois& mois,
             const Montant& montantDu)
    : matricule_(matricule),
      mois_(mois),
      montantDu_(montantDu),
      montantPaye_(0)
{
    if (matricule_.empty())
    {
        throw std::invalid_argument("Le matricule ne peut pas etre vide.");
    }
}

const std::string& Loyer::matricule() const noexcept
{
    return matricule_;
}

const Mois& Loyer::mois() const noexcept
{
    return mois_;
}

const Montant& Loyer::montantDu() const noexcept
{
    return montantDu_;
}

const Montant& Loyer::montantPaye() const noexcept
{
    return montantPaye_;
}

Montant Loyer::impaye() const
{
    return montantDu_ - montantPaye_;
}

bool Loyer::estSolde() const noexcept
{
    return montantPaye_ == montantDu_;
}

void Loyer::payer(const Montant& montant)
{
    if (montant > impaye())
    {
        throw std::invalid_argument(
            "Le paiement depasse le montant restant a payer."
        );
    }

    montantPaye_ += montant;
}

