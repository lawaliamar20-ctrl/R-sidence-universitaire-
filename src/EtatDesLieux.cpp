#include "EtatDesLieux.hpp"

#include <ostream>
#include <stdexcept>

EtatDesLieux::EtatDesLieux(
    TypeEtat type,
    const std::string& matricule,
    int numeroChambre,
    const std::string& observations
)
    : type_(type),
      matricule_(matricule),
      numeroChambre_(numeroChambre),
      observations_(observations)
{
    if (type_ != TypeEtat::Entree && type_ != TypeEtat::Sortie)
    {
        throw std::invalid_argument("Type d'etat des lieux invalide.");
    }

    if (matricule_.empty())
    {
        throw std::invalid_argument("Le matricule ne peut pas etre vide.");
    }

    if (numeroChambre_ <= 0)
    {
        throw std::invalid_argument("Le numero de chambre doit etre positif.");
    }

    if (observations_.empty())
    {
        throw std::invalid_argument("Les observations ne peuvent pas etre vides.");
    }
}

TypeEtat EtatDesLieux::type() const noexcept
{
    return type_;
}

const std::string& EtatDesLieux::matricule() const noexcept
{
    return matricule_;
}

int EtatDesLieux::numeroChambre() const noexcept
{
    return numeroChambre_;
}

const std::string& EtatDesLieux::observations() const noexcept
{
    return observations_;
}

std::ostream& operator<<(std::ostream& os, const EtatDesLieux& etat)
{
    const char* typeTexte =
        etat.type() == TypeEtat::Entree ? "Entree" : "Sortie";

    os << "Type : " << typeTexte
       << "\nMatricule : " << etat.matricule()
       << "\nChambre : " << etat.numeroChambre()
       << "\nObservations : " << etat.observations();

    return os;
}
