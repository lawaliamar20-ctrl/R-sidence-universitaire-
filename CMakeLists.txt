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
    chambre.cpp
    batiment.cpp
    residence.cpp
)

target_include_directories(residences PRIVATE include)

target_compile_options(residences PRIVATE
    -Wall
    -Wextra
)

add_executable(verification_persistance
    verification/verification_persistance.cpp
    src/DemandeLogement.cpp
    src/SituationSociale.cpp
    src/Mois.cpp
    src/Montant.cpp
    src/Loyer.cpp
    src/CsvLogement.cpp
)

target_include_directories(verification_persistance PRIVATE
    include
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_compile_options(verification_persistance PRIVATE
    -Wall
    -Wextra
)

# --- Avertissements stricts et vérifications ---
include(cmake/Avertissements.cmake)
target_compile_options(residences PRIVATE ${OPTIONS_AVERTISSEMENTS_STRICTES})

enable_testing()
add_test(NAME verification_persistance COMMAND verification_persistance)
add_subdirectory(verification)

# Liaison statique des bibliotheques MinGW sous Windows
if(MINGW)
    foreach(cible residences verification_persistance)
        target_link_options(${cible} PRIVATE -static-libgcc -static-libstdc++)
    endforeach()
endif()
