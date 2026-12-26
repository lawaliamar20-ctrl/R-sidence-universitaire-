#pragma once

#include <iostream>

// Outils communs aux programmes de vérification : affichage OK / ECHEC et bilan.
namespace verification {

inline int echecs{0};

inline void verifier(bool condition, const char* description)
{
    std::cout << (condition ? "OK     " : "ECHEC  ") << description << '\n';
    if (!condition) {
        ++echecs;
    }
}

// Code de retour du programme : 0 si tout est OK, 1 sinon (lisible par ctest).
[[nodiscard]] inline int bilan()
{
    return echecs == 0 ? 0 : 1;
}

} // namespace verification
