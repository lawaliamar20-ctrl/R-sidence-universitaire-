#pragma once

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
    int nombreOccupants;
    EtatChambre etat;

public:
    Chambre(int numero, TypeChambre type,
            int capacite, int nombreOccupants,
            EtatChambre etat);

    int getNumero() const;
    TypeChambre getType() const;
    int getCapacite() const;
    int getNombreOccupants() const;
    EtatChambre getEtat() const;

    void setEtat(EtatChambre nouvelEtat);

    bool estPleine() const;
    bool estDisponible() const;

    bool ajouterOccupant();
    bool retirerOccupant();
};