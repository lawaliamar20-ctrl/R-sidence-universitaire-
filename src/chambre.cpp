// ======================================================
// FICHIER : chambre.cpp
// ROLE : Implementation des methodes de la classe Chambre
// ======================================================
#include "chambre.hpp"
#include <algorithm> // Permet d'utiliser std::find pour rechercher un occupant
#include <stdexcept> // Permet de gerer les erreurs avec des exceptions

// ======================================================
// CONSTRUCTEUR DE LA CLASSE CHAMBRE
// ======================================================
// Initialise une chambre avec son numero, son type et son etat. La capacite est determinee
// automatiquement selon le type
Chambre::Chambre(int pNumero, TypeChambre pType, EtatChambre pEtat)
    : numero(pNumero), type(pType), capacite(pType == TypeChambre::Simple ? 1 : 2), etat(pEtat) {
    // Un numero de chambre doit etre strictement positif.
    if (numero <= 0) {
        throw std::invalid_argument("Numero de chambre invalide");
    }

    if (etat == EtatChambre::Occupee) {
        throw std::invalid_argument("Une nouvelle chambre ne peut pas etre occupee sans matricule");
    }
}

// ======================================================
// ACCESSEURS : CONSULTATION DES INFORMATIONS
// ======================================================
int Chambre::getNumero() const {
    return numero;
}

TypeChambre Chambre::getType() const {
    return type;
}

int Chambre::getCapacite() const {
    return capacite;
}

int Chambre::getNombreOccupants() const {
    return static_cast<int>(occupants.size()); // size() donne la taille du vector. static_cast<int>
                                               // convertit cette taille en entier.
}

const std::vector<std::string>& Chambre::getOccupants() const {
    return occupants;
}

EtatChambre Chambre::getEtat() const {
    return etat;
}

// ======================================================
// MODIFICATION DE L'ETAT D'UNE CHAMBRE
// =====================================================
void Chambre::setEtat(EtatChambre nouvelEtat) {
    if (nouvelEtat == EtatChambre::Maintenance) {
        if (!occupants.empty()) {
            throw std::logic_error("Impossible de mettre une chambre occupee en maintenance");
        }

        etat = EtatChambre::Maintenance;
        return;
    }

    etat = occupants.empty() ? EtatChambre::Libre : EtatChambre::Occupee;
}

// ======================================================
// VERIFICATION DE LA CAPACITE
// ======================================================
bool Chambre::estPleine() const {
    return getNombreOccupants() >= capacite;
}

// ======================================================
// VERIFICATION DE LA DISPONIBILITE
// ======================================================
bool Chambre::estDisponible() const {
    return etat != EtatChambre::Maintenance && !estPleine();
}

// ======================================================
// AJOUT D'UN OCCUPANT
// ======================================================
bool Chambre::ajouterOccupant(const std::string& matricule) {
    // Refuse un matricule vide ou une chambre indisponible.
    if (matricule.empty() || !estDisponible()) {
        return false;
    }
    // Recherche le matricule dans la liste des occupants. Si le matricule existe deja, on refuse le
    // doublon
    if (std::find(occupants.begin(), occupants.end(), matricule) != occupants.end()) {
        return false;
    }

    occupants.push_back(matricule);
    etat = EtatChambre::Occupee;

    return true;
}

// ======================================================
// RETRAIT D'UN OCCUPANT
// ======================================================
bool Chambre::retirerOccupant(const std::string& matricule) {
    // Recherche le matricule dans le vector. auto permet de deduire le type de l'iterateur.
    auto it = std::find(occupants.begin(), occupants.end(), matricule);

    if (it == occupants.end()) {
        return false;
    }

    occupants.erase(it);

    if (occupants.empty()) {
        etat = EtatChambre::Libre;
    }

    return true;
}
