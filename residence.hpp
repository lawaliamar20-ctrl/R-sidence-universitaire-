#pragma once
#include <string>
#include <vector>
#include "batiment.hpp"

class Residence
{
private:
    std::string nom;
    std::string adresse;
    std::vector<Batiment> batiments;

public:
    Residence(const std::string& nom,
              const std::string& adresse);

    std::string getNom() const;
    std::string getAdresse() const;

    bool ajouterBatiment(const Batiment& batiment);

    bool supprimerBatiment(const std::string& nom);

    Batiment* rechercherBatiment(const std::string& nom);

    const Batiment* rechercherBatiment(
        const std::string& nom) const;

    int getNombreBatiments() const;

    int getNombreChambres() const;

    int getNombrePlacesDisponibles() const;

    int getNombreOccupants() const;

    double getTauxOccupation() const;

    const std::vector<Batiment>& getBatiments() const;
};
