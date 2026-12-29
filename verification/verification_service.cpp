#include "PolitiqueReference.hpp"
#include "ServiceResidences.hpp"
#include "verifier.hpp"

#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

// Seul endroit qui connait le constructeur de Chambre : si celui-ci change, on corrige ici.
Chambre chambreDeTest(int numero, TypeChambre type, int occupants) {
    Chambre chambre{numero, type, EtatChambre::Libre};
    for (int i{0}; i < occupants; ++i) {
        chambre.ajouterOccupant("DEJA-" + std::to_string(numero) + "-" + std::to_string(i));
    }
    return chambre;
}

Residence residenceDe(const std::vector<Chambre>& chambres) {
    Batiment batiment{"A"};
    for (const Chambre& chambre : chambres) {
        batiment.ajouterChambre(chambre);
    }
    Residence residence{"Residence Test", "Niamey"};
    residence.ajouterBatiment(batiment);
    return residence;
}

ServiceResidences serviceDe(const std::vector<Chambre>& chambres) {
    return ServiceResidences{residenceDe(chambres), std::make_unique<PolitiqueReference>(),
                             Mois{2027, 1}};
}

// Demande : le score dépend des trois derniers paramètres (voir le barème de référence).
DemandeLogement demande(const std::string& matricule, int depot, TypeChambre type,
                        SituationSociale situation = SituationSociale::Aucune, int km = 10,
                        int moyenne = 10) {
    return DemandeLogement{matricule, km, situation, moyenne, depot, type, false, false};
}

bool refuse(const auto& action) {
    try {
        action();
    } catch (const std::invalid_argument&) {
        return true;
    }
    return false;
}

int occupants(const ServiceResidences& service, int numero) {
    for (const Batiment& batiment : service.residence().getBatiments()) {
        if (const Chambre* chambre{batiment.rechercherChambre(numero)}) {
            return chambre->getNombreOccupants();
        }
    }
    return -1;
}

} // namespace

