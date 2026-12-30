// Menu du module Residences. Role : lire les saisies, appeler le service, afficher.
// Les regles d'attribution restent dans ServiceResidences ; les calculs dans statistique.

#include "CsvAttribution.hpp"
#include "CsvEtatDesLieux.hpp"
#include "CsvLogement.hpp"
#include "ErreurMetier.hpp"
#include "PolitiqueReference.hpp"
#include "ServiceResidences.hpp"
#include "Statistique.hpp"
#include "csv.hpp"

#include <algorithm>
#include <cctype>
#include <charconv>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <memory>
#include <optional>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace {

namespace fs = std::filesystem;

// Fin de l'entree standard (Ctrl+D) : on quitte sans rien enregistrer.
struct FinEntree {};

std::string lireLigne(const std::string& invite) {
    std::cout << invite << " : " << std::flush;
    std::string ligne;
    if (!std::getline(std::cin, ligne)) {
        throw FinEntree{};
    }
    if (!ligne.empty() && ligne.back() == '\r') {
        ligne.pop_back();
    }
    return ligne;
}

std::optional<long long> versNombre(const std::string& texte) {
    long long valeur{};
    const char* const fin{texte.data() + texte.size()};
    const auto resultat{std::from_chars(texte.data(), fin, valeur)};
    if (texte.empty() || resultat.ec != std::errc{} || resultat.ptr != fin) {
        return std::nullopt;
    }
    return valeur;
}

long long lireNombre(const std::string& invite, long long minimum, long long maximum) {
    while (true) {
        const auto valeur{versNombre(lireLigne(invite))};
        if (valeur && *valeur >= minimum && *valeur <= maximum) {
            return *valeur;
        }
        std::cout << "Saisie invalide : nombre entre " << minimum << " et " << maximum << ".\n";
    }
}

bool lireOuiNon(const std::string& invite) {
    while (true) {
        const std::string texte{lireLigne(invite + " (o/n)")};
        if (texte == "o" || texte == "O") {
            return true;
        }
        if (texte == "n" || texte == "N") {
            return false;
        }
        std::cout << "Repondre o ou n.\n";
    }
}

// Format : faculte (3 lettres), annee d'inscription (3 chiffres, 2025 -> 025), ordre d'arrivee
// (001 a 999). Exemple : INF025019. Rendu en majuscules.
std::string lireMatricule() {
    while (true) {
        std::string texte{lireLigne("Matricule (ex. INF025019)")};
        const bool valide{
            texte.size() == 9 &&
            std::ranges::all_of(texte.substr(0, 3),
                                [](unsigned char c) { return std::isalpha(c) != 0; }) &&
            std::ranges::all_of(texte.substr(3),
                                [](unsigned char c) { return std::isdigit(c) != 0; }) &&
            texte[3] == '0' && texte.substr(6) != "000"};
        if (valide) {
            std::ranges::transform(texte, texte.begin(), [](unsigned char c) {
                return static_cast<char>(std::toupper(c));
            });
            return texte;
        }
        std::cout << "Matricule invalide : 3 lettres, 3 chiffres d'annee, 3 chiffres d'ordre.\n";
    }
}

// La situation sociale se deduit de faits verifiables sur le dossier de l'etudiant.
SituationSociale deduireSituation(bool boursier) {
    if (boursier) {
        return SituationSociale::Precaire;
    }
    return lireOuiNon("Difficultes sociales, justificatif verifie") ? SituationSociale::Modeste
                                                                    : SituationSociale::Aucune;
}

// Texte libre, non vide ; ';' est le separateur du fichier.
std::string lireObservations(const std::string& invite) {
    while (true) {
        const std::string texte{lireLigne(invite + ", observations")};
        if (!texte.empty() && texte.find(';') == std::string::npos) {
            return texte;
        }
        std::cout << "Observations obligatoires, sans point-virgule.\n";
    }
}

Mois lireMois(const std::string& invite) {
    const int annee{static_cast<int>(lireNombre(invite + ", annee", 2000, 2100))};
    const auto mois{static_cast<unsigned int>(lireNombre(invite + ", mois", 1, 12))};
    return Mois{annee, mois};
}

