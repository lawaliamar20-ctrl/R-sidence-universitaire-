#include "Statistique.hpp"

#include <algorithm>
#include <iterator>
#include <numeric>

namespace statistique {

namespace {

OccupationBatiment resumer(const Batiment& batiment)
{
    const auto& chambres{batiment.getChambres()};

    const int places{std::accumulate(chambres.begin(), chambres.end(), 0,
                                     [](int somme, const Chambre& chambre) {
                                         return somme + chambre.getCapacite();
                                     })};
    const int occupees{std::accumulate(chambres.begin(), chambres.end(), 0,
                                       [](int somme, const Chambre& chambre) {
                                           return somme + chambre.getNombreOccupants();
                                       })};

    return OccupationBatiment{batiment.getNom(), places, occupees};
}

} // namespace

double OccupationBatiment::taux() const noexcept
{
    if (places == 0) {
        return 0.0;
    }
    return 100.0 * static_cast<double>(occupees) / static_cast<double>(places);
}

std::vector<OccupationBatiment> occupationParBatiment(const Residence& residence)
{
    const auto& batiments{residence.getBatiments()};

    std::vector<OccupationBatiment> resultat;
    resultat.reserve(batiments.size());
    std::ranges::transform(batiments, std::back_inserter(resultat), resumer);
    return resultat;
}

BilanImpayes bilanImpayes(const Echeancier& echeancier, const Mois& mois)
{
    const std::vector<Loyer> impayes{echeancier.impayes(mois)};

    const auto partiels{std::ranges::count_if(impayes, [](const Loyer& loyer) {
        return loyer.montantPaye().valeur() > 0;
    })};

    const Montant total{std::accumulate(impayes.begin(), impayes.end(), Montant{0},
                                        [](const Montant& somme, const Loyer& loyer) {
                                            return somme + loyer.impaye();
                                        })};

    return BilanImpayes{static_cast<int>(impayes.size()), static_cast<int>(partiels), total};
}

} // namespace statistique
