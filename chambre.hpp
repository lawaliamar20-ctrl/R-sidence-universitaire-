#pragma once
#include <string>

enum class TypeChambre
{
    Simple,
    Double
};

enum class EtatChambre
{
    Libre,
    Occupee,
    Maintenance
};

class Chambre
{
private:
    int numero;
    TypeChambre type;
    int capacite;
    EtatChambre etat;

public:
    Chambre(
        int numero,
        TypeChambre type,
        int capacite,
        EtatChambre etat
    );

    int getNumero() const;

    TypeChambre getType() const;

    int getCapacite() const;

    EtatChambre getEtat() const;

    void setEtat(EtatChambre nouvelEtat);
};