struct Donnees {
    fs::path dossier;
    ServiceResidences service;
    Echeancier echeancier;
    std::vector<DemandeLogement> demandes; // demandes en attente, pour la sauvegarde
    std::vector<EtatDesLieux> etats;       // historique des entrees et sorties
};

std::string chemin(const fs::path& dossier, const char* nom) {
    return (dossier / nom).string();
}

// Ordre impose : chambres, service, restauration, puis demandes et loyers.
Donnees charger(const fs::path& dossier) {
    const std::string chambres{chemin(dossier, "chambres.csv")};
    Residence residence{"Residence universitaire", "Niamey"};
    std::string cause;
    if (!csv::chargerChambres(residence, chambres, &cause)) {
        throw std::runtime_error("Fichier absent ou invalide : " + chambres + " (" + cause + ")");
    }

    ServiceResidences service{std::move(residence), std::make_unique<PolitiqueReference>(),
                              Mois{2000, 1}}; // remplace a chaque attribution

    const std::string attributions{chemin(dossier, "attributions.csv")};
    if (fs::exists(attributions)) {
        auto sauvegarde{chargerAttributions(attributions)};
        service.restaurer(std::move(sauvegarde.attributions), sauvegarde.prochainRang);
    } else if (service.residence().getNombreOccupants() > 0) {
        throw std::runtime_error("Des chambres sont occupees mais " + attributions +
                                 " est absent.");
    }

    Donnees donnees{dossier, std::move(service), Echeancier{}, {}, {}};

    const std::string demandes{chemin(dossier, "demandes.csv")};
    if (fs::exists(demandes)) {
        for (const DemandeLogement& demande : chargerDemandes(demandes)) {
            donnees.service.deposerDemande(demande);
            donnees.demandes.push_back(demande);
        }
    }

    const std::string loyers{chemin(dossier, "loyers.csv")};
    if (fs::exists(loyers)) {
        for (const Loyer& loyer : chargerLoyers(loyers)) {
            donnees.echeancier.emettre(loyer);
        }
    }
    const std::string etats{chemin(dossier, "etats.csv")};
    if (fs::exists(etats)) {
        donnees.etats = chargerEtats(etats);
    }
    return donnees;
}

// Tout est ecrit sous des noms temporaires, puis renomme : un echec d'ecriture
// ne touche a aucun ancien fichier.
void sauvegarder(const Donnees& donnees) {
    const auto temporaire = [&donnees](const char* nom) {
        return chemin(donnees.dossier, nom) + ".tmp";
    };

    if (!csv::sauvegarderChambres(donnees.service.residence(), temporaire("chambres.csv"))) {
        throw std::runtime_error("Impossible d'enregistrer les chambres.");
    }
    sauvegarderAttributions(temporaire("attributions.csv"), donnees.service.attributions(),
                            donnees.service.prochainRang());
    sauvegarderDemandes(temporaire("demandes.csv"), donnees.demandes);
    sauvegarderLoyers(temporaire("loyers.csv"), donnees.echeancier.loyers());

    sauvegarderEtats(temporaire("etats.csv"), donnees.etats);

    for (const char* nom :
         {"chambres.csv", "attributions.csv", "demandes.csv", "loyers.csv", "etats.csv"}) {
        fs::rename(temporaire(nom), chemin(donnees.dossier, nom));
    }
}

std::optional<int> chambreOccupee(const Residence& residence, const std::string& matricule) {
    for (const Batiment& batiment : residence.getBatiments()) {
        for (const Chambre& chambre : batiment.getChambres()) {
            if (std::ranges::find(chambre.getOccupants(), matricule) !=
                chambre.getOccupants().end()) {
                return chambre.getNumero();
            }
        }
    }
    return std::nullopt;
}

void deposer(Donnees& donnees) {
    const std::string matricule{lireMatricule()};
    const int km{static_cast<int>(lireNombre("Distance du domicile (km)", 0, 5000))};
    const bool boursier{lireOuiNon("Boursier, attestation verifiee")};
    const SituationSociale situation{deduireSituation(boursier)};
    const int moyenne{static_cast<int>(lireNombre("Moyenne (0 a 20)", 0, 20))};
    const auto type{lireNombre("Chambre (1 simple, 2 double)", 1, 2) == 1 ? TypeChambre::Simple
                                                                          : TypeChambre::Double};
    const bool horsRegion{lireOuiNon("Domicile hors de la region de Niamey")};

    int depot{1};
    for (const DemandeLogement& d : donnees.demandes) {
        depot = std::max(depot, d.numeroDepot() + 1);
    }

    const DemandeLogement demande{matricule, km,   situation, moyenne,
                                  depot,     type, boursier,  horsRegion};
    donnees.service.deposerDemande(demande);
    donnees.demandes.push_back(demande);
    std::cout << "Demande enregistree, numero de depot " << depot << ".\n";
}

