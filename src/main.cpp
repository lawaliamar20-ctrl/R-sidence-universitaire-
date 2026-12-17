#include "Etudiant.hpp"
#include "DemandeLogement.hpp"
#include "Mois.hpp"
#include "Montant.hpp"

#include <stdexcept>
#include <iostream>
#include <exception>

int main()
{
    try {
        Etudiant etudiant{"ETU001", "Nassroullah", "Amar"};

        etudiant.completerInformations(
            "Informatique",
            "Licence 2",
            "90000000"
        );

        etudiant.modifierMoyenne(15.5);
        etudiant.afficherInformations();

        DemandeLogement demande{
            "DEM001",
            etudiant.getMatricule(),
            "16/12/2026",
            "Demande d'hebergement universitaire"
        };

        demande.afficherDemande();
        // Test de l'acceptation
demande.accepter();
demande.afficherDemande();

// Test du refus
demande.refuser();
demande.afficherDemande();
    } catch (const std::exception& erreur) {
        std::cerr << "Erreur : " << erreur.what() << '\n';
        return 1;
    }
std::cout << "\n--- TEST DE LA CLASSE MOIS ---\n";

Mois mois(2026, 12);

std::cout << "Mois actuel : " << mois << '\n';
std::cout << "Mois suivant : " << mois.suivant() << '\n';

Mois autreMois(2027, 1);

std::cout << "Comparaison : "
          << (mois.suivant() == autreMois ? "OK" : "ERREUR")
          << '\n';

try {
    Mois invalide(2026, 13);
} catch (const std::invalid_argument&) {
    std::cout << "Validation du mois invalide : OK\n";
}
    std::cout << "\n--- TEST DE LA CLASSE MONTANT ---\n";

    Montant montant1(10000);
    Montant montant2(5000);

    std::cout << "Montant 1 : " << montant1 << '\n';
    std::cout << "Montant 2 : " << montant2 << '\n';

    std::cout << "Addition : "
              << montant1 + montant2 << '\n';

    std::cout << "Soustraction : "
              << montant1 - montant2 << '\n';

    std::cout << "Comparaison : "
              << (montant1 > montant2 ? "OK" : "ERREUR")
              << '\n';

    try {
        Montant invalide(-500);
    } catch (const std::invalid_argument&) {
        std::cout << "Refus du montant negatif : OK\n";
    }

    try {
        (void)(montant2 - montant1);
    } catch (const std::underflow_error&) {
        std::cout << "Refus de la soustraction negative : OK\n";
    }
    return 0;
}

