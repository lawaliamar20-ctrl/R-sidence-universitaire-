# Programmes de vérification (Membre 3).
add_executable(verification_score
    verification_score.cpp
    ${PROJECT_SOURCE_DIR}/src/Score.cpp
)
target_include_directories(verification_score PRIVATE ${PROJECT_SOURCE_DIR}/include)
target_compile_options(verification_score PRIVATE -Wall -Wextra ${OPTIONS_AVERTISSEMENTS_STRICTES})
add_test(NAME verification_score COMMAND verification_score)

# Bibliothèque des règles d'attribution (Membre 3), réutilisée par les vérifications.
add_library(attribution STATIC
    ${PROJECT_SOURCE_DIR}/src/Score.cpp
    ${PROJECT_SOURCE_DIR}/src/PolitiqueAttribution.cpp
    ${PROJECT_SOURCE_DIR}/src/PolitiqueReference.cpp
    ${PROJECT_SOURCE_DIR}/src/Departage.cpp
    ${PROJECT_SOURCE_DIR}/src/DemandeLogement.cpp
    ${PROJECT_SOURCE_DIR}/src/SituationSociale.cpp
)
target_include_directories(attribution PUBLIC ${PROJECT_SOURCE_DIR}/include)
target_compile_options(attribution PRIVATE -Wall -Wextra ${OPTIONS_AVERTISSEMENTS_STRICTES})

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
    ../chambre.cpp
    ../batiment.cpp
    ../residence.cpp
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
    ../chambre.cpp
    ../batiment.cpp
    ../residence.cpp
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
    WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}
)