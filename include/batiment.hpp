#pragma once

#include "chambre.hpp"
#include <string>
#include <vector>

class Batiment {
  private:
    std::string nom;
    std::vector<Chambre> chambres;

  public:
    explicit Batiment(const std::string& nom);

    std::string getNom() const;

    bool ajouterChambre(const Chambre& chambre);

    bool supprimerChambre(int numero);

    Chambre* rechercherChambre(int numero);

    const Chambre* rechercherChambre(int numero) const;

    int getNombreChambres() const;

    int getNombreChambresDisponibles() const;

    int getNombrePlacesDisponibles() const;

    const std::vector<Chambre>& getChambres() const;
};
