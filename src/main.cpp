#include "Etudiant.hpp"
#include "DemandeLogement.hpp"
#include "Mois.hpp"
#include "Montant.hpp"
#include "SituationSociale.hpp"
#include "Loyer.hpp"
#include "EtatDesLieux.hpp"
#include "CsvLogement.hpp"
#include "Echeancier.hpp"
#include <stdexcept>
#include <iostream>
#include <exception>
#include <vector>
int main()
{
    try {
        Etudiant etudiant{"ETU001", "Nassroullah", "Amar"};

        etudiant.completerInformations(
            "Informatique",
            "Licence 2",
            "90000000"
        );

        DemandeLogement demande{
    etudiant.getMatricule(),
    25,
    SituationSociale::Modeste,
    15,
    1,
    true,
    "Agadez",
    "Individuelle"
};

std::cout << "\n--- TEST DE LA CLASSE DEMANDE LOGEMENT ---\n";

std::cout << "Matricule : " << demande.matricule() << '\n';
std::cout << "Distance : " << demande.distanceKm() << " km\n";
std::cout << "Situation sociale : "
          << versTexte(demande.situationSociale()) << '\n';
std::cout << "Moyenne : " << demande.moyenne() << "/20\n";
std::cout << "Numero de depot : " << demande.numeroDepot() << '\n';std::cout << "\n--- TESTS DES CAS INVALIDES ---\n";
std::cout << "Boursier : "
          << (demande.boursier() ? "Oui" : "Non") << '\n';

std::cout << "Region : " << demande.region() << '\n';

std::cout << "Type de chambre : "
          << demande.typeChambre() << '\n';

// Test 1 : distance negative
try {
    DemandeLogement testDistance{
        "ETU002", -5, SituationSociale::Modeste, 12, 2,
        false, "Maradi", "Individuelle"
    };
} catch (const std::invalid_argument&) {
    std::cout << "Refus de la distance negative : OK\n";
}

// Test 2 : moyenne superieure a 20
try {
    DemandeLogement testMoyenne{
        "ETU002", 10, SituationSociale::Modeste, 21, 2,
        false, "Maradi", "Individuelle"
    };
} catch (const std::invalid_argument&) {
    std::cout << "Refus de la moyenne invalide : OK\n";
}

// Test 3 : numero de depot invalide
try {
    DemandeLogement testDepot{
        "ETU002", 10, SituationSociale::Modeste, 12, 0,
        false, "Maradi", "Individuelle"
    };
} catch (const std::invalid_argument&) {
    std::cout << "Refus du numero de depot invalide : OK\n";
}

// Test 4 : situation sociale inconnue
try {
    DemandeLogement testSituation{
        "ETU002", 10, static_cast<SituationSociale>(99), 12, 2,
        false, "Maradi", "Individuelle"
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
    std::cout << "\n--- TEST DE LA CLASSE LOYER ---\n";

    Mois moisLoyer(2026, 12);
    Montant montantDu(10000);

    Loyer loyer(
        "ETU001",
        moisLoyer,
        montantDu
    );

    std::cout << "Matricule : " << loyer.matricule() << '\n';
    std::cout << "Mois : " << loyer.mois() << '\n';
    std::cout << "Montant du : " << loyer.montantDu() << '\n';
    std::cout << "Montant paye : " << loyer.montantPaye() << '\n';
    std::cout << "Impaye : " << loyer.impaye() << '\n';

    std::cout << "\n--- TEST DU PAIEMENT EXACT ---\n";

    loyer.payer(Montant(10000));

    std::cout << "Montant paye apres paiement : "
              << loyer.montantPaye() << '\n';

    std::cout << "Reste a payer : "
              << loyer.impaye() << '\n';

    std::cout << "Loyer solde : "
              << (loyer.estSolde() ? "OUI" : "NON") << '\n';

    std::cout << "\n--- TEST DU DEPASSEMENT ---\n";

    Loyer loyerTest(
        "ETU002",
        moisLoyer,
        Montant(10000)
    );

    try {
        loyerTest.payer(Montant(12000));
    } catch (const std::invalid_argument&) {
        std::cout << "Refus du paiement excessif : OK\n";
    }

    std::cout << "Montant paye apres refus : "
              << loyerTest.montantPaye() << '\n';

    std::cout << "Reste a payer apres refus : "
              << loyerTest.impaye() << '\n'; 
    std::cout << "\n--- TEST DE LA CLASSE ECHEANCIER ---\n";

    Echeancier echeancier;

    Mois decembre(2026, 12);

    echeancier.emettre(
        Loyer("ETU003", decembre, Montant(15000))
    );

    echeancier.emettre(
        Loyer("ETU001", decembre, Montant(10000))
    );

    echeancier.emettre(
        Loyer("ETU002", decembre, Montant(12000))
    );

    std::cout << "Nombre de loyers : "
              << echeancier.nombreLoyers() << '\n';

    std::cout << "\n--- TEST DU DOUBLON ---\n";

    try {
        echeancier.emettre(
            Loyer("ETU001", decembre, Montant(10000))
        );
    } catch (const std::invalid_argument&) {
        std::cout << "Refus du doublon : OK\n";
    }

    std::cout << "\n--- TEST DU PAIEMENT ---\n";

    echeancier.payer("ETU001", decembre, Montant(10000));

    std::cout << "Paiement enregistre : OK\n";

    std::cout << "\n--- TEST DES IMPAYES TRIES ---\n";

    const auto impayes = echeancier.impayes(decembre);

    for (const Loyer& loyer : impayes) {
        std::cout << loyer.matricule()
                  << " : " << loyer.impaye() << '\n';
    }

    std::cout << "\n--- TEST DU PAIEMENT EXCESSIF ---\n";

    try {
        echeancier.payer("ETU002", decembre, Montant(13000));
    } catch (const std::invalid_argument&) {
        std::cout << "Refus du paiement excessif : OK\n";
    }

    std::cout << "\n--- TEST DU LOYER INEXISTANT ---\n";

    try {
        echeancier.payer("ETU999", decembre, Montant(1000));
    } catch (const std::invalid_argument&) {
        std::cout << "Refus du loyer inexistant : OK\n";
    }
        std::cout << "\n--- TESTS DE LA CLASSE ETAT DES LIEUX ---\n";

        EtatDesLieux entree(
            TypeEtat::Entree,
            "ETU001",
            12,
            "Chambre propre et en bon etat"
        );

        std::cout << entree << '\n';

        EtatDesLieux sortie(
            TypeEtat::Sortie,
            "ETU001",
            12,
            "Chambre liberee et verifiee"
        );

        std::cout << sortie << '\n';

        if (entree.type() == TypeEtat::Entree
            && entree.matricule() == "ETU001"
            && entree.numeroChambre() == 12)
        {
            std::cout << "Informations d'entree : OK\n";
        }

        if (sortie.type() == TypeEtat::Sortie)
        {
            std::cout << "Etat de sortie : OK\n";
        }

        try
        {
            EtatDesLieux invalide(
                static_cast<TypeEtat>(99),
                "ETU001",
                12,
                "Observation"
            );
        }
        catch (const std::invalid_argument&)
        {
            std::cout << "Refus du type invalide : OK\n";
        }

        try
        {
            EtatDesLieux invalide(
                TypeEtat::Entree,
                "",
                12,
                "Observation"
            );
        }
        catch (const std::invalid_argument&)
        {
            std::cout << "Refus du matricule vide : OK\n";
        }

        try
        {
            EtatDesLieux invalide(
                TypeEtat::Entree,
                "ETU001",
                0,
                "Observation"
            );
        }
        catch (const std::invalid_argument&)
        {
            std::cout << "Refus du numero de chambre invalide : OK\n";
        }

        try
        {
            EtatDesLieux invalide(
                TypeEtat::Entree,
                "ETU001",
                12,
                ""
            );
        }
        catch (const std::invalid_argument&)
        {
            std::cout << "Refus des observations vides : OK\n";
        }
    } catch (const std::exception& erreur) {
        std::cerr << "Erreur : " << erreur.what() << '\n';
        return 1;
    }
    std::cout << "\n--- TEST DE SAUVEGARDE CSV ---\n";

    std::vector<DemandeLogement> demandes = {
    DemandeLogement(
        "ETU001",
        25,
        SituationSociale::Modeste,
        15,
        1,
        true,
        "Agadez",
        "Individuelle"
    )
};

    sauvegarderDemandes("demandes.csv", demandes);

    std::cout << "Sauvegarde des demandes : OK\n";

    auto demandesChargees = chargerDemandes("demandes.csv");

    std::cout << "Nombre de demandes chargees : "
              << demandesChargees.size() << '\n';
    if (!demandesChargees.empty()) {
    const auto& demande = demandesChargees[0];

    std::cout << "Boursier apres rechargement : "
              << (demande.boursier() ? "Oui" : "Non") << '\n';

    std::cout << "Region apres rechargement : "
              << demande.region() << '\n';

    std::cout << "Type de chambre apres rechargement : "
              << demande.typeChambre() << '\n';

    if (demande.boursier() == true &&
        demande.region() == "Agadez" &&
        demande.typeChambre() == "Individuelle") {
        std::cout << "Verification de la persistance : OK\n";
    } else {
        std::cout << "Verification de la persistance : ECHEC\n";
    }
}

        std::cout << "\n--- TEST DE SAUVEGARDE DES LOYERS ---\n";

    std::vector<Loyer> loyers = {
        Loyer("ETU001", Mois(2026, 12), Montant(15000))
    };

    // Enregistrer un paiement partiel de 5000 FCFA.
    loyers[0].payer(Montant(5000));

    std::cout << "Montant paye avant sauvegarde : "
              << loyers[0].montantPaye() << '\n';

    sauvegarderLoyers("loyers.csv", loyers);

    std::cout << "Sauvegarde des loyers : OK\n";

    auto loyersCharges = chargerLoyers("loyers.csv");

    std::cout << "Nombre de loyers charges : "
              << loyersCharges.size() << '\n';

    if (!loyersCharges.empty()) {
        std::cout << "Montant paye apres rechargement : "
                  << loyersCharges[0].montantPaye() << '\n';

        std::cout << "Reste a payer apres rechargement : "
                  << loyersCharges[0].impaye() << '\n';
    }
    return 0;
}

