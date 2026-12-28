#pragma once

#include "Loyer.hpp"

#include <vector>
#include <string>
/**
 * Rôle :
 * Gérer les loyers des étudiants, enregistrer les échéances,
 * suivre les paiements et identifier les loyers impayés.
 *
 * Invariant :
 * Un même étudiant ne peut pas avoir deux loyers enregistrés
 * pour le même mois dans cet échéancier.
 */
class Echeancier
{
private:
    std::vector<Loyer> loyers_;

public:
    void emettre(const Loyer& loyer);

    void payer(const std::string& matricule,
               const Mois& mois,
               const Montant& montant);

    [[nodiscard]] std::vector<Loyer> impayes(const Mois& mois) const;

    [[nodiscard]] std::size_t nombreLoyers() const noexcept;

    // Tous les loyers, pour la sauvegarde.
    [[nodiscard]] const std::vector<Loyer>& loyers() const noexcept { return loyers_; }
};
