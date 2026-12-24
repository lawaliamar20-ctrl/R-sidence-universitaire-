#include "batiment.hpp"

Batiment::Batiment(const std::string& nom)
    : nom(nom)
{
}

std::string Batiment::getNom() const
{
    return nom;
}

bool Batiment::ajouterChambre(const Chambre& chambre)
{
    if (rechercherChambre(chambre.getNumero()) != nullptr)
        return false;

    chambres.push_back(chambre);
    return true;
}

bool Batiment::supprimerChambre(int numero)
{
    for (auto it = chambres.begin(); it != chambres.end(); ++it)
    {
        if (it->getNumero() == numero)
        {
            if (it->getNombreOccupants() != 0)
                return false;

            chambres.erase(it);
            return true;
        }
    }

    return false;
}

Chambre* Batiment::rechercherChambre(int numero)
{
    for (auto& chambre : chambres)
    {
        if (chambre.getNumero() == numero)
            return &chambre;
    }

    return nullptr;
}

const Chambre* Batiment::rechercherChambre(int numero) const
{
    for (const auto& chambre : chambres)
    {
        if (chambre.getNumero() == numero)
            return &chambre;
    }

    return nullptr;
}

int Batiment::getNombreChambres() const
{
    return static_cast<int>(chambres.size());
}

int Batiment::getNombreChambresDisponibles() const
{
    int total = 0;

    for (const auto& chambre : chambres)
    {
        if (chambre.estDisponible())
            ++total;
    }

    return total;
}

int Batiment::getNombrePlacesDisponibles() const
{
    int total = 0;

    for (const auto& chambre : chambres)
    {
        if (chambre.estDisponible())
            total += chambre.getCapacite()
                   - chambre.getNombreOccupants();
    }

    return total;
}

const std::vector<Chambre>& Batiment::getChambres() const
{
    return chambres;
}