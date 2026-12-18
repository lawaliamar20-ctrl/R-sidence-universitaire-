#include "Echeancier.hpp"

#include <algorithm>
#include <stdexcept>

void Echeancier::emettre(const Loyer& loyer)
{
    for (const Loyer& existant : loyers_)
    {
        if (existant.matricule() == loyer.matricule()
            && existant.mois() == loyer.mois())
        {
            throw std::invalid_argument(
                "Un loyer existe deja pour cet etudiant et ce mois."
            );
        }
    }

    loyers_.push_back(loyer);
}

void Echeancier::payer(const std::string& matricule,
                       const Mois& mois,
                       const Montant& montant)
{
    for (Loyer& loyer : loyers_)
    {
        if (loyer.matricule() == matricule
            && loyer.mois() == mois)
        {
            loyer.payer(montant);
            return;
        }
    }

    throw std::invalid_argument(
        "Aucun loyer trouve pour cet etudiant et ce mois."
    );
}

std::vector<Loyer> Echeancier::impayes(const Mois& mois) const
{
    std::vector<Loyer> resultat;

    for (const Loyer& loyer : loyers_)
    {
        if (loyer.mois() == mois && !loyer.estSolde())
        {
            resultat.push_back(loyer);
        }
    }

    std::sort(
        resultat.begin(),
        resultat.end(),
        [](const Loyer& a, const Loyer& b)
        {
            return a.matricule() < b.matricule();
        }
    );

    return resultat;
}

std::size_t Echeancier::nombreLoyers() const noexcept
{
    return loyers_.size();
}
