#include "DemandeLogement.hpp"

#include <stdexcept>
#include <utility>

DemandeLogement::DemandeLogement(std::string matricule, int distanceKm,
                                 // Exception justifiee : ordre fixe et documente, chaque valeur est
                                 // validee NOLINTNEXTLINE(bugprone-easily-swappable-parameters)
                                 SituationSociale situationSociale, int moyenne, int numeroDepot,
                                 TypeChambre typeChambre, bool boursier, bool domicileHorsRegion)
    : matricule_(std::move(matricule)), distanceKm_(distanceKm),
      situationSociale_(situationSociale), moyenne_(moyenne), numeroDepot_(numeroDepot),
      typeChambre_(typeChambre), boursier_(boursier), domicileHorsRegion_(domicileHorsRegion) {
    if (matricule_.empty()) {
        throw std::invalid_argument("Le matricule ne peut pas etre vide.");
    }

    (void)versTexte(situationSociale_);
    switch (typeChambre_) {
    case TypeChambre::Simple:
    case TypeChambre::Double:
        break;

    default:
        throw std::invalid_argument("Le type de chambre est invalide.");
    }

    if (distanceKm_ < 0) {
        throw std::invalid_argument("La distance ne peut pas etre negative.");
    }

    if (moyenne_ < 0 || moyenne_ > 20) {
        throw std::invalid_argument("La moyenne doit etre comprise entre 0 et 20.");
    }

    if (numeroDepot_ < 1) {
        throw std::invalid_argument("Le numero de depot doit etre positif.");
    }
}

const std::string& DemandeLogement::matricule() const noexcept {
    return matricule_;
}

int DemandeLogement::distanceKm() const noexcept {
    return distanceKm_;
}

SituationSociale DemandeLogement::situationSociale() const noexcept {
    return situationSociale_;
}

int DemandeLogement::moyenne() const noexcept {
    return moyenne_;
}

int DemandeLogement::numeroDepot() const noexcept {
    return numeroDepot_;
}

TypeChambre DemandeLogement::typeChambre() const noexcept {
    return typeChambre_;
}

bool DemandeLogement::boursier() const noexcept {
    return boursier_;
}

bool DemandeLogement::domicileHorsRegion() const noexcept {
    return domicileHorsRegion_;
}
