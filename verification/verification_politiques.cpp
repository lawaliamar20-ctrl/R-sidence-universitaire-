#include "verifier.hpp"

#include "DemandeLogement.hpp"
#include "PolitiqueAttribution.hpp"
#include "SituationSociale.hpp"

#include <stdexcept>
#include <string>
#include <type_traits>

static_assert(std::is_abstract_v<PolitiqueAttribution>);
static_assert(std::has_virtual_destructor_v<PolitiqueAttribution>);
static_assert(!std::is_copy_constructible_v<PolitiqueAttribution>);

namespace {

// Politique de test : renvoie une valeur imposée, pour éprouver la vérification de la base.
class PolitiqueImposee final : public PolitiqueAttribution {
  public:
    explicit PolitiqueImposee(int valeur) : valeur_{valeur} {}
    [[nodiscard]] std::string nom() const override {
        return "Imposee";
    }

  private:
    [[nodiscard]] int calculerScore(const DemandeLogement& /*demande*/) const override {
        return valeur_;
    }
    int valeur_;
};

DemandeLogement uneDemande() {
    return DemandeLogement{"ETU001", 100,  SituationSociale::Aucune, 10, 1, TypeChambre::Simple,
                           false,    false};
}

// Vrai si score() refuse la valeur imposée (std::invalid_argument).
bool score_refuse(int valeur) {
    try {
        const PolitiqueImposee politique{valeur};
        [[maybe_unused]] const Score s{politique.score(uneDemande())};
    } catch (const std::invalid_argument&) {
        return true;
    }
    return false;
}

} // namespace

int main() {
    using verification::verifier;
    const DemandeLogement demande{uneDemande()};

    verifier(PolitiqueImposee{50}.score(demande) == Score{50}, "valeur 50 renvoyee telle quelle");
    verifier(PolitiqueImposee{0}.score(demande) == Score{0}, "valeur 0 acceptee (borne basse)");
    verifier(PolitiqueImposee{100}.score(demande) == Score{100},
             "valeur 100 acceptee (borne haute)");
    verifier(score_refuse(101), "politique fautive (101) refusee par la base");
    verifier(score_refuse(-1), "politique fautive (-1) refusee par la base");
    verifier(PolitiqueImposee{50}.nom() == "Imposee", "nom() de la politique concrete");

    return verification::bilan();
}
