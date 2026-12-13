cmake_minimum_required(VERSION 3.28)
project(residences LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(residences
    src/main.cpp
    src/Etudiant.cpp
    src/DemandeLogement.cpp
    src/Paiement.cpp)
target_include_directories(residences PRIVATE include)
target_compile_options(residences PRIVATE -Wall -Wextra)
target_sources(residences PRIVATE src/CsvEtudiant.cpp)
target_sources(residences PRIVATE src/CsvLogement.cpp)
target_sources(residences PRIVATE chambre.cpp)
