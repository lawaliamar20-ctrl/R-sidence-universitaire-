#include "CsvAttribution.hpp"

#include <charconv>
#include <filesystem>
#include <fstream>
#include <set>
#include <stdexcept>
#include <string_view>
#include <system_error>

namespace {

constexpr std::string_view enTete{"matricule;numeroChambre;rang;annee;mois"};
constexpr std::size_t nombreDeChamps{5};
constexpr std::string_view prefixeRang{"prochainRang;"};

std::vector<std::string> decouper(const std::string& ligne) {
    std::vector<std::string> champs;
    std::size_t debut{0};
    while (true) {
        const std::size_t fin{ligne.find(';', debut)};
        if (fin == std::string::npos) {
            champs.push_back(ligne.substr(debut));
            return champs;
        }
        champs.push_back(ligne.substr(debut, fin - debut));
        debut = fin + 1;
    }
}

// Lit un nombre en exigeant que tout le texte soit consommé (pas de "12a", pas de vide).
template <typename Entier> Entier lireNombre(const std::string& texte, const char* nom) {
    Entier valeur{};
    const char* const fin{texte.data() + texte.size()};
    const auto resultat{std::from_chars(texte.data(), fin, valeur)};
    if (texte.empty() || resultat.ec != std::errc{} || resultat.ptr != fin) {
        throw std::invalid_argument(std::string{"valeur invalide pour "} + nom + " : '" + texte +
                                    "'");
    }
    return valeur;
}

[[nodiscard]] bool estEcrivable(const std::string& matricule) {
    return matricule.find_first_of(";\r\n") == std::string::npos;
}

Attribution lireLigne(const std::string& ligne) {
    const auto champs{decouper(ligne)};
    if (champs.size() != nombreDeChamps) {
        throw std::invalid_argument("5 champs attendus, " + std::to_string(champs.size()) +
                                    " trouves");
    }
    return Attribution{
        champs[0], lireNombre<int>(champs[1], "numeroChambre"), lireNombre<int>(champs[2], "rang"),
        Mois{lireNombre<int>(champs[3], "annee"), lireNombre<unsigned int>(champs[4], "mois")}};
}

} // namespace

void sauvegarderAttributions(const std::string& chemin,
                             const std::vector<Attribution>& attributions, int prochainRang) {
    if (prochainRang < 1) {
        throw std::invalid_argument("Le prochain rang doit etre au moins 1.");
    }
    for (const Attribution& attribution : attributions) {
        if (attribution.rang() >= prochainRang) {
            throw std::invalid_argument("Prochain rang incoherent avec les rangs attribues.");
        }
    }

    // Vérifier d'abord, écrire ensuite : on ne touche à rien si une donnée est inécrivable.
    for (const Attribution& attribution : attributions) {
        if (!estEcrivable(attribution.matricule())) {
            throw std::invalid_argument(
                "Matricule non enregistrable (';' ou retour a la ligne) : " +
                attribution.matricule());
        }
    }

    const std::string temporaire{chemin + ".tmp"};
    {
        std::ofstream fichier{temporaire};
        if (!fichier) {
            throw std::runtime_error("Impossible de creer le fichier : " + temporaire);
        }
        fichier << prefixeRang << prochainRang << '\n' << enTete << '\n';
        for (const Attribution& attribution : attributions) {
            fichier << attribution.matricule() << ';' << attribution.numeroChambre() << ';'
                    << attribution.rang() << ';' << attribution.entree().annee() << ';'
                    << attribution.entree().mois() << '\n';
        }
        fichier.flush();
        if (!fichier) {
            std::error_code ignore;
            std::filesystem::remove(temporaire, ignore);
            throw std::runtime_error("Erreur pendant l'ecriture de : " + temporaire);
        }
    }

    std::error_code erreur;
    std::filesystem::rename(temporaire, chemin, erreur);
    if (erreur) {
        std::error_code ignore;
        std::filesystem::remove(temporaire, ignore);
        throw std::runtime_error("Impossible de remplacer " + chemin + " : " + erreur.message());
    }
}

// Exception justifiee : lecture CSV : une verification par champ, gardee en un bloc
// NOLINTNEXTLINE(readability-function-cognitive-complexity)
SauvegardeAttributions chargerAttributions(const std::string& chemin) {
    std::ifstream fichier{chemin};
    if (!fichier) {
        throw std::runtime_error("Impossible d'ouvrir le fichier : " + chemin);
    }

    const auto echec = [&chemin](std::size_t numeroLigne, const std::string& cause) {
        return std::runtime_error("Fichier " + chemin + ", ligne " + std::to_string(numeroLigne) +
                                  " : " + cause);
    };

    std::string ligne;
    const auto lireSuivante = [&fichier, &ligne]() {
        if (!std::getline(fichier, ligne)) {
            return false;
        }
        if (!ligne.empty() && ligne.back() == '\r') {
            ligne.pop_back();
        }
        return true;
    };

    if (!lireSuivante() || !ligne.starts_with(prefixeRang)) {
        throw echec(1, "prochainRang;N attendu");
    }
    int prochainRang{0};
    try {
        prochainRang = lireNombre<int>(ligne.substr(prefixeRang.size()), "prochainRang");
    } catch (const std::invalid_argument& erreur) {
        throw echec(1, erreur.what());
    }
    if (prochainRang < 1) {
        throw echec(1, "prochainRang doit etre au moins 1");
    }
    if (!lireSuivante() || ligne != enTete) {
        throw echec(2, "en-tete invalide, attendu : " + std::string{enTete});
    }

    std::vector<Attribution> attributions;
    std::set<std::string> matricules;
    std::set<int> rangs;
    std::size_t numeroLigne{2};

    while (std::getline(fichier, ligne)) {
        ++numeroLigne;
        if (!ligne.empty() && ligne.back() == '\r') {
            ligne.pop_back();
        }
        if (ligne.empty()) {
            continue;
        }

        try {
            Attribution attribution{lireLigne(ligne)};
            if (!matricules.insert(attribution.matricule()).second) {
                throw std::invalid_argument("matricule en double : " + attribution.matricule());
            }
            if (!rangs.insert(attribution.rang()).second) {
                throw std::invalid_argument("rang en double : " +
                                            std::to_string(attribution.rang()));
            }
            if (attribution.rang() >= prochainRang) {
                throw std::invalid_argument("rang superieur ou egal a prochainRang");
            }
            attributions.push_back(std::move(attribution));
        } catch (const std::invalid_argument& erreur) {
            throw echec(numeroLigne, erreur.what());
        }
    }

    return SauvegardeAttributions{prochainRang, std::move(attributions)};
}
