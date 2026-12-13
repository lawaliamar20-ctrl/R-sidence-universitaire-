#pragma once
#include <ostream>
#include <string>
#include <vector>

// Role : somme en francs CFA.
// Invariant : valeur positive ou nulle.
class Montant {
public:
    explicit Montant(int fcfa);
    int fcfa() const;
    Montant operator+(const Montant& autre) const;

private:
    int fcfa_;
};

std::ostream& operator<<(std::ostream& os, const Montant& m);

// Role : somme due ou payee par un etudiant pour un mois.
// Invariant : matricule et mois non vides.
class Ecriture {
public:
    Ecriture(std::string matricule, std::string mois, Montant montant);
    const std::string& matricule() const;
    const std::string& mois() const;
    Montant montant() const;

private:
    std::string matricule_;
    std::string mois_;
    Montant montant_;
};

// Role : loyer du pour un mois.
class Loyer : public Ecriture {
    using Ecriture::Ecriture;
};

// Role : versement effectue pour un mois.
class Paiement : public Ecriture {
    using Ecriture::Ecriture;
};

// Ce qui reste a payer pour un loyer (0 si tout est regle).
Montant resteDu(const Loyer& loyer, const std::vector<Paiement>& paiements);
