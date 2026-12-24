#include "residence.hpp"

Residence::Residence(const std::string& nom,
                     const std::string& adresse)
    : nom(nom), adresse(adresse)
{
}

std::string Residence::getNom() const
{
    return nom;
}

std::string Residence::getAdresse() const
{
    return adresse;
}

bool Residence::ajouterBatiment(const Batiment& batiment)
{
    if (rechercherBatiment(batiment.getNom()) != nullptr)
        return false;

    batiments.push_back(batiment);
    return true;
}

bool Residence::supprimerBatiment(const std::string& nom)
{
    for (auto it = batiments.begin(); it != batiments.end(); ++it)
    {
        if (it->getNom() == nom)
        {
            for (const auto& chambre : it->getChambres())
            {
                if (chambre.getNombreOccupants() != 0)
                    return false;
            }

            batiments.erase(it);
            return true;
        }
    }

    return false;
}

Batiment* Residence::rechercherBatiment(const std::string& nom)
{
    for (auto& batiment : batiments)
    {
        if (batiment.getNom() == nom)
            return &batiment;
    }

    return nullptr;
}

const Batiment* Residence::rechercherBatiment(
    const std::string& nom) const
{
    for (const auto& batiment : batiments)
    {
        if (batiment.getNom() == nom)
            return &batiment;
    }

    return nullptr;
}

int Residence::getNombreBatiments() const
{
    return static_cast<int>(batiments.size());
}

int Residence::getNombreChambres() const
{
    int total = 0;

    for (const auto& batiment : batiments)
        total += batiment.getNombreChambres();

    return total;
}

int Residence::getNombrePlacesDisponibles() const
{
    int total = 0;

    for (const auto& batiment : batiments)
        total += batiment.getNombrePlacesDisponibles();

    return total;
}

int Residence::getNombreOccupants() const
{
    int total = 0;

    for (const auto& batiment : batiments)
    {
        for (const auto& chambre : batiment.getChambres())
            total += chambre.getNombreOccupants();
    }

    return total;
}

double Residence::getTauxOccupation() const
{
    int capaciteTotale = 0;
    int occupants = 0;

    for (const auto& batiment : batiments)
    {
        for (const auto& chambre : batiment.getChambres())
        {
            capaciteTotale += chambre.getCapacite();
            occupants += chambre.getNombreOccupants();
        }
    }

    if (capaciteTotale == 0)
        return 0.0;

    return 100.0 * occupants / capaciteTotale;
}

const std::vector<Batiment>& Residence::getBatiments() const
{
    return batiments;
}