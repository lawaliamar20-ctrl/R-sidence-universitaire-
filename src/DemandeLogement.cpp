#include "DemandeLogement.hpp"

#include <iostream>
#include <stdexcept>

DemandeLogement::DemandeLogement(
    const std::string& reference,
    const std::string& matriculeEtudiant,
    const std::string& dateDemande,
    const std::string& motif
)
    : reference_(reference),
      matriculeEtudiant_(matriculeEtudiant),
      dateDemande_(dateDemande),
      motif_(motif),
      statut_(StatutDemande::EnAttente)
{
    if (reference_.empty()) {
        throw std::invalid_argument("La reference ne peut pas etre vide.");
    }

    if (matriculeEtudiant_.empty()) {
        throw std::invalid_argument("Le matricule de l'etudiant est obligatoire.");
    }

    if (dateDemande_.empty()) {
        throw std::invalid_argument("La date de demande est obligatoire.");
    }

    if (motif_.empty()) {
        throw std::invalid_argument("Le motif ne peut pas etre vide.");
    }
}

void DemandeLogement::accepter()
{
    statut_ = StatutDemande::Acceptee;
}

void DemandeLogement::refuser()
{
    statut_ = StatutDemande::Refusee;
}

const std::string& DemandeLogement::getReference() const
{
    return reference_;
}

const std::string& DemandeLogement::getMatriculeEtudiant() const
{
    return matriculeEtudiant_;
}

StatutDemande DemandeLogement::getStatut() const
{
    return statut_;
}

void DemandeLogement::afficherDemande() const
{
    std::cout << "\n--- DEMANDE DE LOGEMENT ---\n";
    std::cout << "Reference : " << reference_ << '\n';
    std::cout << "Matricule etudiant : " << matriculeEtudiant_ << '\n';
    std::cout << "Date : " << dateDemande_ << '\n';
    std::cout << "Motif : " << motif_ << '\n';

    std::cout << "Statut : ";

    switch (statut_) {
        case StatutDemande::EnAttente:
            std::cout << "En attente\n";
            break;

        case StatutDemande::Acceptee:
            std::cout << "Acceptee\n";
            break;

        case StatutDemande::Refusee:
            std::cout << "Refusee\n";
            break;
    }
}
