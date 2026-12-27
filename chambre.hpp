#pragma once
#include <string>
#include <vector>
#include "TypeChambre.hpp"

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
    std::vector<std::string> occupants;
    EtatChambre etat;

public:
    Chambre(int numero, TypeChambre type,
            EtatChambre etat);

    int getNumero() const;
    TypeChambre getType() const;
    int getCapacite() const;
    int getNombreOccupants() const;
    const std::vector<std::string>& getOccupants() const;
    EtatChambre getEtat() const;

    void setEtat(EtatChambre nouvelEtat);

    bool estPleine() const;
    bool estDisponible() const;

    bool ajouterOccupant(const std::string& matricule);
    bool retirerOccupant(const std::string& matricule);
};