#include "Paiement.hpp"
#include <stdexcept>
#include <utility>

Montant::Montant(int fcfa) : fcfa_{fcfa}
{
    if (fcfa_ < 0)
        throw std::invalid_argument{"Montant negatif"};
}

int Montant::fcfa() const { return fcfa_; }

Montant Montant::operator+(const Montant& autre) const
{
    return Montant{fcfa_ + autre.fcfa_};
}

std::ostream& operator<<(std::ostream& os, const Montant& m)
{
    return os << m.fcfa() << " FCFA";
}

Ecriture::Ecriture(std::string matricule, std::string mois, Montant montant)
    : matricule_{std::move(matricule)}, mois_{std::move(mois)}, montant_{montant}
{
    if (matricule_.empty() || mois_.empty())
        throw std::invalid_argument{"Matricule ou mois vide"};
}

const std::string& Ecriture::matricule() const { return matricule_; }
const std::string& Ecriture::mois() const { return mois_; }
Montant Ecriture::montant() const { return montant_; }

Montant resteDu(const Loyer& loyer, const std::vector<Paiement>& paiements)
{
    Montant paye{0};
    for (const Paiement& p : paiements) {
        if (p.matricule() == loyer.matricule() && p.mois() == loyer.mois())
            paye = paye + p.montant();
    }
    const int reste = loyer.montant().fcfa() - paye.fcfa();
    return Montant{reste > 0 ? reste : 0};
}
