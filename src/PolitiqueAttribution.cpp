#include "PolitiqueAttribution.hpp"

Score PolitiqueAttribution::score(const DemandeLogement& demande) const
{
    return Score{calculerScore(demande)};
}
