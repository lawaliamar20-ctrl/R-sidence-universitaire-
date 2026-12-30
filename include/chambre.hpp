#pragma once
#include "TypeChambre.hpp"
#include <cstdint>
#include <string>
#include <vector>

enum class EtatChambre : std::uint8_t { Libre, Occupee, Maintenance };

class Chambre {
  private:
    int numero; // Numéro permettant d'identifier la chambre
    TypeChambre type;
    int capacite;
    std::vector<std::string> occupants; // Liste des matricules des étudiants occupant la chambre.
    EtatChambre etat;

  public:
    // CONSTRUCTEUR : Initialise une chambre avec son numéro, son type et son état
    Chambre(int numero, TypeChambre type, EtatChambre etat);

    // ACCESSEURS
    // Permettent de consulter les informations de la chambre sans permettre la modification
    // directe.
    [[nodiscard]] int getNumero() const;
    [[nodiscard]] TypeChambre getType() const;
    [[nodiscard]] int getCapacite() const;
    [[nodiscard]] int getNombreOccupants() const;
    [[nodiscard]] const std::vector<std::string>& getOccupants() const;
    [[nodiscard]] EtatChambre getEtat() const;

    // ==================================================
    // MODIFICATION DE L'ETAT DE LA CHAMBRE
    // ==================================================
    void setEtat(EtatChambre nouvelEtat);

    // ==================================================
    // VERIFICATION DE LA DISPONIBILITE
    // ==================================================
    [[nodiscard]] bool estPleine() const;
    [[nodiscard]] bool estDisponible() const;

    // ==================================================
    // GESTION DES OCCUPANTS
    // ==================================================
    bool ajouterOccupant(const std::string& matricule);
    bool retirerOccupant(const std::string& matricule);
};
