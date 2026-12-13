#pragma once
#include <string>

// Role : etudiant qui peut demander un logement.
// Invariant : matricule et nom non vides, moyenne entre 0 et 20.
class Etudiant {
public:
    Etudiant(std::string matricule, std::string nom, double moyenne);

    const std::string& matricule() const;
    const std::string& nom() const;
    double moyenne() const;

private:
    std::string matricule_;
    std::string nom_;
    double moyenne_;
};
