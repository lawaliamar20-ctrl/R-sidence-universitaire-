#include "Attribution.hpp"
#include "verifier.hpp"

#include <sstream>
#include <stdexcept>

namespace {

// Vrai si construire l'Attribution lève std::invalid_argument.
bool refuse(const std::string& matricule, int chambre, int rang) {
    try {
        const Attribution a{matricule, chambre, rang, Mois{2027, 1}};
        [[maybe_unused]] const int lue{a.rang()};
    } catch (const std::invalid_argument&) {
        return true;
    }
    return false;
}

} // namespace

int main() {
    using verification::verifier;

    const Mois janvier{2027, 1};
    const Attribution a{"M001", 12, 3, janvier};

    verifier(a.matricule() == "M001", "le matricule est conserve");
    verifier(a.numeroChambre() == 12, "le numero de chambre est conserve");
    verifier(a.rang() == 3, "le rang est conserve");
    verifier(a.entree() == janvier, "le mois d'entree est conserve");

    verifier(a == Attribution{"M001", 12, 3, janvier}, "deux attributions identiques sont egales");
    verifier(!(a == Attribution{"M001", 13, 3, janvier}),
             "une autre chambre rend les attributions differentes");

    verifier(refuse("", 12, 3), "erreur : matricule vide refuse");
    verifier(refuse("M001", 0, 3), "erreur : numero de chambre 0 refuse");
    verifier(refuse("M001", 12, 0), "erreur : rang 0 refuse");
    verifier(!refuse("M001", 1, 1), "limite : chambre 1 et rang 1 acceptes");

    std::ostringstream sortie;
    sortie << a;
    verifier(sortie.str().find("M001") != std::string::npos &&
                 sortie.str().find("12") != std::string::npos,
             "l'affichage mentionne le matricule et la chambre");

    return verification::bilan();
}
