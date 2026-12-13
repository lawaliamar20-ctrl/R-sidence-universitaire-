#include "CsvLogement.hpp"
#include <exception>
#include <iostream>

int main()
{
    try {
        sauvegarderDemandes("demandes.csv", {{"ETU001", 120.0, SituationSociale::Modeste}});
        sauvegarderLoyers("loyers.csv", {{"ETU001", "2026-12", Montant{10000}}});
        sauvegarderPaiements("paiements.csv", {{"ETU001", "2026-12", Montant{6000}}});

        for (const DemandeLogement& d : chargerDemandes("demandes.csv"))
            std::cout << d << '\n';

        const std::vector<Paiement> paiements = chargerPaiements("paiements.csv");
        for (const Loyer& l : chargerLoyers("loyers.csv"))
            std::cout << l.matricule() << " doit encore " << resteDu(l, paiements) << '\n';
    } catch (const std::exception& ex) {
        std::cout << "Erreur : " << ex.what() << '\n';
    }
}
