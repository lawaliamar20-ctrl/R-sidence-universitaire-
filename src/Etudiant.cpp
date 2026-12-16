#include "Etudiant.hpp"
#include <iostream>
#include <stdexcept>
#include <utility>

Etudiant::Etudiant(const std::string& matricule,
                   const std::string& nom,
                   const std::string& prenom)
    : matricule_(matricule),
      nom_(nom),
      prenom_(prenom),
      moyenne_(std::nullopt)
{
    if (matricule_.empty()) {
        throw std::invalid_argument("Le matricule ne peut pas etre vide.");
    }

    if (nom_.empty()) {
        throw std::invalid_argument("Le nom ne peut pas etre vide.");
    }

    if (prenom_.empty()) {
        throw std::invalid_argument("Le prenom ne peut pas etre vide.");
    }
}
void Etudiant::completerInformations(const std::string& filiere,
                                     const std::string& niveau,
                                     const std::string& telephone)
{
    if (filiere.empty()) {
        throw std::invalid_argument("La filiere ne peut pas etre vide.");
    }

    if (niveau.empty()) {
        throw std::invalid_argument("Le niveau ne peut pas etre vide.");
    }

    if (telephone.empty()) {
        throw std::invalid_argument("Le telephone ne peut pas etre vide.");
    }

    filiere_ = filiere;
    niveau_ = niveau;
    telephone_ = telephone;
}
void Etudiant::modifierMoyenne(double moyenne)
{
    if (moyenne < 0.0 || moyenne > 20.0) {
        throw std::invalid_argument(
            "La moyenne doit etre comprise entre 0 et 20."
        );
    }

    moyenne_ = moyenne;
}
void Etudiant::modifierTelephone(const std::string& telephone)
{
    if (telephone.empty()) {
        throw std::invalid_argument(
            "Le telephone ne peut pas etre vide."
        );
    }

    telephone_ = telephone;
}
bool Etudiant::estComplet() const
{
    return !filiere_.empty()
        && !niveau_.empty()
        && !telephone_.empty();
}
const std::string& Etudiant::getMatricule() const
{
    return matricule_;
}

const std::string& Etudiant::getNom() const
{
    return nom_;
}

const std::string& Etudiant::getPrenom() const
{
    return prenom_;
}

const std::optional<double>& Etudiant::getMoyenne() const
{
    return moyenne_;
}
void Etudiant::afficherInformations() const
{
    std::cout << "\n--- INFORMATIONS DE L'ETUDIANT ---\n";
    std::cout << "Matricule : " << matricule_ << '\n';
    std::cout << "Nom : " << nom_ << '\n';
    std::cout << "Prenom : " << prenom_ << '\n';
    std::cout << "Filiere : " << filiere_ << '\n';
    std::cout << "Niveau : " << niveau_ << '\n';
    std::cout << "Telephone : " << telephone_ << '\n';

    if (moyenne_.has_value()) {
        std::cout << "Moyenne : " << moyenne_.value() << "/20\n";
    } else {
        std::cout << "Moyenne : Non renseignee\n";
    }
}
