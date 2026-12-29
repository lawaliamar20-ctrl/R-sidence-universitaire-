#pragma once

#include <stdexcept>
#include <type_traits>

// Role : refus d'une operation par une regle metier des residences (demande en double,
//        sortie d'un etudiant non loge, loyer sans logement...).
// Invariant : porte toujours un message ; derive de std::invalid_argument, donc un code qui
//             attrape l'exception standard continue de fonctionner.
class OperationRefusee : public std::invalid_argument {
  public:
    using std::invalid_argument::invalid_argument;
};

static_assert(std::is_nothrow_copy_constructible_v<OperationRefusee>);
