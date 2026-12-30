#pragma once

#include <cstdint>
#include <string>
#include <string_view>

// Représente la situation sociale d'un étudiant.
enum class SituationSociale : std::uint8_t { Aucune, Modeste, Precaire };

[[nodiscard]] std::string_view versTexte(SituationSociale situation);

[[nodiscard]] SituationSociale depuisTexte(const std::string& texte);
