#include "verifier.hpp"

#include "DemandeLogement.hpp"
#include "Departage.hpp"
#include "PolitiqueReference.hpp"
#include "SituationSociale.hpp"

#include <algorithm>
#include <string>
#include <vector>

namespace {

DemandeLogement demande(const std::string& matricule, int km, SituationSociale situation,
                        int moyenne, int depot) {
    return DemandeLogement{matricule,           km,    situation, moyenne, depot,
                           TypeChambre::Simple, false, false};
}

std::vector<std::string> ordre(std::vector<DemandeLogement> demandes,
                               const PolitiqueReference& politique) {
    std::ranges::stable_sort(demandes,
                             [&politique](const DemandeLogement& a, const DemandeLogement& b) {
                                 return passeAvant(a, b, politique);
                             });
    std::vector<std::string> matricules;
    matricules.reserve(demandes.size());
    for (const DemandeLogement& d : demandes) {
        matricules.push_back(d.matricule());
    }
    return matricules;
}

} // namespace

int main() {
    using verification::verifier;
    const PolitiqueReference politique{};

    // 1. Le score le plus élevé passe avant : 40 contre 25.
    const DemandeLogement forte{demande("ETU001", 0, SituationSociale::Precaire, 0, 5)};
    const DemandeLogement faible{demande("ETU002", 0, SituationSociale::Modeste, 0, 1)};
    verifier(passeAvant(forte, faible, politique), "score plus eleve passe avant");
    verifier(!passeAvant(faible, forte, politique), "et pas l'inverse");

    // 2. Même score (40) : la meilleure situation sociale passe avant.
    //    Precaire, 0 km, 0 -> 40 ; Modeste, 50 km, 0 -> 25 + 15 = 40.
    const DemandeLogement boursier{demande("ETU010", 0, SituationSociale::Precaire, 0, 9)};
    const DemandeLogement difficultes{demande("ETU011", 50, SituationSociale::Modeste, 0, 1)};
    verifier(politique.score(boursier) == politique.score(difficultes),
             "(controle) scores egaux : 40 et 40");
    verifier(passeAvant(boursier, difficultes, politique),
             "egalite : meilleure situation sociale d'abord");

    // 3. Même score (15), même situation : la plus grande distance passe avant.
    const DemandeLogement loin{demande("ETU020", 100, SituationSociale::Aucune, 0, 9)};
    const DemandeLogement pres{demande("ETU021", 21, SituationSociale::Aucune, 0, 1)};
    verifier(politique.score(loin) == politique.score(pres), "(controle) scores egaux : 15 et 15");
    verifier(passeAvant(loin, pres, politique), "egalite : plus grande distance d'abord");

    // 4. Tout égal sauf le dépôt : le plus ancien (numéro le plus petit) passe avant.
    const DemandeLogement ancienne{demande("ETU031", 50, SituationSociale::Aucune, 10, 2)};
    const DemandeLogement recente{demande("ETU030", 50, SituationSociale::Aucune, 10, 5)};
    verifier(passeAvant(ancienne, recente, politique), "egalite : depot le plus ancien d'abord");

    // 5. Tout égal sauf le matricule : ordre croissant.
    const DemandeLogement premier{demande("ETU040", 50, SituationSociale::Aucune, 10, 3)};
    const DemandeLogement second{demande("ETU041", 50, SituationSociale::Aucune, 10, 3)};
    verifier(passeAvant(premier, second, politique),
             "egalite : matricule croissant en dernier recours");

    // Ordre strict : jamais « avant soi-même ».
    verifier(!passeAvant(premier, premier, politique), "une demande ne passe pas avant elle-meme");

    // Déterminisme : le classement ne dépend pas de l'ordre d'arrivée.
    const std::vector<DemandeLogement> aller{forte, faible,   boursier, difficultes, loin,
                                             pres,  ancienne, recente,  premier,     second};
    const std::vector<DemandeLogement> retour{second, premier,     recente,  ancienne, pres,
                                              loin,   difficultes, boursier, faible,   forte};
    verifier(ordre(aller, politique) == ordre(retour, politique),
             "meme classement quel que soit l'ordre d'arrivee");

    return verification::bilan();
}
