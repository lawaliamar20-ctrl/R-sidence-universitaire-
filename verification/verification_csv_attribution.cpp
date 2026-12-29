#include "CsvAttribution.hpp"
#include "verifier.hpp"

#include <filesystem>
#include <fstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

namespace fs = std::filesystem;

// Fichier temporaire supprimé à la fin du programme de vérification.
class FichierTemporaire {
  public:
    explicit FichierTemporaire(const std::string& nom)
        : chemin_{(fs::temp_directory_path() / ("verification_" + nom)).string()} {
        fs::remove(chemin_);
    }
    FichierTemporaire(const FichierTemporaire&) = delete;
    FichierTemporaire& operator=(const FichierTemporaire&) = delete;
    ~FichierTemporaire() {
        std::error_code ignore;
        fs::remove(chemin_, ignore);
        fs::remove(chemin_ + ".tmp", ignore);
    }

    [[nodiscard]] const std::string& chemin() const {
        return chemin_;
    }

    void ecrire(const std::string& contenu) const {
        std::ofstream fichier{chemin_, std::ios::binary};
        fichier << contenu;
    }

  private:
    std::string chemin_;
};

const std::string enTete{"prochainRang;4\nmatricule;numeroChambre;rang;annee;mois\n"};

// Vrai si le chargement échoue avec une std::runtime_error contenant `fragment`.
bool chargementRefuse(const FichierTemporaire& fichier, const std::string& fragment) {
    try {
        [[maybe_unused]] const auto lues{chargerAttributions(fichier.chemin())};
    } catch (const std::runtime_error& erreur) {
        return std::string{erreur.what()}.find(fragment) != std::string::npos;
    }
    return false;
}

} // namespace

int main() {
    using verification::verifier;

    const std::vector<Attribution> attendues{
        Attribution{"M001", 12, 1, Mois{2027, 1}},
        Attribution{"M002", 12, 2, Mois{2027, 1}},
        Attribution{"M010", 301, 3, Mois{2027, 10}},
    };

    // --- Aller-retour ---
    {
        const FichierTemporaire fichier{"attributions_aller_retour.csv"};
        sauvegarderAttributions(fichier.chemin(), attendues, 4);
        verifier(chargerAttributions(fichier.chemin()).attributions == attendues,
                 "aller-retour : les attributions relues sont identiques");
    }
    {
        const FichierTemporaire fichier{"attributions_vide.csv"};
        sauvegarderAttributions(fichier.chemin(), {}, 4);
        verifier(chargerAttributions(fichier.chemin()).attributions.empty() &&
                     chargerAttributions(fichier.chemin()).prochainRang == 4,
                 "limite : aller-retour d'une liste vide");
    }
    {
        const FichierTemporaire fichier{"attributions_crlf.csv"};
        fichier.ecrire(
            "prochainRang;2\r\nmatricule;numeroChambre;rang;annee;mois\r\nM001;12;1;2027;1\r\n");
        verifier(chargerAttributions(fichier.chemin()).attributions.size() == 1,
                 "limite : fichier aux fins de ligne Windows (CRLF) accepte");
    }

    // --- Fichiers corrompus : message avec fichier, ligne et cause ---
    {
        const FichierTemporaire fichier{"attributions_inexistant.csv"};
        verifier(chargementRefuse(fichier, "Impossible d'ouvrir"),
                 "erreur : fichier inexistant refuse");
    }
    {
        const FichierTemporaire fichier{"attributions_entete.csv"};
        fichier.ecrire("matricule;chambre\nM001;12\n");
        verifier(chargementRefuse(fichier, "ligne 1"), "erreur : en-tete invalide, ligne 1 citee");
    }
    {
        const FichierTemporaire fichier{"attributions_champs.csv"};
        fichier.ecrire(enTete + "M001;12;1;2027;1\nM002;12;2;2027\n");
        verifier(chargementRefuse(fichier, "ligne 4"),
                 "erreur : nombre de champs incorrect, ligne 4 citee");
    }
    {
        const FichierTemporaire fichier{"attributions_nombre.csv"};
        fichier.ecrire(enTete + "M001;12a;1;2027;1\n");
        verifier(chargementRefuse(fichier, "numeroChambre"),
                 "erreur : nombre invalide (12a) refuse");
    }
    {
        const FichierTemporaire fichier{"attributions_rang.csv"};
        fichier.ecrire(enTete + "M001;12;0;2027;1\n");
        verifier(chargementRefuse(fichier, "ligne 3"),
                 "erreur : invariant viole (rang 0), ligne citee");
    }
    {
        const FichierTemporaire fichier{"attributions_mois.csv"};
        fichier.ecrire(enTete + "M001;12;1;2027;13\n");
        verifier(chargementRefuse(fichier, "ligne 3"), "erreur : mois 13 refuse, ligne citee");
    }
    {
        const FichierTemporaire fichier{"attributions_doublon_matricule.csv"};
        fichier.ecrire(enTete + "M001;12;1;2027;1\nM001;13;2;2027;1\n");
        verifier(chargementRefuse(fichier, "matricule en double"),
                 "erreur : matricule en double refuse");
    }
    {
        const FichierTemporaire fichier{"attributions_doublon_rang.csv"};
        fichier.ecrire(enTete + "M001;12;1;2027;1\nM002;13;1;2027;1\n");
        verifier(chargementRefuse(fichier, "rang en double"), "erreur : rang en double refuse");
    }

    // --- Aucun import partiel : une seule ligne fausse invalide tout le fichier ---
    {
        const FichierTemporaire fichier{"attributions_partiel.csv"};
        fichier.ecrire(enTete + "M001;12;1;2027;1\nM002;12;2;2027;1\nM003;abc;3;2027;1\n");
        verifier(chargementRefuse(fichier, "ligne 5"),
                 "aucun import partiel : la 3e ligne fausse fait echouer tout le fichier");
    }

    // --- Prochain rang ---
    {
        const FichierTemporaire fichier{"attributions_prochain.csv"};
        fichier.ecrire(
            "prochainRang;1\nmatricule;numeroChambre;rang;annee;mois\nM001;12;1;2027;1\n");
        verifier(chargementRefuse(fichier, "prochainRang"),
                 "erreur : prochainRang trop petit refuse");
    }

    // --- Sauvegarde sure ---
    {
        const FichierTemporaire fichier{"attributions_sure.csv"};
        sauvegarderAttributions(fichier.chemin(), attendues, 4);

        bool refuse{false};
        try {
            sauvegarderAttributions(fichier.chemin(), {Attribution{"M;99", 5, 1, Mois{2027, 1}}},
                                    4);
        } catch (const std::invalid_argument&) {
            refuse = true;
        }
        verifier(refuse, "erreur : matricule contenant ';' refuse a la sauvegarde");
        verifier(chargerAttributions(fichier.chemin()).attributions == attendues,
                 "sauvegarde sure : le fichier precedent reste intact apres un refus");
        verifier(!fs::exists(fichier.chemin() + ".tmp"),
                 "aucun fichier temporaire laisse derriere");
    }

    return verification::bilan();
}
