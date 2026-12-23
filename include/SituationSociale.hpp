#pragma once

#include <string>
#include <string_view>

// Représente la situation sociale d'un étudiant.
enum class SituationSociale
{
    Aucune,
    Modeste,
    Precaire
};

[[nodiscard]] std::string_view versTexte(SituationSociale situation);

[[nodiscard]] SituationSociale depuisTexte(const std::string& texte);
