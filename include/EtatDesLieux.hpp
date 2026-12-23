#pragma once

#include <string>
#include <iosfwd>
enum class TypeEtat
{
    Entree,
    Sortie
};

class EtatDesLieux
{
private:
    TypeEtat type_;
    std::string matricule_;
    int numeroChambre_;
    std::string observations_;

public:
    EtatDesLieux(TypeEtat type,
                 const std::string& matricule,
                 int numeroChambre,
                 const std::string& observations);

    [[nodiscard]] TypeEtat type() const noexcept;
    [[nodiscard]] const std::string& matricule() const noexcept;
    [[nodiscard]] int numeroChambre() const noexcept;
    [[nodiscard]] const std::string& observations() const noexcept;
    friend std::ostream& operator<<(std::ostream& os, const EtatDesLieux& etat);
};
