#include <iostream>
#include <cmath>
#include <stdexcept>
#include "../chambre.hpp"
#include "../batiment.hpp"
#include "../residence.hpp"

void verifier(bool condition, const char* message)
{
    if (!condition)
        throw std::runtime_error(message);
}

int main()
{
    try
    {
        // TEST 1 : Chambre double a moitie occupee
        Chambre chambre(101, TypeChambre::Double, EtatChambre::Libre);

        verifier(chambre.ajouterOccupant("ETU001"),
                 "Premier occupant refuse");

        verifier(chambre.getNombreOccupants() == 1,
                 "Nombre d'occupants incorrect");

        verifier(chambre.estDisponible(),
                 "Chambre double a moitie occupee indisponible");

        std::cout << "[OK] Chambre a moitie occupee\n";

        // TEST 2 : Troisieme occupant refuse
        verifier(chambre.ajouterOccupant("ETU002"),
                 "Deuxieme occupant refuse");

        verifier(!chambre.ajouterOccupant("ETU003"),
                 "Troisieme occupant accepte");

        std::cout << "[OK] Troisieme occupant refuse\n";

        // TEST 3 : Matricule en double refuse
        verifier(!chambre.ajouterOccupant("ETU001"),
                 "Matricule en double accepte");

        std::cout << "[OK] Matricule en double refuse\n";

        // TEST 4 : Numero de chambre en double
        Batiment b1("A");
        Batiment b2("B");

        Chambre c1(201, TypeChambre::Simple, EtatChambre::Libre);
        Chambre c2(201, TypeChambre::Double, EtatChambre::Libre);

        verifier(b1.ajouterChambre(c1),
                 "Ajout chambre b1 impossible");

        verifier(b2.ajouterChambre(c2),
                 "Ajout chambre b2 impossible");

        Residence residence("Residence A", "Niamey");

        verifier(residence.ajouterBatiment(b1),
                 "Ajout batiment A impossible");

        verifier(!residence.ajouterBatiment(b2),
                 "Numero de chambre en double accepte");

        std::cout << "[OK] Numero en double refuse\n";

        // TEST 5 : Taux d'occupation exact
        Residence residence2("Residence B", "Niamey");

        Batiment batiment("C");

        Chambre simple(301, TypeChambre::Simple, EtatChambre::Libre);
        Chambre doubleChambre(302, TypeChambre::Double, EtatChambre::Libre);

        verifier(simple.ajouterOccupant("ETU010"),
                 "Occupation chambre simple impossible");

        verifier(batiment.ajouterChambre(simple),
                 "Ajout chambre simple impossible");

        verifier(batiment.ajouterChambre(doubleChambre),
                 "Ajout chambre double impossible");

        verifier(residence2.ajouterBatiment(batiment),
                 "Ajout batiment impossible");

        verifier(std::abs(residence2.getTauxOccupation() - 33.333333) < 0.001,
                 "Taux d'occupation incorrect");

        std::cout << "[OK] Taux d'occupation exact\n";

        std::cout << "\nTOUS LES TESTS DU MEMBRE 1 SONT REUSSIS !\n";
    }
    catch (const std::exception& erreur)
    {
        std::cerr << "[ECHEC] " << erreur.what() << '\n';
        return 1;
    }

    return 0;
}