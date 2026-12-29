#include "Statistique.hpp"
#include "verifier.hpp"

namespace {

// Seul endroit qui connait le constructeur de Chambre : si celui-ci change, on corrige ici.
Chambre chambreDeTest(int numero, TypeChambre type, int occupants) {
    Chambre chambre{numero, type, EtatChambre::Libre};
    for (int i{0}; i < occupants; ++i) {
        chambre.ajouterOccupant("DEJA-" + std::to_string(numero) + "-" + std::to_string(i));
    }
    return chambre;
}

Residence residenceDeTest() {
    Batiment a{"A"};
    a.ajouterChambre(chambreDeTest(101, TypeChambre::Double, 2));
    a.ajouterChambre(chambreDeTest(102, TypeChambre::Double, 0));

    Batiment b{"B"};
    b.ajouterChambre(chambreDeTest(201, TypeChambre::Double, 1));
    b.ajouterChambre(chambreDeTest(202, TypeChambre::Simple, 0));
    b.ajouterChambre(chambreDeTest(203, TypeChambre::Simple, 0));
    b.ajouterChambre(chambreDeTest(204, TypeChambre::Simple, 0));

    Residence residence{"Residence Test", "Niamey"};
    residence.ajouterBatiment(a);
    residence.ajouterBatiment(b);
    return residence;
}

} // namespace

int main() {
    using verification::verifier;

    // --- Occupation par batiment ---
    const Residence residence{residenceDeTest()};
    const auto occupation{statistique::occupationParBatiment(residence)};

    verifier(occupation.size() == 2, "un element par batiment");
    verifier(occupation.size() == 2 && occupation[0].batiment == "A" &&
                 occupation[1].batiment == "B",
             "ordre des batiments conserve");
    verifier(occupation.size() == 2 && occupation[0].places == 4 && occupation[0].occupees == 2,
             "batiment A : 4 places, 2 occupees");
    verifier(occupation.size() == 2 && occupation[0].taux() == 50.0, "batiment A : taux 50 %");
    verifier(occupation.size() == 2 && occupation[1].places == 5 && occupation[1].occupees == 1,
             "batiment B : 5 places, 1 occupee");
    verifier(occupation.size() == 2 && occupation[1].taux() == 20.0, "batiment B : taux 20 %");

    int occupeesTotal{0};
    for (const auto& element : occupation) {
        occupeesTotal += element.occupees;
    }
    verifier(occupeesTotal == residence.getNombreOccupants(),
             "coherence : la somme des occupees egale Residence::getNombreOccupants");

    verifier(statistique::occupationParBatiment(Residence{"Vide", "Niamey"}).empty(),
             "limite : residence sans batiment, resultat vide");

    Residence sansChambre{"R", "Niamey"};
    sansChambre.ajouterBatiment(Batiment{"Vide"});
    const auto occupationVide{statistique::occupationParBatiment(sansChambre)};
    verifier(occupationVide.size() == 1 && occupationVide[0].places == 0 &&
                 occupationVide[0].taux() == 0.0,
             "limite : batiment sans chambre, taux 0 (pas de division par zero)");

    const statistique::OccupationBatiment plein{"P", 2, 2};
    verifier(plein.taux() == 100.0, "limite : batiment plein, taux 100 %");

    // --- Impayes d'un mois ---
    const Mois janvier{2027, 1};
    const Mois fevrier{2027, 2};

    Echeancier echeancier;
    echeancier.emettre(Loyer{"M001", janvier, Montant{50000}});
    echeancier.emettre(Loyer{"M002", janvier, Montant{50000}});
    echeancier.emettre(Loyer{"M003", janvier, Montant{50000}});
    echeancier.emettre(Loyer{"M001", fevrier, Montant{50000}});
    echeancier.payer("M002", janvier, Montant{20000});
    echeancier.payer("M003", janvier, Montant{50000});

    const auto bilan{statistique::bilanImpayes(echeancier, janvier)};
    verifier(bilan.nombre == 2, "janvier : 2 loyers non soldes (le solde est exclu)");
    verifier(bilan.nombrePartiels == 1, "janvier : 1 loyer partiellement paye");
    verifier(bilan.total == Montant{80000}, "janvier : total a payer 50000 + 30000 = 80000");

    const auto fev{statistique::bilanImpayes(echeancier, fevrier)};
    verifier(fev.nombre == 1 && fev.nombrePartiels == 0 && fev.total == Montant{50000},
             "fevrier : un seul loyer, rien paye");

    const auto vide{statistique::bilanImpayes(echeancier, Mois{2027, 3})};
    verifier(vide.nombre == 0 && vide.nombrePartiels == 0 && vide.total == Montant{0},
             "limite : mois sans loyer, bilan a zero");

    return verification::bilan();
}
