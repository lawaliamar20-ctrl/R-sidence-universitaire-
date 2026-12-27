#include "chambre.hpp"
#include <algorithm>
#include <stdexcept>

Chambre::Chambre(int pNumero, TypeChambre pType, EtatChambre pEtat)
    : numero(pNumero),
      type(pType),
      capacite(pType == TypeChambre::Simple ? 1 : 2),
      etat(pEtat)
{
    if (numero <= 0)
        throw std::invalid_argument("Numero de chambre invalide");

    if (etat == EtatChambre::Occupee)
        throw std::invalid_argument(
            "Une nouvelle chambre ne peut pas etre occupee sans matricule"
        );
}

int Chambre::getNumero() const
{
    return numero;
}

TypeChambre Chambre::getType() const
{
    return type;
}

int Chambre::getCapacite() const
{
    return capacite;
}

int Chambre::getNombreOccupants() const
{
    return static_cast<int>(occupants.size());
}

const std::vector<std::string>& Chambre::getOccupants() const
{
    return occupants;
}

EtatChambre Chambre::getEtat() const
{
    return etat;
}

void Chambre::setEtat(EtatChambre nouvelEtat)
{
    if (nouvelEtat == EtatChambre::Maintenance)
    {
        if (!occupants.empty())
            throw std::logic_error(
                "Impossible de mettre une chambre occupee en maintenance"
            );

        etat = EtatChambre::Maintenance;
        return;
    }

    etat = occupants.empty()
        ? EtatChambre::Libre
        : EtatChambre::Occupee;
}

bool Chambre::estPleine() const
{
    return getNombreOccupants() >= capacite;
}

bool Chambre::estDisponible() const
{
    return etat != EtatChambre::Maintenance && !estPleine();
}

bool Chambre::ajouterOccupant(const std::string& matricule)
{
    if (matricule.empty() || !estDisponible())
        return false;

    if (std::find(occupants.begin(), occupants.end(), matricule)
        != occupants.end())
        return false;

    occupants.push_back(matricule);
    etat = EtatChambre::Occupee;

    return true;
}

bool Chambre::retirerOccupant(const std::string& matricule)
{
    auto it = std::find(
        occupants.begin(),
        occupants.end(),
        matricule
    );

    if (it == occupants.end())
        return false;

    occupants.erase(it);

    if (occupants.empty())
        etat = EtatChambre::Libre;

    return true;
}