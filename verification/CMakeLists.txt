# Programmes de vérification (Membre 3).
add_executable(verification_score
    verification_score.cpp
    ${PROJECT_SOURCE_DIR}/src/Score.cpp
)
target_include_directories(verification_score PRIVATE ${PROJECT_SOURCE_DIR}/include)
target_compile_options(verification_score PRIVATE -Wall -Wextra ${OPTIONS_AVERTISSEMENTS_STRICTES})
add_test(NAME verification_score COMMAND verification_score)

# Service d'attribution (Membre 3) : orchestre la résidence du Membre 1 et les règles ci-dessous.
add_library(service STATIC
    ${PROJECT_SOURCE_DIR}/src/ServiceResidences.cpp
    ${PROJECT_SOURCE_DIR}/src/chambre.cpp
    ${PROJECT_SOURCE_DIR}/src/batiment.cpp
    ${PROJECT_SOURCE_DIR}/src/residence.cpp
)
target_include_directories(service PUBLIC ${PROJECT_SOURCE_DIR}/include ${PROJECT_SOURCE_DIR})
target_link_libraries(service PUBLIC attribution)
target_compile_options(service PRIVATE -Wall -Wextra ${OPTIONS_AVERTISSEMENTS_STRICTES})

add_executable(verification_service verification_service.cpp)
target_link_libraries(verification_service PRIVATE service)
target_compile_options(verification_service PRIVATE -Wall -Wextra ${OPTIONS_AVERTISSEMENTS_STRICTES})
add_test(NAME verification_service COMMAND verification_service)

# Bibliothèque des règles d'attribution (Membre 3), réutilisée par les vérifications.
add_library(attribution STATIC
    ${PROJECT_SOURCE_DIR}/src/Score.cpp
    ${PROJECT_SOURCE_DIR}/src/PolitiqueAttribution.cpp
    ${PROJECT_SOURCE_DIR}/src/PolitiqueReference.cpp
    ${PROJECT_SOURCE_DIR}/src/Departage.cpp
    ${PROJECT_SOURCE_DIR}/src/DemandeLogement.cpp
    ${PROJECT_SOURCE_DIR}/src/SituationSociale.cpp
    ${PROJECT_SOURCE_DIR}/src/Attribution.cpp
    ${PROJECT_SOURCE_DIR}/src/CsvAttribution.cpp
    ${PROJECT_SOURCE_DIR}/src/Mois.cpp
)
target_include_directories(attribution PUBLIC ${PROJECT_SOURCE_DIR}/include)
target_compile_options(attribution PRIVATE -Wall -Wextra ${OPTIONS_AVERTISSEMENTS_STRICTES})

add_executable(verification_csv_attribution verification_csv_attribution.cpp)
target_link_libraries(verification_csv_attribution PRIVATE attribution)
target_compile_options(verification_csv_attribution PRIVATE -Wall -Wextra ${OPTIONS_AVERTISSEMENTS_STRICTES})
add_test(NAME verification_csv_attribution COMMAND verification_csv_attribution)

add_executable(verification_politiques verification_politiques.cpp)
target_link_libraries(verification_politiques PRIVATE attribution)
target_compile_options(verification_politiques PRIVATE -Wall -Wextra ${OPTIONS_AVERTISSEMENTS_STRICTES})
add_test(NAME verification_politiques COMMAND verification_politiques)

add_executable(verification_reference verification_reference.cpp)
target_link_libraries(verification_reference PRIVATE attribution)
target_compile_options(verification_reference PRIVATE -Wall -Wextra ${OPTIONS_AVERTISSEMENTS_STRICTES})
add_test(NAME verification_reference COMMAND verification_reference)

add_executable(verification_departage verification_departage.cpp)
target_link_libraries(verification_departage PRIVATE attribution)
target_compile_options(verification_departage PRIVATE -Wall -Wextra ${OPTIONS_AVERTISSEMENTS_STRICTES})
add_test(NAME verification_departage COMMAND verification_departage)

# Tests de Residences, Batiments et Chambres
add_executable(verification_residence
    verification_residence.cpp
    ../src/chambre.cpp
    ../src/batiment.cpp
    ../src/residence.cpp
)

target_include_directories(verification_residence PRIVATE
    ${PROJECT_SOURCE_DIR}
    ${PROJECT_SOURCE_DIR}/include
)

target_compile_options(verification_residence PRIVATE
    -Wall
    -Wextra
    -Wshadow
)

if(MINGW)
    target_link_options(verification_residence PRIVATE
        -static-libgcc
        -static-libstdc++
    )
endif()

add_test(
    NAME verification_residence
    COMMAND verification_residence
)

# Tests CSV du Membre 1

add_executable(verification_csv
    verification_csv.cpp
    ../src/chambre.cpp
    ../src/batiment.cpp
    ../src/residence.cpp
    ../src/csv.cpp
)

target_include_directories(verification_csv PRIVATE
    ${PROJECT_SOURCE_DIR}
    ${PROJECT_SOURCE_DIR}/include
)

target_compile_options(verification_csv PRIVATE
    -Wall
    -Wextra
    -Wshadow
)

if(MINGW)
    target_link_options(verification_csv PRIVATE
        -static-libgcc
        -static-libstdc++
    )
endif()

add_test(
    NAME verification_csv
    COMMAND verification_csv
)

set_tests_properties(verification_csv PROPERTIES
    WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
)
add_executable(verification_attribution verification_attribution.cpp)
target_link_libraries(verification_attribution PRIVATE attribution)
target_compile_options(verification_attribution PRIVATE -Wall -Wextra ${OPTIONS_AVERTISSEMENTS_STRICTES})
add_test(NAME verification_attribution COMMAND verification_attribution)

# Statistiques (Membre 3) : s'appuie sur la résidence du Membre 1 et l'échéancier du Membre 2.
add_library(statistique STATIC
    ${PROJECT_SOURCE_DIR}/src/Statistique.cpp
    ${PROJECT_SOURCE_DIR}/src/Echeancier.cpp
    ${PROJECT_SOURCE_DIR}/src/Loyer.cpp
    ${PROJECT_SOURCE_DIR}/src/Montant.cpp
    ${PROJECT_SOURCE_DIR}/src/chambre.cpp
    ${PROJECT_SOURCE_DIR}/src/batiment.cpp
    ${PROJECT_SOURCE_DIR}/src/residence.cpp
)
target_include_directories(statistique PUBLIC ${PROJECT_SOURCE_DIR}/include ${PROJECT_SOURCE_DIR})
target_link_libraries(statistique PUBLIC attribution)
target_compile_options(statistique PRIVATE -Wall -Wextra ${OPTIONS_AVERTISSEMENTS_STRICTES})

add_executable(verification_statistique verification_statistique.cpp)
target_link_libraries(verification_statistique PRIVATE statistique)
target_compile_options(verification_statistique PRIVATE -Wall -Wextra ${OPTIONS_AVERTISSEMENTS_STRICTES})
add_test(NAME verification_statistique COMMAND verification_statistique)

file(MAKE_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/donnees)

# Etats des lieux et exception metier (Membre 3).
add_executable(verification_etats
    verification_etats.cpp
    ${PROJECT_SOURCE_DIR}/src/EtatDesLieux.cpp
    ${PROJECT_SOURCE_DIR}/src/CsvEtatDesLieux.cpp
)
target_include_directories(verification_etats PRIVATE ${PROJECT_SOURCE_DIR}/include)
target_compile_options(verification_etats PRIVATE -Wall -Wextra ${OPTIONS_AVERTISSEMENTS_STRICTES})
add_test(NAME verification_etats COMMAND verification_etats)