void afficherClassement(const Donnees& donnees) {
    const PolitiqueReference politique{};
    const auto classement{donnees.service.classement()};
    if (classement.empty()) {
        std::cout << "Aucune demande en attente.\n";
    }
    int place{1};
    for (const DemandeLogement& d : classement) {
        std::cout << place++ << ". " << d.matricule() << "  score " << politique.score(d).valeur()
                  << "  depot " << d.numeroDepot() << '\n';
    }
}

void attribuer(Donnees& donnees) {
    if (donnees.service.nombreEnAttente() == 0) {
        std::cout << "Aucune demande en attente.\n";
        return;
    }
    const Mois moisEntree{lireMois("Mois d'entree des nouvelles attributions")};
    const auto nouvelles{donnees.service.attribuer(moisEntree)};
    for (const Attribution& a : nouvelles) {
        std::cout << a.matricule() << " -> chambre " << a.numeroChambre() << " (rang " << a.rang()
                  << ")\n";
        std::erase_if(donnees.demandes,
                      [&a](const DemandeLogement& d) { return d.matricule() == a.matricule(); });
    }
    for (const Attribution& a : nouvelles) {
        const std::string texte{lireObservations("Entree de " + a.matricule() + " (chambre " +
                                                 std::to_string(a.numeroChambre()) + ")")};
        donnees.etats.emplace_back(TypeEtat::Entree, a.matricule(), a.numeroChambre(), texte);
    }
    std::cout << nouvelles.size() << " attribution(s), " << donnees.service.nombreEnAttente()
              << " demande(s) en attente.\n";
}

void emettreLoyer(Donnees& donnees) {
    const std::string matricule{lireMatricule()};
    if (!chambreOccupee(donnees.service.residence(), matricule)) {
        throw OperationRefusee("Loyer refuse : " + matricule + " n'est pas loge.");
    }
    const Mois mois{lireMois("Loyer")};
    const Montant montant{lireNombre("Montant (FCFA)", 1, 10'000'000)};
    donnees.echeancier.emettre(Loyer{matricule, mois, montant});
    std::cout << "Loyer emis.\n";
}

void payerLoyer(Donnees& donnees) {
    const std::string matricule{lireMatricule()};
    const Mois mois{lireMois("Loyer")};
    const Montant montant{lireNombre("Montant paye (FCFA)", 1, 10'000'000)};
    donnees.echeancier.payer(matricule, mois, montant);
    std::cout << "Paiement enregistre.\n";
}

// L'etat des lieux est prepare avant la sortie : un refus ne modifie rien.
void enregistrerSortie(Donnees& donnees) {
    const std::string matricule{lireMatricule()};
    const auto numero{chambreOccupee(donnees.service.residence(), matricule)};
    if (!numero) {
        throw OperationRefusee("Sortie refusee : " + matricule + " n'est pas loge.");
    }
    const EtatDesLieux etat{TypeEtat::Sortie, matricule, *numero,
                            lireObservations("Sortie de " + matricule)};
    donnees.etats.reserve(donnees.etats.size() + 1);
    donnees.service.liberer(matricule);
    donnees.etats.push_back(etat);
    std::cout << "Sortie enregistree.\n";
}

void afficherEtats(const Donnees& donnees) {
    if (donnees.etats.empty()) {
        std::cout << "Aucun etat des lieux.\n";
    }
    for (const EtatDesLieux& etat : donnees.etats) {
        std::cout << etat << "\n\n";
    }
}

void afficherOccupation(const Donnees& donnees) {
    for (const auto& element : statistique::occupationParBatiment(donnees.service.residence())) {
        std::cout << "Batiment " << element.batiment << " : " << element.occupees << '/'
                  << element.places << " places (" << element.taux() << " %)\n";
    }
}

