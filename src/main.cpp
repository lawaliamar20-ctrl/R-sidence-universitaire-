#include "Etudiant.hpp"
#include "DemandeLogement.hpp"
#include "SituationSociale.hpp"
#include "CsvLogement.hpp"

#include <iostream>
#include <stdexcept>

int main()
{
    std::cout << "===== RESIDENCE UNIVERSITAIRE =====\n\n";

    std::cout << "--- DEMANDE DE LOGEMENT ---\n";

    DemandeLogement demande{
        "ETU001",
        25,
        SituationSociale::Modeste,
        15,
        1,
        TypeChambre::Simple,
        true,
        true
    };

    std::cout << "Matricule : " << demande.matricule() << '\n';
    std::cout << "Distance : " << demande.distanceKm() << " km\n";
    std::cout << "Situation sociale : "
              << versTexte(demande.situationSociale()) << '\n';
    std::cout << "Moyenne : " << demande.moyenne() << "/20\n";
    std::cout << "Numero de depot : " << demande.numeroDepot() << '\n';

    std::cout << "Type de chambre : "
              << (demande.typeChambre() == TypeChambre::Simple
                      ? "Simple" : "Double") << '\n';

    std::cout << "Boursier : "
              << (demande.boursier() ? "Oui" : "Non") << '\n';

    std::cout << "Domicile hors region : "
              << (demande.domicileHorsRegion() ? "Oui" : "Non") << '\n';

    std::cout << "\n--- TESTS DES CAS INVALIDES ---\n";

    try {
        DemandeLogement testDistance{
            "ETU002", -5, SituationSociale::Modeste, 12, 2,
            TypeChambre::Simple, false, true
        };
    } catch (const std::invalid_argument&) {
        std::cout << "Refus de la distance negative : OK\n";
    }

    try {
        DemandeLogement testMoyenne{
            "ETU002", 10, SituationSociale::Modeste, 21, 2,
            TypeChambre::Simple, false, true
        };
    } catch (const std::invalid_argument&) {
        std::cout << "Refus de la moyenne invalide : OK\n";
    }

    std::cout << "\n===== FIN DU PROGRAMME =====\n";

    return 0;
}
