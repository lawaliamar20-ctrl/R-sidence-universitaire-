#pragma once

#include "Echeancier.hpp"
#include "Mois.hpp"
#include "Montant.hpp"
#include "residence.hpp"

#include <string>
#include <vector>

// Rôle : calculer des chiffres de synthèse. Ces fonctions calculent, elles n'affichent rien :
// l'affichage est séparé pour que le calcul puisse être vérifié seul.
namespace statistique {

// Occupation d'un bâtiment. Toutes les chambres comptent, y compris celles en maintenance
// (même convention que Residence::getTauxOccupation).
struct OccupationBatiment {
    std::string batiment;
    int places;
    int occupees;

    // Pourcentage entre 0 et 100 ; 0 si le bâtiment n'a aucune place (pas de division par zéro).
    [[nodiscard]] double taux() const noexcept;
};

// Bilan des loyers non soldés d'un mois.
struct BilanImpayes {
    int nombre;          // loyers non soldés
    int nombrePartiels;  // parmi eux, ceux dont une partie a déjà été payée
    Montant total;       // somme des restes à payer
};

// Un élément par bâtiment, dans l'ordre de la résidence.
[[nodiscard]] std::vector<OccupationBatiment> occupationParBatiment(const Residence& residence);

[[nodiscard]] BilanImpayes bilanImpayes(const Echeancier& echeancier, const Mois& mois);

} // namespace statistique
