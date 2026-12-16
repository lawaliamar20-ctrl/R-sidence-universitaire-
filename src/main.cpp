#include "Etudiant.hpp"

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

    } catch (const std::exception& erreur) {
        std::cerr << "Erreur : " << erreur.what() << '\n';
        return 1;
    }

    return 0;
}
