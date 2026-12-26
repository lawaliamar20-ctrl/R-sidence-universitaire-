#include "Score.hpp"

#include <ostream>
#include <stdexcept>
#include <string>

Score::Score(int valeur) : valeur_{valeur}
{
    if (valeur_ < minimum || valeur_ > maximum) {
        throw std::invalid_argument("Score invalide : " + std::to_string(valeur_)
                                    + " (attendu entre " + std::to_string(minimum) + " et "
                                    + std::to_string(maximum) + ")");
    }
}

std::ostream& operator<<(std::ostream& flux, const Score& score)
{
    return flux << score.valeur_;
}
