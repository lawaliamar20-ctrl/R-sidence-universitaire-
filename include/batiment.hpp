#pragma once

#include "chambre.hpp"
#include <string>
#include <vector>

class Batiment {
  private:
    std::string nom;
    std::vector<Chambre> chambres;

  public:
    explicit Batiment(std::string nom);

    [[nodiscard]] std::string getNom() const;

    bool ajouterChambre(const Chambre& chambre);

    bool supprimerChambre(int numero);

    Chambre* rechercherChambre(int numero);

    [[nodiscard]] const Chambre* rechercherChambre(int numero) const;

    [[nodiscard]] int getNombreChambres() const;

    [[nodiscard]] int getNombreChambresDisponibles() const;

    [[nodiscard]] int getNombrePlacesDisponibles() const;

    [[nodiscard]] const std::vector<Chambre>& getChambres() const;
};
