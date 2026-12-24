#include "chambre.hpp"
#include <stdexcept>

Chambre::Chambre(int numero, TypeChambre type,
                 int capacite, int nombreOccupants,
                 EtatChambre etat)
    : numero(numero),
      type(type),
      capacite(capacite),
      nombreOccupants(nombreOccupants),
      etat(etat)
{
    if (numero <= 0)
        throw std::invalid_argument("Numero invalide");

    if (capacite != (type == TypeChambre::Simple ? 1 : 2))
        throw std::invalid_argument("Capacite incompatible avec le type");

    if (nombreOccupants < 0 || nombreOccupants > capacite)
        throw std::invalid_argument("Nombre d'occupants invalide");

    if (etat == EtatChambre::Maintenance && nombreOccupants != 0)
        throw std::invalid_argument("Chambre en maintenance avec occupants");

    if (etat != EtatChambre::Maintenance)
        this->etat = nombreOccupants == 0
            ? EtatChambre::Libre
            : EtatChambre::Occupee;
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
    return nombreOccupants;
}

EtatChambre Chambre::getEtat() const
{
    return etat;
}

void Chambre::setEtat(EtatChambre nouvelEtat)
{
    if (nouvelEtat == EtatChambre::Maintenance)
    {
        if (nombreOccupants != 0)
            throw std::logic_error("Chambre occupee");

        etat = EtatChambre::Maintenance;
        return;
    }

    etat = nombreOccupants == 0
        ? EtatChambre::Libre
        : EtatChambre::Occupee;
}

bool Chambre::estPleine() const
{
    return nombreOccupants >= capacite;
}

bool Chambre::estDisponible() const
{
    return etat != EtatChambre::Maintenance && !estPleine();
}

bool Chambre::ajouterOccupant()
{
    if (!estDisponible())
        return false;

    ++nombreOccupants;
    etat = EtatChambre::Occupee;

    return true;
}

bool Chambre::retirerOccupant()
{
    if (nombreOccupants == 0)
        return false;

    --nombreOccupants;

    if (nombreOccupants == 0)
        etat = EtatChambre::Libre;

    return true;
}