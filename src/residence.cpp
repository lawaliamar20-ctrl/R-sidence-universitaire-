#include "residence.hpp"

#include <utility>

Residence::Residence(std::string pNom, std::string pAdresse)
    : nom(std::move(pNom)), adresse(std::move(pAdresse)) {}

std::string Residence::getNom() const {
    return nom;
}

std::string Residence::getAdresse() const {
    return adresse;
}

bool Residence::ajouterBatiment(const Batiment& nouveauBatiment) {
    // Verifier si le nom du batiment existe deja
    if (rechercherBatiment(nouveauBatiment.getNom()) != nullptr) {
        return false;
    }

    // Verifier les numeros de chambres
    for (const auto& chambre : nouveauBatiment.getChambres()) {
        if (rechercherChambre(chambre.getNumero()) != nullptr) {
            return false;
        }
    }

    // Ajouter le batiment si tout est correct
    batiments.push_back(nouveauBatiment);

    return true;
}

bool Residence::ajouterChambre(const std::string& nomBatiment, const Chambre& chambre) {
    // Refuser un numero deja utilise dans la residence
    if (rechercherChambre(chambre.getNumero()) != nullptr) {
        return false;
    }

    // Trouver le batiment dans lequel ajouter la chambre
    Batiment* batiment = rechercherBatiment(nomBatiment);

    if (batiment == nullptr) {
        return false;
    }

    return batiment->ajouterChambre(chambre);
}

bool Residence::supprimerBatiment(const std::string& nomBatiment) {
    for (auto it = batiments.begin(); it != batiments.end(); ++it) {
        if (it->getNom() == nomBatiment) {
            for (const auto& chambre : it->getChambres()) {
                if (chambre.getNombreOccupants() != 0) {
                    return false;
                }
            }

            batiments.erase(it);
            return true;
        }
    }

    return false;
}

Batiment* Residence::rechercherBatiment(const std::string& nomBatiment) {
    for (auto& batiment : batiments) {
        if (batiment.getNom() == nomBatiment) {
            return &batiment;
        }
    }

    return nullptr;
}

const Batiment* Residence::rechercherBatiment(const std::string& nomBatiment) const {
    for (const auto& batiment : batiments) {
        if (batiment.getNom() == nomBatiment) {
            return &batiment;
        }
    }

    return nullptr;
}

Chambre* Residence::rechercherChambre(int numero) {
    for (auto& batiment : batiments) {
        Chambre* chambre = batiment.rechercherChambre(numero);

        if (chambre != nullptr) {
            return chambre;
        }
    }

    return nullptr;
}

const Chambre* Residence::rechercherChambre(int numero) const {
    for (const auto& batiment : batiments) {
        const Chambre* chambre = batiment.rechercherChambre(numero);

        if (chambre != nullptr) {
            return chambre;
        }
    }

    return nullptr;
}

int Residence::getNombreBatiments() const {
    return static_cast<int>(batiments.size());
}

int Residence::getNombreChambres() const {
    int total = 0;

    for (const auto& batiment : batiments) {
        total += batiment.getNombreChambres();
    }

    return total;
}

int Residence::getNombrePlacesDisponibles() const {
    int total = 0;

    for (const auto& batiment : batiments) {
        total += batiment.getNombrePlacesDisponibles();
    }

    return total;
}

int Residence::getNombreOccupants() const {
    int total = 0;

    for (const auto& batiment : batiments) {
        for (const auto& chambre : batiment.getChambres()) {
            total += chambre.getNombreOccupants();
        }
    }

    return total;
}

double Residence::getTauxOccupation() const {
    int capaciteTotale = 0;
    int occupants = 0;

    for (const auto& batiment : batiments) {
        for (const auto& chambre : batiment.getChambres()) {
            capaciteTotale += chambre.getCapacite();
            occupants += chambre.getNombreOccupants();
        }
    }

    if (capaciteTotale == 0) {
        return 0.0;
    }

    return 100.0 * occupants / capaciteTotale;
}

const std::vector<Batiment>& Residence::getBatiments() const {
    return batiments;
}