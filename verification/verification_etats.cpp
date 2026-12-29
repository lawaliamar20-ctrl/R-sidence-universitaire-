// Etats des lieux (aller-retour, fichiers refuses) et exception metier.
#include "CsvEtatDesLieux.hpp"
#include "ErreurMetier.hpp"
#include "verifier.hpp"

#include <fstream>
#include <stdexcept>

namespace {

bool refuse(const char* contenu) {
    std::ofstream{"etats_faux.csv"} << contenu;
    try {
        (void)chargerEtats("etats_faux.csv");
    } catch (const std::runtime_error&) {
        return true;
    }
    return false;
}

} // namespace

int main() {
    using verification::verifier;

    const std::vector<EtatDesLieux> etats{
        EtatDesLieux{TypeEtat::Entree, "INF025019", 101, "Chambre propre"},
        EtatDesLieux{TypeEtat::Sortie, "INF025019", 101, "Vitre cassee"}};
    sauvegarderEtats("etats.csv", etats);
    const auto relus{chargerEtats("etats.csv")};
    verifier(relus.size() == 2 && relus[1].type() == TypeEtat::Sortie &&
                 relus[1].observations() == "Vitre cassee",
             "aller-retour des etats des lieux");

    verifier(refuse("mauvais\n"), "en-tete incorrect refuse");
    verifier(refuse("type;matricule;numeroChambre;observations\nEntree;INF025019;abc;x\n"),
             "numero de chambre invalide refuse");
    verifier(refuse("type;matricule;numeroChambre;observations\nEntree;INF025019;101;\n"),
             "observations vides refusees");

    bool separateur{false};
    try {
        sauvegarderEtats("etats.csv", {EtatDesLieux{TypeEtat::Entree, "INF025019", 101, "a;b"}});
    } catch (const std::invalid_argument&) {
        separateur = true;
    }
    verifier(separateur, "point-virgule dans les observations refuse");
    verifier(chargerEtats("etats.csv").size() == 2, "l'ancien fichier reste intact apres un refus");

    bool attrapee{false};
    try {
        throw OperationRefusee{"refus"};
    } catch (const std::invalid_argument&) {
        attrapee = true;
    }
    verifier(attrapee, "OperationRefusee reste un std::invalid_argument");

    return verification::bilan();
}
