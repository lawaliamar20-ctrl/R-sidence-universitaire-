#include "ServiceResidences.hpp"

#include "ErreurMetier.hpp"

#include "Departage.hpp"

#include <algorithm>
#include <optional>
#include <set>
#include <stdexcept>
#include <utility>

ServiceResidences::ServiceResidences(Residence residence,
                                     std::unique_ptr<PolitiqueAttribution> politique,
                                     const Mois& moisEntree)
    : residence_{std::move(residence)}, politique_{std::move(politique)}, moisEntree_{moisEntree} {
    if (!politique_) {
        throw std::invalid_argument("ServiceResidences : la politique ne peut pas etre nulle.");
    }

    std::set<int> numeros;
    std::set<std::string> loges;
    for (const Batiment& batiment : residence_.getBatiments()) {
        for (const Chambre& chambre : batiment.getChambres()) {
            if (!numeros.insert(chambre.getNumero()).second) {
                throw std::invalid_argument("ServiceResidences : numero de chambre en double : " +
                                            std::to_string(chambre.getNumero()));
            }
            for (const std::string& matricule : chambre.getOccupants()) {
                if (!loges.insert(matricule).second) {
                    throw std::invalid_argument("ServiceResidences : " + matricule +
                                                " occupe deux chambres.");
                }
            }
        }
    }
}

void ServiceResidences::deposerDemande(const DemandeLogement& demande) {
    const std::string& matricule{demande.matricule()};

    const bool dejaLoge{chambreDe(matricule).has_value()};
    const bool dejaEnAttente{std::ranges::any_of(
        enAttente_, [&matricule](const DemandeLogement& d) { return d.matricule() == matricule; })};
    if (dejaLoge || dejaEnAttente) {
        throw OperationRefusee("Demande refusee : " + matricule + " est deja en attente ou loge.");
    }

    const int depot{demande.numeroDepot()};
    if (std::ranges::any_of(
            enAttente_, [depot](const DemandeLogement& d) { return d.numeroDepot() == depot; })) {
        throw OperationRefusee("Demande refusee : numero de depot deja utilise : " +
                               std::to_string(depot));
    }

    enAttente_.push_back(demande);
}

void ServiceResidences::ajouterChambre(const std::string& batiment, int numero, TypeChambre type) {
    if (batiment.empty() || batiment.find(';') != std::string::npos) {
        throw OperationRefusee("Nom de batiment vide ou contenant ';'.");
    }
    if (numero <= 0 || chambreNumero(numero) != nullptr) {
        throw OperationRefusee("Numero de chambre invalide ou deja utilise : " +
                               std::to_string(numero));
    }

    const Chambre chambre{numero, type, EtatChambre::Libre};
    if (residence_.rechercherBatiment(batiment) != nullptr) {
        residence_.ajouterChambre(batiment, chambre);
    } else {
        Batiment nouveau{batiment};
        nouveau.ajouterChambre(chambre);
        residence_.ajouterBatiment(nouveau);
    }
}

void ServiceResidences::supprimerChambre(int numero) {
    const Chambre* chambre{chambreNumero(numero)};
    if (chambre == nullptr) {
        throw OperationRefusee("Chambre inconnue : " + std::to_string(numero));
    }
    if (chambre->getNombreOccupants() != 0) {
        throw OperationRefusee("Chambre occupee : enregistrer les sorties d'abord.");
    }

    for (const Batiment& batiment : residence_.getBatiments()) {
        if (batiment.rechercherChambre(numero) == nullptr) {
            continue;
        }
        const std::string nom{batiment.getNom()};
        Batiment* modifiable{residence_.rechercherBatiment(nom)};
        modifiable->supprimerChambre(numero);
        if (modifiable->getNombreChambres() == 0) {
            residence_.supprimerBatiment(nom);
        }
        return; // la liste des batiments a pu changer
    }
}

void ServiceResidences::supprimerBatiment(const std::string& batiment) {
    if (residence_.rechercherBatiment(batiment) == nullptr) {
        throw OperationRefusee("Batiment inconnu : " + batiment);
    }
    if (!residence_.supprimerBatiment(batiment)) {
        throw OperationRefusee("Batiment occupe : enregistrer les sorties d'abord.");
    }
}

void ServiceResidences::changerMaintenance(int numero, bool enMaintenance) {
    Chambre* chambre{chambreNumero(numero)};
    if (chambre == nullptr) {
        throw OperationRefusee("Chambre inconnue : " + std::to_string(numero));
    }
    if (enMaintenance && chambre->getNombreOccupants() != 0) {
        throw OperationRefusee("Chambre occupee : maintenance impossible.");
    }
    chambre->setEtat(enMaintenance ? EtatChambre::Maintenance : EtatChambre::Libre);
}

std::vector<DemandeLogement> ServiceResidences::trierEnAttente() const {
    std::vector<DemandeLogement> triees{enAttente_};
    std::ranges::sort(triees, [this](const DemandeLogement& a, const DemandeLogement& b) {
        return passeAvant(a, b, *politique_);
    });
    return triees;
}

std::vector<DemandeLogement> ServiceResidences::classement() const {
    return trierEnAttente();
}

