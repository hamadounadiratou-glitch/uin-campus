configure_file(config.hpp.in
    ${CMAKE_CURRENT_BINARY_DIR}/generated/uincampus/config.hpp
    @ONLY)

add_library(uincampus_core
    version.cpp
    regles.cpp
    saisie.cpp
    calculs.cpp
    note.cpp
    ue.cpp
    etudiant.cpp
    evaluation.cpp
    personne.cpp
    enseignant.cpp
    administratif.cpp
    matricule.cpp
    promotion.cpp
    semestre.cpp)

add_library(uin::core ALIAS uincampus_core)

target_include_directories(uincampus_core PUBLIC
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_CURRENT_BINARY_DIR}/generated)

target_compile_features(uincampus_core PUBLIC cxx_std_20)
