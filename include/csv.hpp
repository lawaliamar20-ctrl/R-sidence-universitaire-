#pragma once

#include "residence.hpp"
#include <string>

namespace csv {
bool sauvegarderChambres(const Residence& residence, const std::string& chemin);

// En cas d'echec, `cause` (si fournie) indique la ligne fautive.
bool chargerChambres(Residence& residence, const std::string& chemin, std::string* cause = nullptr);
} // namespace csv