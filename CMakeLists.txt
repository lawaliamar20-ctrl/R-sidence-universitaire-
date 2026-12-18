cmake_minimum_required(VERSION 3.28)
project(residences LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(residences
    src/main.cpp
    src/Etudiant.cpp
)

target_include_directories(residences PRIVATE include)

target_compile_options(residences PRIVATE
    -Wall
    -Wextra
)

# --- Vérifications (Membre 3) ---
enable_testing()

add_executable(verification_score
    verification/verification_score.cpp
    src/Score.cpp
)
target_include_directories(verification_score PRIVATE include)
target_compile_options(verification_score PRIVATE -Wall -Wextra -Wpedantic -Wshadow -Wconversion)
add_test(NAME verification_score COMMAND verification_score)