void afficherImpayes(const Donnees& donnees) {
    const Mois mois{lireMois("Impayes")};
    for (const Loyer& loyer : donnees.echeancier.impayes(mois)) {
        std::cout << loyer.matricule() << " : reste " << loyer.impaye() << '\n';
    }
    const auto bilan{statistique::bilanImpayes(donnees.echeancier, mois)};
    std::cout << bilan.nombre << " impaye(s), dont " << bilan.nombrePartiels
              << " partiel(s), total " << bilan.total << '\n';
}

// Export pour un tableur francais : BOM UTF-8 et separateur ';'.
void exporter(const Donnees& donnees) {
    const Mois mois{lireMois("Impayes a exporter")};
    const auto ouvrir = [&donnees](const char* nom) {
        std::ofstream fichier{chemin(donnees.dossier, nom), std::ios::binary};
        fichier << "\xEF\xBB\xBF";
        return fichier;
    };

    auto attributions{ouvrir("export_attributions.csv")};
    attributions << "Matricule;Chambre;Rang;Annee;Mois\r\n";
    for (const Attribution& a : donnees.service.attributions()) {
        attributions << a.matricule() << ';' << a.numeroChambre() << ';' << a.rang() << ';'
                     << a.entree().annee() << ';' << a.entree().mois() << "\r\n";
    }

    auto impayes{ouvrir("export_impayes.csv")};
    impayes << "Matricule;Du;Paye;Reste\r\n";
    for (const Loyer& loyer : donnees.echeancier.impayes(mois)) {
        impayes << loyer.matricule() << ';' << loyer.montantDu().valeur() << ';'
                << loyer.montantPaye().valeur() << ';' << loyer.impaye().valeur() << "\r\n";
    }

    attributions.flush();
    impayes.flush();
    if (!attributions || !impayes) {
        throw std::runtime_error("Echec de l'export.");
    }
    std::cout << "Fichiers export_attributions.csv et export_impayes.csv ecrits.\n";
}

void afficherParc(const Residence& residence) {
    std::cout << residence.getNom() << " (" << residence.getAdresse() << ")\n"
              << residence.getNombreBatiments() << " batiment(s), " << residence.getNombreChambres()
              << " chambre(s), " << residence.getNombreOccupants() << " occupant(s), "
              << residence.getNombrePlacesDisponibles() << " place(s) disponible(s), occupation "
              << residence.getTauxOccupation() << " %\n";
    for (const Batiment& batiment : residence.getBatiments()) {
        std::cout << "Batiment " << batiment.getNom() << " : "
                  << batiment.getNombreChambresDisponibles() << " chambre(s) disponible(s), "
                  << batiment.getNombrePlacesDisponibles() << " place(s)\n";
        for (const Chambre& chambre : batiment.getChambres()) {
            const char* const type{chambre.getType() == TypeChambre::Simple ? "simple" : "double"};
            std::cout << "  " << chambre.getNumero() << ' ' << type << ' '
                      << chambre.getNombreOccupants() << '/' << chambre.getCapacite()
                      << (chambre.getEtat() == EtatChambre::Maintenance ? " en maintenance" : "")
                      << '\n';
        }
    }
}

int lireNumeroChambre() {
    return static_cast<int>(lireNombre("Numero de chambre", 1, 9999));
}

// Renvoie true si le parc a ete modifie.
bool gererParc(Donnees& donnees) {
    std::cout << " 1. Lister                  4. Supprimer un batiment\n"
                 " 2. Ajouter une chambre     5. Mettre en maintenance\n"
                 " 3. Supprimer une chambre   6. Fin de maintenance\n"
                 " 0. Retour\n";
    switch (lireNombre("Action", 0, 6)) {
    case 1:
        afficherParc(donnees.service.residence());
        return false;
    case 2: {
        const std::string batiment{lireLigne("Batiment (nouveau ou existant)")};
        const int numero{lireNumeroChambre()};
        const auto type{lireNombre("Chambre (1 simple, 2 double)", 1, 2) == 1
                            ? TypeChambre::Simple
                            : TypeChambre::Double};
        donnees.service.ajouterChambre(batiment, numero, type);
        break;
    }
    case 3:
        donnees.service.supprimerChambre(lireNumeroChambre());
        break;
    case 4:
        donnees.service.supprimerBatiment(lireLigne("Batiment"));
        break;
    case 5:
        donnees.service.changerMaintenance(lireNumeroChambre(), true);
        break;
    case 6:
        donnees.service.changerMaintenance(lireNumeroChambre(), false);
        break;
    default:
        return false;
    }
    std::cout << "Parc mis a jour (option 10 pour sauvegarder).\n";
    return true;
}

