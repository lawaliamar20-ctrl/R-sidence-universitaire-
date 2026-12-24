cmake_minimum_required(VERSION 3.28)
project(residences LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(residences
    src/main.cpp
    src/Etudiant.cpp
    src/DemandeLogement.cpp
    src/Mois.cpp
    src/Montant.cpp
    src/SituationSociale.cpp
    src/Loyer.cpp
    src/Echeancier.cpp
    src/EtatDesLieux.cpp
    src/CsvLogement.cpp
    
    # Module : Residences, Batiments, Chambres
    chambre.cpp
    batiment.cpp
    residence.cpp
)


target_include_directories(residences PRIVATE include)

target_compile_options(residences PRIVATE
    -Wall
    -Wextra
)


# --- Avertissements stricts et vérifications ---
include(cmake/Avertissements.cmake)
target_compile_options(residences PRIVATE ${OPTIONS_AVERTISSEMENTS_STRICTES})

enable_testing()
add_subdirectory(verification)
# Liaison statique des bibliotheques MinGW sous Windows
if(MINGW)
    target_link_options(residences PRIVATE
        -static-libgcc
        -static-libstdc++
    )

    foreach(test_target
        verification_score
        verification_politiques
        verification_reference
        verification_departage
    )
        if(TARGET ${test_target})
            target_link_options(${test_target} PRIVATE
                -static-libgcc
                -static-libstdc++
            )
        endif()
    endforeach()
endif()
