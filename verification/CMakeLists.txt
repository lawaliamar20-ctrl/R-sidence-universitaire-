# Programmes de vérification (Membre 3).
add_executable(verification_score
    verification_score.cpp
    ${PROJECT_SOURCE_DIR}/src/Score.cpp
)
target_include_directories(verification_score PRIVATE ${PROJECT_SOURCE_DIR}/include)
target_compile_options(verification_score PRIVATE -Wall -Wextra ${OPTIONS_AVERTISSEMENTS_STRICTES})
add_test(NAME verification_score COMMAND verification_score)
