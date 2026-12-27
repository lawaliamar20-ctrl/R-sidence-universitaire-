#include <iostream>
#include <stdexcept>
#include <string>

#include "chambre.hpp"
#include "batiment.hpp"
#include "residence.hpp"
#include "csv.hpp"

void verifier(bool condition, const std::string& message)
{
    if (!condition)
        throw std::runtime_error(message);
}

int main()
{
    try
    {
        // 1. Creer une residence avec deux batiments
        Residence residence("Residence Test", "Niamey");

        verifier(residence.ajouterBatiment(Batiment("A")),
                 "Impossible d'ajouter le batiment A");

        verifier(residence.ajouterBatiment(Batiment("B")),
                 "Impossible d'ajouter le batiment B");

        // 2. Creer trois chambres
        Chambre c1(101, TypeChambre::Simple, EtatChambre::Libre);
        Chambre c2(102, TypeChambre::Double, EtatChambre::Libre);
        Chambre c3(201, TypeChambre::Double, EtatChambre::Libre);

        // 3. Ajouter les occupants
        verifier(c1.ajouterOccupant("ETU001"),
                 "Impossible d'ajouter ETU001");

        verifier(c2.ajouterOccupant("ETU002"),
                 "Impossible d'ajouter ETU002");

        verifier(c3.ajouterOccupant("ETU003"),
                 "Impossible d'ajouter ETU003");

        verifier(c3.ajouterOccupant("ETU004"),
                 "Impossible d'ajouter ETU004");

        // 4. Ajouter les chambres aux bons batiments
        verifier(residence.ajouterChambre("A", c1),
                 "Impossible d'ajouter la chambre 101");

        verifier(residence.ajouterChambre("A", c2),
                 "Impossible d'ajouter la chambre 102");

        verifier(residence.ajouterChambre("B", c3),
                 "Impossible d'ajouter la chambre 201");

        // 5. Sauvegarder les chambres
        verifier(csv::sauvegarderChambres(
                    residence,
                    "donnees/chambres.csv"),
                 "Echec de la sauvegarde CSV");

        std::cout << "[OK] Sauvegarde CSV\n";

        // 6. Creer une nouvelle residence vide
        Residence residenceRechargee("Residence Rechargee", "Niamey");

        verifier(residenceRechargee.ajouterBatiment(Batiment("A")),
                 "Impossible de creer le batiment A");

        verifier(residenceRechargee.ajouterBatiment(Batiment("B")),
                 "Impossible de creer le batiment B");

        // 7. Charger les chambres
        verifier(csv::chargerChambres(
                    residenceRechargee,
                    "donnees/chambres.csv"),
                 "Echec du chargement CSV");

        std::cout << "[OK] Chargement CSV\n";

        // 8. Verifier les chambres
        verifier(residenceRechargee.getNombreChambres() == 3,
                 "Nombre de chambres incorrect");

        const Chambre* chambre101 =
            residenceRechargee.rechercherChambre(101);

        const Chambre* chambre102 =
            residenceRechargee.rechercherChambre(102);

        const Chambre* chambre201 =
            residenceRechargee.rechercherChambre(201);

        verifier(chambre101 != nullptr &&
                 chambre102 != nullptr &&
                 chambre201 != nullptr,
                 "Une chambre est introuvable");

        // 9. Verifier les occupants
        verifier(chambre101->getOccupants().at(0) == "ETU001",
                 "Occupant chambre 101 incorrect");

        verifier(chambre102->getOccupants().at(0) == "ETU002",
                 "Occupant chambre 102 incorrect");

        verifier(chambre201->getNombreOccupants() == 2,
                 "Nombre d'occupants chambre 201 incorrect");

        verifier(chambre201->getOccupants().at(0) == "ETU003",
                 "Premier occupant chambre 201 incorrect");

        verifier(chambre201->getOccupants().at(1) == "ETU004",
                 "Deuxieme occupant chambre 201 incorrect");

        // 10. Verifier l'appartenance aux batiments
        const Batiment* batimentA =
            residenceRechargee.rechercherBatiment("A");

        const Batiment* batimentB =
            residenceRechargee.rechercherBatiment("B");

        verifier(batimentA != nullptr && batimentB != nullptr,
                 "Batiment introuvable");

        verifier(batimentA->getNombreChambres() == 2,
                 "Nombre de chambres du batiment A incorrect");

        verifier(batimentB->getNombreChambres() == 1,
                 "Nombre de chambres du batiment B incorrect");

        std::cout << "[OK] Chambres et occupants restaures\n";
        std::cout << "[OK] Repartition entre batiments\n";

        std::cout << "\nTOUS LES TESTS CSV SONT REUSSIS !\n";
    }
    catch (const std::exception& erreur)
    {
        std::cerr << "[ECHEC] " << erreur.what() << '\n';
        return 1;
    }

    return 0;
}