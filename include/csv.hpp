#pragma once

#include <string>
#include "residence.hpp"

namespace csv
{
    bool sauvegarderChambres(
        const Residence& residence,
        const std::string& chemin
    );

    bool chargerChambres(
    Residence& residence,
    const std::string& chemin
);
}