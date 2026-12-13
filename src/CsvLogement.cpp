#include "CsvLogement.hpp"
#include <fstream>
#include <sstream>
#include <stdexcept>

namespace {

// Lit les lignes d'un fichier CSV (sans l'en-tete) et les decoupe en 3 champs.
std::vector<std::vector<std::string>> lireCsv(const std::string& chemin)
{
    std::ifstream fichier{chemin};
    if (!fichier)
        throw std::runtime_error{"Lecture impossible : " + chemin};

    std::vector<std::vector<std::string>> lignes;
    std::string ligne;
    std::getline(fichier, ligne);

    while (std::getline(fichier, ligne)) {
        std::istringstream flux{ligne};
        std::string a, b, c;
        if (!std::getline(flux, a, ';') || !std::getline(flux, b, ';') || !std::getline(flux, c))
            throw std::runtime_error{"Ligne invalide : " + ligne};
        lignes.push_back({a, b, c});
    }
    return lignes;
}

std::ofstream ouvrir(const std::string& chemin)
{
    std::ofstream fichier{chemin};
    if (!fichier)
        throw std::runtime_error{"Ecriture impossible : " + chemin};
    return fichier;
}

std::string enTexte(SituationSociale s)
{
    switch (s) {
    case SituationSociale::Modeste: return "Modeste";
    case SituationSociale::Precaire: return "Precaire";
    case SituationSociale::Normale: break;
    }
    return "Normale";
}

SituationSociale enSituation(const std::string& texte)
{
    if (texte == "Normale") return SituationSociale::Normale;
    if (texte == "Modeste") return SituationSociale::Modeste;
    if (texte == "Precaire") return SituationSociale::Precaire;
    throw std::runtime_error{"Situation inconnue : " + texte};
}

// Meme code pour les loyers et les paiements.
template <typename T>
void sauvegarderEcritures(const std::string& chemin, const std::vector<T>& ecritures)
{
    std::ofstream fichier = ouvrir(chemin);
    fichier << "matricule;mois;montant\n";
    for (const T& e : ecritures)
        fichier << e.matricule() << ';' << e.mois() << ';' << e.montant().fcfa() << '\n';
}

template <typename T>
std::vector<T> chargerEcritures(const std::string& chemin)
{
    std::vector<T> ecritures;
    for (const auto& l : lireCsv(chemin))
        ecritures.emplace_back(l[0], l[1], Montant{std::stoi(l[2])});
    return ecritures;
}

}  // namespace

void sauvegarderDemandes(const std::string& chemin, const std::vector<DemandeLogement>& demandes)
{
    std::ofstream fichier = ouvrir(chemin);
    fichier << "matricule;distanceKm;situation\n";
    for (const DemandeLogement& d : demandes)
        fichier << d.matricule() << ';' << d.distanceKm() << ';' << enTexte(d.situation()) << '\n';
}

std::vector<DemandeLogement> chargerDemandes(const std::string& chemin)
{
    std::vector<DemandeLogement> demandes;
    for (const auto& l : lireCsv(chemin))
        demandes.emplace_back(l[0], std::stod(l[1]), enSituation(l[2]));
    return demandes;
}

void sauvegarderLoyers(const std::string& chemin, const std::vector<Loyer>& loyers)
{
    sauvegarderEcritures(chemin, loyers);
}

std::vector<Loyer> chargerLoyers(const std::string& chemin)
{
    return chargerEcritures<Loyer>(chemin);
}

void sauvegarderPaiements(const std::string& chemin, const std::vector<Paiement>& paiements)
{
    sauvegarderEcritures(chemin, paiements);
}

std::vector<Paiement> chargerPaiements(const std::string& chemin)
{
    return chargerEcritures<Paiement>(chemin);
}
