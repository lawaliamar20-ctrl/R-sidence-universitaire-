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
