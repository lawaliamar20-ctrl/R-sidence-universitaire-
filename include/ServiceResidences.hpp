#pragma once

#include "Attribution.hpp"
#include "DemandeLogement.hpp"
#include "Mois.hpp"
#include "PolitiqueAttribution.hpp"
#include "residence.hpp"

#include <memory>
#include <optional>
#include <string>
#include <vector>

// Rôle : orchestrer l'attribution des chambres. Le service possède la résidence, les demandes en
// attente, les attributions déjà faites et la politique de classement (injectée, jamais globale).
// Le service est le seul à modifier les chambres : les attributions et les chambres ne peuvent
// donc pas se contredire.
//
// Invariants : la politique n'est jamais nulle ; les numéros de chambre sont uniques dans la
// résidence ; un matricule est soit en attente, soit logé, jamais les deux ; les rangs
// d'attribution sont tous différents (compteur qui ne redescend jamais, même après une sortie).
//
// Règle des chambres doubles (enseignant) : une place à la fois ; on complète d'abord une double à
// moitié occupée, sinon on prend une chambre libre du type demandé, sinon la demande reste en
// attente. Les chambres en maintenance ne sont jamais utilisées.
//
// [Provisoire : le type de chambre demandé est passé à deposerDemande ; il rejoindra
//  DemandeLogement quand la branche du Membre 2 sera fusionnée.]
class ServiceResidences
{
public:
    // Lève std::invalid_argument si la politique est nulle ou si deux chambres ont le même numéro.
    ServiceResidences(Residence residence, std::unique_ptr<PolitiqueAttribution> politique,
                      const Mois& moisEntree);

    // Lève std::invalid_argument si le matricule est déjà en attente ou déjà logé, ou si le
    // numéro de dépôt est déjà utilisé par une demande en attente. Garantie forte.
    void deposerDemande(const DemandeLogement& demande, TypeChambre typeDemande);

    // Demandes en attente, la meilleure d'abord (score, puis départage).
    [[nodiscard]] std::vector<DemandeLogement> classement() const;

    // Parcourt le classement et attribue une place à chaque demande qui en trouve une ; les autres
    // restent en attente. Renvoie les nouvelles attributions, dans l'ordre. Ne lève pas
    // d'exception parce qu'il n'y a plus de place : c'est un résultat normal (liste vide).
    std::vector<Attribution> attribuer();

    // Sortie d'un étudiant : libère sa place. Lève std::invalid_argument si le matricule n'est pas
    // logé. Garantie forte : on vérifie tout avant de modifier la chambre.
    void liberer(const std::string& matricule);

    [[nodiscard]] const Residence& residence() const noexcept { return residence_; }
    [[nodiscard]] const std::vector<Attribution>& attributions() const noexcept { return attributions_; }
    [[nodiscard]] std::size_t nombreEnAttente() const noexcept { return enAttente_.size(); }

private:
    struct EnAttente {
        DemandeLogement demande;
        TypeChambre type;
    };
    struct Emplacement {
        std::string batiment;
        int numero;
    };

    [[nodiscard]] std::vector<EnAttente> trierEnAttente() const;
    [[nodiscard]] std::optional<Emplacement> chercherPlace(TypeChambre type) const;
    [[nodiscard]] Chambre* chambreNumero(int numero);

    Residence residence_;
    std::unique_ptr<PolitiqueAttribution> politique_;
    Mois moisEntree_;
    std::vector<EnAttente> enAttente_;
    std::vector<Attribution> attributions_;
    int prochainRang_{1};
};
