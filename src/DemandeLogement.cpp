#include "DemandeLogement.hpp"

#include <stdexcept>

DemandeLogement::DemandeLogement(const std::string& matricule,
                                 int distanceKm,
                                 SituationSociale situationSociale,
                                 int moyenne,
                                 int numeroDepot,
                                 bool boursier,
                                 const std::string& region,
                                 const std::string& typeChambre)
    : matricule_(matricule),
      distanceKm_(distanceKm),
      situationSociale_(situationSociale),
      moyenne_(moyenne),
      numeroDepot_(numeroDepot),
      boursier_(boursier),
      region_(region),
      typeChambre_(typeChambre)
{
    if (matricule_.empty())
    {
        throw std::invalid_argument("Le matricule ne peut pas etre vide.");
    }

    (void)versTexte(situationSociale_);

    if (distanceKm_ < 0)
    {
        throw std::invalid_argument("La distance ne peut pas etre negative.");
    }

    if (moyenne_ < 0 || moyenne_ > 20)
    {
        throw std::invalid_argument("La moyenne doit etre comprise entre 0 et 20.");
    }

    if (numeroDepot_ < 1)
    {
        throw std::invalid_argument("Le numero de depot doit etre positif.");
    }

    if (region_.empty())
    {
        throw std::invalid_argument("La region ne peut pas etre vide.");
    }

    if (typeChambre_.empty())
    {
        throw std::invalid_argument("Le type de chambre ne peut pas etre vide.");
    }
}

const std::string& DemandeLogement::matricule() const noexcept
{
    return matricule_;
}

int DemandeLogement::distanceKm() const noexcept
{
    return distanceKm_;
}

SituationSociale DemandeLogement::situationSociale() const noexcept
{
    return situationSociale_;
}

int DemandeLogement::moyenne() const noexcept
{
    return moyenne_;
}

int DemandeLogement::numeroDepot() const noexcept
{
    return numeroDepot_;
}

bool DemandeLogement::boursier() const noexcept
{
    return boursier_;
}

const std::string& DemandeLogement::region() const noexcept
{
    return region_;
}

const std::string& DemandeLogement::typeChambre() const noexcept
{
    return typeChambre_;
}
