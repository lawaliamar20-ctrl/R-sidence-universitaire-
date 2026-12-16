#pragma once

#include <string>

enum class StatutDemande
{
    EnAttente,
    Acceptee,
    Refusee
};

class DemandeLogement
{
private:
    std::string reference_;
    std::string matriculeEtudiant_;
    std::string dateDemande_;
    std::string motif_;
    StatutDemande statut_;

public:
    DemandeLogement(const std::string& reference,
                    const std::string& matriculeEtudiant,
                    const std::string& dateDemande,
                    const std::string& motif);

    void accepter();
    void refuser();

    [[nodiscard]] const std::string& getReference() const;
    [[nodiscard]] const std::string& getMatriculeEtudiant() const;
    [[nodiscard]] StatutDemande getStatut() const;

    void afficherDemande() const;
};
