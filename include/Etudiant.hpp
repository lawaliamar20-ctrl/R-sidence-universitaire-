#pragma once

#include <optional>
#include <string>

class Etudiant
{
private:
    std::string matricule_;
    std::string nom_;
    std::string prenom_;

    std::string filiere_;
    std::string niveau_;
    std::optional<double> moyenne_;
    std::string telephone_;

public:
    // Constructeur
    Etudiant(const std::string& matricule,
             const std::string& nom,
             const std::string& prenom);

    // Compléter les informations
    void completerInformations(const std::string& filiere,
                               const std::string& niveau,
                               const std::string& telephone);

    // Modifier certaines informations
    void modifierTelephone(const std::string& telephone);
    void modifierMoyenne(double moyenne);

    // Vérifier si le dossier est complet
    [[nodiscard]] bool estComplet() const;

    // Accesseurs
    [[nodiscard]] const std::string& getMatricule() const;
    [[nodiscard]] const std::string& getNom() const;
    [[nodiscard]] const std::string& getPrenom() const;
    [[nodiscard]] const std::optional<double>& getMoyenne() const;

    // Afficher les informations
    void afficherInformations() const;
};
