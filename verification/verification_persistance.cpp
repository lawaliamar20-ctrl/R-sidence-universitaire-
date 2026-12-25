#include "CsvLogement.hpp"
#include "SituationSociale.hpp"
#include "chambre.hpp"

#include <iostream>
#include <stdexcept>
#include <vector>

int main()
{
    try {
        std::cout << "===== TEST DE PERSISTANCE CSV =====\n";

        // Création d'une demande
        std::vector<DemandeLogement> demandesOriginales;

        demandesOriginales.emplace_back(
            "ETU001",
            25,
            SituationSociale::Modeste,
            15,
            1,
            TypeChambre::Simple,
            true,
            true
        );

        // Sauvegarde
        sauvegarderDemandes("test_demandes.csv", demandesOriginales);

        // Rechargement
        const auto demandesChargees =
            chargerDemandes("test_demandes.csv");

        if (demandesChargees.size() != 1) {
            throw std::runtime_error("Nombre de demandes incorrect.");
        }

        const auto& demande = demandesChargees[0];

        if (demande.matricule() != "ETU001"
            || demande.distanceKm() != 25
            || demande.situationSociale() != SituationSociale::Modeste
            || demande.moyenne() != 15
            || demande.numeroDepot() != 1
            || demande.typeChambre() != TypeChambre::Simple
            || demande.boursier() != true
            || demande.domicileHorsRegion() != true) {
            throw std::runtime_error(
                "Les données de la demande ont changé.");
        }

        std::cout << "Persistance des demandes : OK\n";
try {
    DemandeLogement demandeInvalide(
        "ETU002",
        10,
        SituationSociale::Modeste,
        12,
        2,
        static_cast<TypeChambre>(99),
        false,
        true
    );

    throw std::runtime_error(
        "Un type de chambre invalide a été accepté."
    );
}
catch (const std::invalid_argument&) {
    std::cout << "Refus du type de chambre invalide : OK\n";
}
        // Création d'un loyer
        std::vector<Loyer> loyersOriginaux;

        Loyer loyerOriginal(
            "ETU001",
            Mois(2026, 12),
            Montant(15000)
        );

        loyerOriginal.payer(Montant(5000));

        loyersOriginaux.push_back(loyerOriginal);

        // Sauvegarde
        sauvegarderLoyers("test_loyers.csv", loyersOriginaux);

        // Rechargement
        const auto loyersCharges =
            chargerLoyers("test_loyers.csv");

        if (loyersCharges.size() != 1) {
            throw std::runtime_error("Nombre de loyers incorrect.");
        }

        const auto& loyer = loyersCharges[0];

        if (loyer.matricule() != "ETU001"
            || loyer.mois().annee() != 2026
            || loyer.mois().mois() != 12
            || loyer.montantDu() != Montant(15000)
            || loyer.montantPaye() != Montant(5000)) {
            throw std::runtime_error(
                "Les données du loyer ont changé.");
        }

        std::cout << "Persistance des loyers : OK\n";

        std::cout << "\n===== TOUS LES TESTS SONT REUSSIS =====\n";

        return 0;
    }
    catch (const std::exception& erreur) {
        std::cerr << "ECHEC : " << erreur.what() << '\n';
        return 1;
    }
}
