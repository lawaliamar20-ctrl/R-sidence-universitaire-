#include "SituationSociale.hpp"

#include <stdexcept>

std::string_view versTexte(SituationSociale situation)
{
    switch (situation)
    {
        case SituationSociale::Aucune:
            return "Aucune";

        case SituationSociale::Modeste:
            return "Modeste";

        case SituationSociale::Precaire:
            return "Precaire";
    }

    throw std::invalid_argument("Situation sociale inconnue.");
}

SituationSociale depuisTexte(const std::string& texte)
{
    if (texte == "Aucune")
    {
        return SituationSociale::Aucune;
    }

    if (texte == "Modeste")
    {
        return SituationSociale::Modeste;
    }

    if (texte == "Precaire")
    {
        return SituationSociale::Precaire;
    }

    throw std::invalid_argument("Situation sociale invalide : " + texte);
}
