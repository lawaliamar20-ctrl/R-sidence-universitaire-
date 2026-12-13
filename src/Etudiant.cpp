#include "Etudiant.hpp"
#include <stdexcept>
#include <utility>

Etudiant::Etudiant(std::string matricule, std::string nom, double moyenne)
    : matricule_{std::move(matricule)}, nom_{std::move(nom)}, moyenne_{moyenne}
{
    if (matricule_.empty() || nom_.empty())
        throw std::invalid_argument{"Matricule ou nom vide"};
    if (!(moyenne_ >= 0.0 && moyenne_ <= 20.0))
        throw std::invalid_argument{"Moyenne hors de [0, 20]"};
}

const std::string& Etudiant::matricule() const { return matricule_; }
const std::string& Etudiant::nom() const { return nom_; }
double Etudiant::moyenne() const { return moyenne_; }
