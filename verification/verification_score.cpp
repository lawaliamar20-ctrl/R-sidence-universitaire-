#include "Score.hpp"

#include <iostream>
#include <sstream>
#include <stdexcept>

namespace {

int echecs{0};

void verifier(bool condition, const char* description)
{
    std::cout << (condition ? "OK     " : "ECHEC  ") << description << '\n';
    if (!condition) {
        ++echecs;
    }
}

// Vrai si construire un Score(valeur) lève std::invalid_argument.
bool refuse(int valeur)
{
    try {
        const Score s{valeur};
        [[maybe_unused]] const int lue{s.valeur()};
    } catch (const std::invalid_argument&) {
        return true;
    }
    return false;
}

} // namespace

int main()
{
    verifier(Score{0}.valeur() == 0, "0 est accepte (borne basse)");
    verifier(Score{100}.valeur() == 100, "100 est accepte (borne haute)");
    verifier(refuse(101), "101 est refuse");
    verifier(refuse(-1), "-1 est refuse");
    verifier(Score{40} < Score{60}, "40 < 60");
    verifier(Score{50} == Score{50}, "50 == 50");

    std::ostringstream sortie;
    sortie << Score{73};
    verifier(sortie.str() == "73", "affichage de Score{73} donne \"73\"");

    return echecs == 0 ? 0 : 1;
}
