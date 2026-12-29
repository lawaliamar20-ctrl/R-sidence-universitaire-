#pragma once

#include "residence.hpp"
#include <string>

namespace csv {
bool sauvegarderChambres(const Residence& residence, const std::string& chemin);

bool chargerChambres(Residence& residence, const std::string& chemin);
} // namespace csv