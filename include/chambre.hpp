#pragma once
#include "TypeChambre.hpp"
#include <string>
#include <vector>

enum class EtatChambre { Libre, Occupee, Maintenance };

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
    // Permettent de consulter les informations de la chambre sans permettre la modification directe.
    int getNumero() const;
    TypeChambre getType() const;
    int getCapacite() const;
    int getNombreOccupants() const;
    const std::vector<std::string>& getOccupants() const;
    EtatChambre getEtat() const;

    // ==================================================
    // MODIFICATION DE L'ETAT DE LA CHAMBRE
    // ==================================================
    void setEtat(EtatChambre nouvelEtat);

    // ==================================================
    // VERIFICATION DE LA DISPONIBILITE
    // ==================================================
    bool estPleine() const;
    bool estDisponible() const;

    // ==================================================
    // GESTION DES OCCUPANTS
    // ==================================================
    bool ajouterOccupant(const std::string& matricule);
    bool retirerOccupant(const std::string& matricule);
};
