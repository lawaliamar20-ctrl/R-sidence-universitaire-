#pragma once
#include "batiment.hpp"
#include <string>
#include <vector>

class Residence {
  private:
    std::string nom;
    std::string adresse;
    std::vector<Batiment> batiments;

  public:
    Residence(std::string nom, std::string adresse);

    [[nodiscard]] std::string getNom() const;
    [[nodiscard]] std::string getAdresse() const;

    bool ajouterBatiment(const Batiment& batiment);

    bool ajouterChambre(const std::string& nomBatiment, const Chambre& chambre);

    bool supprimerBatiment(const std::string& nom);

    Batiment* rechercherBatiment(const std::string& nom);

    [[nodiscard]] const Batiment* rechercherBatiment(const std::string& nom) const;

    Chambre* rechercherChambre(int numero);
    [[nodiscard]] const Chambre* rechercherChambre(int numero) const;

    [[nodiscard]] int getNombreBatiments() const;

    [[nodiscard]] int getNombreChambres() const;

    [[nodiscard]] int getNombrePlacesDisponibles() const;

    [[nodiscard]] int getNombreOccupants() const;

    [[nodiscard]] double getTauxOccupation() const;

    [[nodiscard]] const std::vector<Batiment>& getBatiments() const;
};
