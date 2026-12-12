#include "chambre.hpp"

Chambre::Chambre(
    int numero,
    TypeChambre type,
    int capacite,
    EtatChambre etat
)
    : numero(numero),
      type(type),
      capacite(capacite),
      etat(etat)
{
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

EtatChambre Chambre::getEtat() const
{
    return etat;
}

void Chambre::setEtat(EtatChambre nouvelEtat)
{
    etat = nouvelEtat;
}