int main() {
    using verification::verifier;

    // --- Egalite de score departagee de facon deterministe ---
    {
        ServiceResidences premier{serviceDe({chambreDeTest(102, TypeChambre::Simple, 0)})};
        premier.deposerDemande(demande("M001", 2, TypeChambre::Simple));
        premier.deposerDemande(demande("M002", 1, TypeChambre::Simple));
        const auto attribuees{premier.attribuer()};
        verifier(attribuees.size() == 1 && attribuees[0].matricule() == "M002",
                 "egalite de score : la demande la plus ancienne (depot 1) passe d'abord");

        ServiceResidences inverse{serviceDe({chambreDeTest(102, TypeChambre::Simple, 0)})};
        inverse.deposerDemande(demande("M002", 1, TypeChambre::Simple));
        inverse.deposerDemande(demande("M001", 2, TypeChambre::Simple));
        const auto autres{inverse.attribuer()};
        verifier(autres.size() == 1 && autres[0] == attribuees[0],
                 "egalite de score : meme resultat quel que soit l'ordre d'arrivee");
        verifier(premier.nombreEnAttente() == 1, "egalite de score : la perdante reste en attente");
    }

    // --- Classement : la meilleure demande d'abord ---
    {
        ServiceResidences service{serviceDe({chambreDeTest(102, TypeChambre::Simple, 0)})};
        service.deposerDemande(demande("M001", 1, TypeChambre::Simple));
        service.deposerDemande(
            demande("M002", 2, TypeChambre::Simple, SituationSociale::Precaire, 150, 10));
        const auto classe{service.classement()};
        verifier(classe.size() == 2 && classe[0].matricule() == "M002",
                 "classement : le meilleur score (Precaire, 150 km) est en tete");
    }

    // --- Chambre double a moitie occupee ---
    {
        ServiceResidences service{serviceDe({chambreDeTest(101, TypeChambre::Double, 0)})};
        service.deposerDemande(
            demande("M001", 1, TypeChambre::Double, SituationSociale::Precaire, 150, 10));
        service.deposerDemande(
            demande("M002", 2, TypeChambre::Double, SituationSociale::Modeste, 50, 12));
        service.deposerDemande(demande("M003", 3, TypeChambre::Double));
        const auto attribuees{service.attribuer()};
        verifier(attribuees.size() == 2 && attribuees[0].numeroChambre() == 101 &&
                     attribuees[1].numeroChambre() == 101,
                 "chambre double : la 2e attribution complete la meme chambre");
        verifier(occupants(service, 101) == 2, "chambre double : 2 occupants");
        verifier(service.nombreEnAttente() == 1,
                 "chambre double : la 3e demande est refusee (en attente)");
    }
    {
        ServiceResidences service{serviceDe({chambreDeTest(101, TypeChambre::Double, 1),
                                             chambreDeTest(102, TypeChambre::Double, 0)})};
        service.deposerDemande(demande("M001", 1, TypeChambre::Double));
        const auto attribuees{service.attribuer()};
        verifier(
            attribuees.size() == 1 && attribuees[0].numeroChambre() == 101 &&
                occupants(service, 102) == 0,
            "chambre double : on complete la double a moitie occupee avant d'ouvrir une libre");
    }

    // --- Type demande et maintenance ---
    {
        ServiceResidences service{serviceDe({chambreDeTest(102, TypeChambre::Simple, 0)})};
        service.deposerDemande(demande("M001", 1, TypeChambre::Double));
        const auto attribuees{service.attribuer()};
        verifier(attribuees.empty() && service.nombreEnAttente() == 1 &&
                     occupants(service, 102) == 0,
                 "attribution impossible (aucune double) : liste vide, etat inchange");
    }
    {
        Chambre enMaintenance{chambreDeTest(102, TypeChambre::Simple, 0)};
        enMaintenance.setEtat(EtatChambre::Maintenance);
        ServiceResidences service{serviceDe({enMaintenance})};
        service.deposerDemande(demande("M001", 1, TypeChambre::Simple));
        verifier(service.attribuer().empty(),
                 "limite : une chambre en maintenance n'est jamais attribuee");
    }

    // --- Sortie puis reattribution ---
    {
        ServiceResidences service{serviceDe({chambreDeTest(102, TypeChambre::Simple, 0)})};
        service.deposerDemande(
            demande("M001", 1, TypeChambre::Simple, SituationSociale::Precaire, 150, 10));
        service.deposerDemande(demande("M002", 2, TypeChambre::Simple));
        const auto premiere{service.attribuer()};
        verifier(premiere.size() == 1 && premiere[0].matricule() == "M001" &&
                     premiere[0].rang() == 1,
                 "sortie puis reattribution : M001 est logee, rang 1");

        service.liberer("M001");
        verifier(occupants(service, 102) == 0 && service.attributions().empty(),
                 "sortie : la chambre est de nouveau libre");

        const auto seconde{service.attribuer()};
        verifier(seconde.size() == 1 && seconde[0].matricule() == "M002" &&
                     seconde[0].numeroChambre() == 102,
                 "reattribution : M002 recoit la chambre liberee");
        verifier(seconde[0].rang() == 2, "les rangs restent uniques apres une sortie (rang 2)");
    }

    // --- Erreurs ---
    {
        ServiceResidences service{serviceDe({chambreDeTest(102, TypeChambre::Simple, 0)})};
        service.deposerDemande(demande("M001", 1, TypeChambre::Simple));
        verifier(refuse([&] { service.deposerDemande(demande("M001", 2, TypeChambre::Simple)); }),
                 "erreur : meme matricule depose deux fois refuse");
        verifier(refuse([&] { service.deposerDemande(demande("M002", 1, TypeChambre::Simple)); }),
                 "erreur : numero de depot deja utilise refuse");
        verifier(service.nombreEnAttente() == 1,
                 "erreur : les refus ne modifient pas les demandes en attente");

        (void)service.attribuer();
        verifier(refuse([&] { service.deposerDemande(demande("M001", 9, TypeChambre::Simple)); }),
                 "erreur : un etudiant deja loge ne redepose pas");
        verifier(refuse([&] { service.liberer("M999"); }),
                 "erreur : sortie d'un etudiant inconnu refusee");
        verifier(occupants(service, 102) == 1,
                 "erreur : la sortie refusee ne modifie pas la chambre");
    }
    verifier(refuse([] { ServiceResidences service{residenceDe({}), nullptr, Mois{2027, 1}}; }),
             "erreur : politique nulle refusee");
    {
        Batiment a{"A"};
        a.ajouterChambre(chambreDeTest(101, TypeChambre::Simple, 0));
        Batiment b{"B"};
        b.ajouterChambre(chambreDeTest(101, TypeChambre::Simple, 0));
        Residence residence{"R", "Niamey"};
        verifier(residence.ajouterBatiment(a) && !residence.ajouterBatiment(b),
                 "erreur : deux chambres de meme numero refusees par la residence");
    }

    // --- Occupants deja presents (residence rechargee depuis un fichier) ---
    {
        Chambre occupee{101, TypeChambre::Simple, EtatChambre::Libre};
        occupee.ajouterOccupant("M001");
        ServiceResidences service{serviceDe({occupee, chambreDeTest(102, TypeChambre::Simple, 0)})};
        verifier(refuse([&] { service.deposerDemande(demande("M001", 1, TypeChambre::Simple)); }),
                 "rechargement : un etudiant deja loge ne redepose pas");

        bool sortie{true};
        try {
            service.liberer("M001");
        } catch (const std::invalid_argument&) {
            sortie = false;
        }
        verifier(sortie && occupants(service, 101) == 0,
                 "rechargement : la sortie libere la chambre");
    }
    verifier(refuse([] {
                 Chambre premiere{101, TypeChambre::Simple, EtatChambre::Libre};
                 premiere.ajouterOccupant("M001");
                 Chambre seconde{102, TypeChambre::Simple, EtatChambre::Libre};
                 seconde.ajouterOccupant("M001");
                 ServiceResidences service{serviceDe({premiere, seconde})};
             }),
             "erreur : un matricule dans deux chambres est refuse");

    // --- Redemarrage : sauvegarder, recreer le service, restaurer ---
    {
        ServiceResidences avant{serviceDe({chambreDeTest(101, TypeChambre::Simple, 0),
                                           chambreDeTest(102, TypeChambre::Simple, 0)})};
        avant.deposerDemande(
            demande("M001", 1, TypeChambre::Simple, SituationSociale::Precaire, 150));
        avant.deposerDemande(demande("M002", 2, TypeChambre::Simple));
        (void)avant.attribuer();
        avant.liberer("M002"); // le dernier rang (2) sort avant la sauvegarde

        ServiceResidences apres{avant.residence(), std::make_unique<PolitiqueReference>(),
                                Mois{2027, 2}};
        apres.restaurer(avant.attributions(), avant.prochainRang());
        verifier(apres.attributions() == avant.attributions(),
                 "redemarrage : attributions retrouvees");
        apres.deposerDemande(demande("M003", 3, TypeChambre::Simple));
        const auto nouvelles{apres.attribuer()};
        verifier(nouvelles.size() == 1 && nouvelles[0].rang() == 3,
                 "redemarrage : le rang d'un etudiant sorti n'est pas redonne");
    }
    {
        Chambre occupee{101, TypeChambre::Simple, EtatChambre::Libre};
        occupee.ajouterOccupant("M001");
        ServiceResidences service{serviceDe({occupee})};
        const Attribution juste{"M001", 101, 1, Mois{2027, 1}};
        verifier(refuse([&] { service.restaurer({}, 2); }),
                 "restauration : occupant sans attribution refuse");
        verifier(
            refuse([&] { service.restaurer({Attribution{"M001", 999, 1, Mois{2027, 1}}}, 2); }),
            "restauration : mauvaise chambre refusee");
        verifier(refuse([&] {
                     service.restaurer({juste, Attribution{"M009", 101, 2, Mois{2027, 1}}}, 3);
                 }),
                 "restauration : attribution sans occupant refusee");
        verifier(refuse([&] { service.restaurer({juste}, 1); }),
                 "restauration : prochain rang trop petit refuse");
        verifier(service.attributions().empty() && service.prochainRang() == 1,
                 "restauration refusee : service inchange");
        service.restaurer({juste}, 2);
        verifier(refuse([&] { service.restaurer({juste}, 2); }), "restauration : une seule fois");
    }

    return verification::bilan();
}