std::optional<ServiceResidences::Emplacement>
ServiceResidences::chercherPlace(TypeChambre type) const {
    const auto chercher = [this, type](int occupantsVoulus) -> std::optional<Emplacement> {
        for (const Batiment& batiment : residence_.getBatiments()) {
            for (const Chambre& chambre : batiment.getChambres()) {
                if (chambre.getType() == type && chambre.estDisponible() &&
                    chambre.getNombreOccupants() == occupantsVoulus) {
                    return Emplacement{batiment.getNom(), chambre.getNumero()};
                }
            }
        }
        return std::nullopt;
    };

    // Une double à moitié occupée passe avant une chambre libre.
    if (type == TypeChambre::Double) {
        if (const auto moitie{chercher(1)}) {
            return moitie;
        }
    }
    return chercher(0);
}

Chambre* ServiceResidences::chambreNumero(int numero) {
    for (const Batiment& batiment : residence_.getBatiments()) {
        if (batiment.rechercherChambre(numero) != nullptr) {
            Batiment* modifiable{residence_.rechercherBatiment(batiment.getNom())};
            return modifiable != nullptr ? modifiable->rechercherChambre(numero) : nullptr;
        }
    }
    return nullptr;
}

std::optional<int> ServiceResidences::chambreDe(const std::string& matricule) const {
    for (const Batiment& batiment : residence_.getBatiments()) {
        for (const Chambre& chambre : batiment.getChambres()) {
            if (std::ranges::find(chambre.getOccupants(), matricule) !=
                chambre.getOccupants().end()) {
                return chambre.getNumero();
            }
        }
    }
    return std::nullopt;
}

std::vector<Attribution> ServiceResidences::attribuer(const Mois& moisEntree) {
    moisEntree_ = moisEntree;
    return attribuer();
}

std::vector<Attribution> ServiceResidences::attribuer() {
    std::vector<Attribution> nouvelles;

    for (const DemandeLogement& demande : trierEnAttente()) {
        const auto place{chercherPlace(demande.typeChambre())};
        if (!place) {
            continue; // pas de place pour cette demande : elle reste en attente
        }

        Chambre* chambre{chambreNumero(place->numero)};
        if (chambre == nullptr) {
            throw std::logic_error("ServiceResidences : chambre introuvable.");
        }

        // Tout ce qui peut lever (allocations, copies) est fait avant la première modification.
        attributions_.reserve(attributions_.size() + 1);
        nouvelles.reserve(nouvelles.size() + 1);
        const std::string matricule{demande.matricule()};
        Attribution attribution{matricule, place->numero, prochainRang_, moisEntree_};
        Attribution copie{attribution};

        if (!chambre->ajouterOccupant(matricule)) {
            throw std::logic_error(
                "ServiceResidences : la chambre choisie n'accepte plus d'occupant.");
        }
        attributions_.push_back(std::move(attribution));
        nouvelles.push_back(std::move(copie));
        ++prochainRang_;

        std::erase_if(enAttente_, [&matricule](const DemandeLogement& d) {
            return d.matricule() == matricule;
        });
    }

    return nouvelles;
}

void ServiceResidences::restaurer(std::vector<Attribution> attributions, int prochainRang) {
    if (!attributions_.empty() || !enAttente_.empty() || prochainRang_ != 1) {
        throw OperationRefusee("Restauration refusee : le service a deja servi.");
    }
    if (prochainRang < 1) {
        throw OperationRefusee("Restauration refusee : prochain rang invalide.");
    }

    std::set<std::string> matricules;
    std::set<int> rangs;
    for (const Attribution& a : attributions) {
        if (!matricules.insert(a.matricule()).second || !rangs.insert(a.rang()).second ||
            a.rang() >= prochainRang) {
            throw OperationRefusee("Restauration refusee : matricule ou rang incoherent : " +
                                   a.matricule());
        }
        if (chambreDe(a.matricule()) != a.numeroChambre()) {
            throw OperationRefusee("Restauration refusee : " + a.matricule() +
                                   " n'est pas dans la chambre indiquee.");
        }
    }

    // Dans l'autre sens : chaque occupant doit avoir sa ligne.
    for (const Batiment& batiment : residence_.getBatiments()) {
        for (const Chambre& chambre : batiment.getChambres()) {
            for (const std::string& matricule : chambre.getOccupants()) {
                if (!matricules.contains(matricule)) {
                    throw OperationRefusee("Restauration refusee : " + matricule +
                                           " loge sans attribution.");
                }
            }
        }
    }

    // Tout est verifie : les deux affectations ne peuvent pas lever.
    attributions_ = std::move(attributions);
    prochainRang_ = prochainRang;
}

void ServiceResidences::liberer(const std::string& matricule) {
    // Copie : l'argument peut designer une chaine que les effacements ci-dessous detruisent.
    const std::string sortant{matricule};
    const auto numero{chambreDe(sortant)};
    if (!numero) {
        throw OperationRefusee("Sortie refusee : " + sortant + " n'est pas loge.");
    }

    Chambre* chambre{chambreNumero(*numero)};
    if (chambre == nullptr || !chambre->retirerOccupant(sortant)) {
        throw std::logic_error("ServiceResidences : la chambre de " + sortant +
                               " est incoherente.");
    }
    std::erase_if(attributions_,
                  [&sortant](const Attribution& a) { return a.matricule() == sortant; });
}