void afficherMenu() {
    std::cout << "\n 1. Deposer une demande      6. Emettre un loyer\n"
                 " 2. Voir le classement       7. Enregistrer un paiement\n"
                 " 3. Attribuer les chambres   8. Voir les impayes d'un mois\n"
                 " 4. Enregistrer une sortie   9. Exporter pour tableur\n"
                 " 5. Voir l'occupation       10. Sauvegarder\n"
                 "11. Voir les etats des lieux  12. Gerer batiments et chambres\n"
                 " 0. Quitter\n";
}

int executer(const fs::path& dossier) {
    std::cout << "Gestion des residences universitaires\n";
    Donnees donnees{charger(dossier)};
    bool modifie{false};

    while (true) {
        afficherMenu();
        const long long choix{lireNombre("Choix", 0, 12)};
        try {
            switch (choix) {
            case 0:
                if (!modifie || lireOuiNon("Quitter sans sauvegarder")) {
                    return 0;
                }
                break;
            case 1:
                deposer(donnees);
                modifie = true;
                break;
            case 2:
                afficherClassement(donnees);
                break;
            case 3:
                attribuer(donnees);
                modifie = true;
                break;
            case 4:
                enregistrerSortie(donnees);
                modifie = true;
                break;
            case 5:
                afficherOccupation(donnees);
                break;
            case 6:
                emettreLoyer(donnees);
                modifie = true;
                break;
            case 7:
                payerLoyer(donnees);
                modifie = true;
                break;
            case 8:
                afficherImpayes(donnees);
                break;
            case 9:
                exporter(donnees);
                break;
            case 10:
                sauvegarder(donnees);
                std::cout << "Sauvegarde effectuee.\n";
                modifie = false;
                break;
            case 11:
                afficherEtats(donnees);
                break;
            case 12:
                modifie = gererParc(donnees) || modifie;
                break;
            default:
                break;
            }
        } catch (const std::invalid_argument& erreur) {
            std::cout << "Refus : " << erreur.what() << '\n';
        } catch (const std::underflow_error& erreur) {
            std::cout << "Refus : " << erreur.what() << '\n';
        }
    }
}

// Premier lancement : copie les chambres d'exemple, sans jamais toucher a des donnees existantes.
void initialiserDonnees(const fs::path& dossier) {
    const fs::path exemple{"exemple/chambres.csv"};
    if (fs::exists(dossier / "chambres.csv") || fs::exists(dossier / "attributions.csv") ||
        !fs::exists(exemple)) {
        return;
    }
    fs::create_directories(dossier);
    fs::copy_file(exemple, dossier / "chambres.csv");
    std::cout << "Premier lancement : chambres d'exemple copiees dans " << dossier.string()
              << "/\n";
}

} // namespace

int main(int argc, char* argv[]) {
    const std::vector<std::string> arguments(argv + 1, argv + argc);
    fs::path dossier{"donnees"};

    if (arguments.size() == 1 && arguments[0] == "--aide") {
        std::cout << "Usage : menu [--donnees DOSSIER] [--aide] [--version]\n";
        return 0;
    }
    if (arguments.size() == 1 && arguments[0] == "--version") {
        std::cout << "menu residences 1.0\n";
        return 0;
    }
    if (arguments.size() == 2 && arguments[0] == "--donnees") {
        dossier = arguments[1];
    } else if (!arguments.empty()) {
        std::cerr << "Arguments invalides. Voir --aide.\n";
        return 1;
    }

    try {
        if (arguments.empty()) {
            initialiserDonnees(dossier);
        }
        return executer(dossier);
    } catch (const FinEntree&) {
        std::cerr << "\nFin de saisie : rien n'a ete enregistre depuis la derniere sauvegarde.\n";
        return 2;
    } catch (const std::exception& erreur) {
        std::cerr << "Erreur : " << erreur.what() << '\n';
        return 1;
    }
}
