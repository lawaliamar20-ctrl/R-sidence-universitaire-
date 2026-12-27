#include "ServiceResidences.hpp"

#include "Departage.hpp"

#include <algorithm>
#include <optional>
#include <set>
#include <stdexcept>
#include <utility>

ServiceResidences::ServiceResidences(Residence residence,
                                     std::unique_ptr<PolitiqueAttribution> politique,
                                     const Mois& moisEntree)
    : residence_{std::move(residence)}, politique_{std::move(politique)}, moisEntree_{moisEntree}
{
    if (!politique_) {
        throw std::invalid_argument("ServiceResidences : la politique ne peut pas etre nulle.");
    }

    std::set<int> numeros;
    for (const Batiment& batiment : residence_.getBatiments()) {
        for (const Chambre& chambre : batiment.getChambres()) {
            if (!numeros.insert(chambre.getNumero()).second) {
                throw std::invalid_argument("ServiceResidences : numero de chambre en double : "
                                            + std::to_string(chambre.getNumero()));
            }
        }
    }
}

void ServiceResidences::deposerDemande(const DemandeLogement& demande, TypeChambre typeDemande)
{
    const std::string& matricule{demande.matricule()};

    const bool dejaLoge{std::ranges::any_of(attributions_, [&matricule](const Attribution& a) {
        return a.matricule() == matricule;
    })};
    const bool dejaEnAttente{std::ranges::any_of(enAttente_, [&matricule](const EnAttente& e) {
        return e.demande.matricule() == matricule;
    })};
    if (dejaLoge || dejaEnAttente) {
        throw std::invalid_argument("Demande refusee : " + matricule + " est deja en attente ou loge.");
    }

    const int depot{demande.numeroDepot()};
    if (std::ranges::any_of(enAttente_, [depot](const EnAttente& e) {
            return e.demande.numeroDepot() == depot;
        })) {
        throw std::invalid_argument("Demande refusee : numero de depot deja utilise : "
                                    + std::to_string(depot));
    }

    enAttente_.push_back(EnAttente{demande, typeDemande});
}

std::vector<ServiceResidences::EnAttente> ServiceResidences::trierEnAttente() const
{
    std::vector<EnAttente> triees{enAttente_};
    std::ranges::sort(triees, [this](const EnAttente& a, const EnAttente& b) {
        return passeAvant(a.demande, b.demande, *politique_);
    });
    return triees;
}

std::vector<DemandeLogement> ServiceResidences::classement() const
{
    std::vector<DemandeLogement> resultat;
    for (const EnAttente& element : trierEnAttente()) {
        resultat.push_back(element.demande);
    }
    return resultat;
}

std::optional<ServiceResidences::Emplacement> ServiceResidences::chercherPlace(TypeChambre type) const
{
    const auto chercher = [this, type](int occupantsVoulus) -> std::optional<Emplacement> {
        for (const Batiment& batiment : residence_.getBatiments()) {
            for (const Chambre& chambre : batiment.getChambres()) {
                if (chambre.getType() == type && chambre.estDisponible()
                    && chambre.getNombreOccupants() == occupantsVoulus) {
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

Chambre* ServiceResidences::chambreNumero(int numero)
{
    for (const Batiment& batiment : residence_.getBatiments()) {
        if (batiment.rechercherChambre(numero) != nullptr) {
            Batiment* modifiable{residence_.rechercherBatiment(batiment.getNom())};
            return modifiable != nullptr ? modifiable->rechercherChambre(numero) : nullptr;
        }
    }
    return nullptr;
}

std::vector<Attribution> ServiceResidences::attribuer()
{
    std::vector<Attribution> nouvelles;

    for (const EnAttente& element : trierEnAttente()) {
        const auto place{chercherPlace(element.type)};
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
        const std::string matricule{element.demande.matricule()};
        Attribution attribution{matricule, place->numero, prochainRang_, moisEntree_};
        Attribution copie{attribution};

        if (!chambre->ajouterOccupant()) {
            throw std::logic_error("ServiceResidences : la chambre choisie n'accepte plus d'occupant.");
        }
        attributions_.push_back(std::move(attribution));
        nouvelles.push_back(std::move(copie));
        ++prochainRang_;

        std::erase_if(enAttente_, [&matricule](const EnAttente& e) {
            return e.demande.matricule() == matricule;
        });
    }

    return nouvelles;
}

void ServiceResidences::liberer(const std::string& matricule)
{
    const auto trouvee{std::ranges::find_if(attributions_, [&matricule](const Attribution& a) {
        return a.matricule() == matricule;
    })};
    if (trouvee == attributions_.end()) {
        throw std::invalid_argument("Sortie refusee : " + matricule + " n'est pas loge.");
    }

    Chambre* chambre{chambreNumero(trouvee->numeroChambre())};
    if (chambre == nullptr || !chambre->retirerOccupant()) {
        throw std::logic_error("ServiceResidences : la chambre de " + matricule + " est incoherente.");
    }
    attributions_.erase(trouvee);
}
