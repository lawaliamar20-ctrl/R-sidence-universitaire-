#include "Etudiant.hpp"
#include "DemandeLogement.hpp"
#include "Mois.hpp"
#include "Montant.hpp"
#include "SituationSociale.hpp"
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
    etudiant.getMatricule(),
    25,
    SituationSociale::Modeste,
    15,
    1
};

std::cout << "\n--- TEST DE LA CLASSE DEMANDE LOGEMENT ---\n";

std::cout << "Matricule : " << demande.matricule() << '\n';
std::cout << "Distance : " << demande.distanceKm() << " km\n";
std::cout << "Situation sociale : "
          << versTexte(demande.situationSociale()) << '\n';
std::cout << "Moyenne : " << demande.moyenne() << "/20\n";
std::cout << "Numero de depot : " << demande.numeroDepot() << '\n';std::cout << "\n--- TESTS DES CAS INVALIDES ---\n";

// Test 1 : distance negative
try {
    DemandeLogement test{
        "ETU002", -5, SituationSociale::Modeste, 12, 2
    };
} catch (const std::invalid_argument&) {
    std::cout << "Refus de la distance negative : OK\n";
}

// Test 2 : moyenne superieure a 20
try {
    DemandeLogement test{
        "ETU002", 10, SituationSociale::Modeste, 21, 2
    };
} catch (const std::invalid_argument&) {
    std::cout << "Refus de la moyenne superieure a 20 : OK\n";
}

// Test 3 : numero de depot invalide
try {
    DemandeLogement test{
        "ETU002", 10, SituationSociale::Modeste, 12, 0
    };
} catch (const std::invalid_argument&) {
    std::cout << "Refus du numero de depot invalide : OK\n";
}

// Test 4 : situation sociale inconnue
try {
    DemandeLogement test{
        "ETU002", 10, static_cast<SituationSociale>(99), 12, 2
    };
} catch (const std::invalid_argument&) {
    std::cout << "Refus de la situation sociale inconnue : OK\n";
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
    } catch (const std::exception& erreur) {
        std::cerr << "Erreur : " << erreur.what() << '\n';
        return 1;
    }
    return 0;
}

