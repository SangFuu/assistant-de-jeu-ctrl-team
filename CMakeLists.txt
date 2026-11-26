cmake_minimum_required(VERSION 3.20)
project(AssistantJeu VERSION 1.0 LANGUAGES C CXX)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set_property(GLOBAL PROPERTY USE_FOLDERS ON)

include(GNUInstallDirs)

option(ASSISTANT_BUILD_TESTS "Compiler les tests unitaires" ON)

message(STATUS "PARAMETRAGE DE L'ASSISTANT DE JEU")
message(STATUS "ASSISTANT_BUILD_TESTS = ${ASSISTANT_BUILD_TESTS}")

find_package(SQLite3 REQUIRED)

# le coeur du projet (sans printf ni scanf) dans une bibliotheque statique,
# utilisee par l'executable ET par les tests
set(HEADERS
        "include/regle.h"
        "include/classement.h"
        "include/historique.h"
        "include/stockage.h"
)

set(SOURCES # attention pas de main.c !
        "src/regle.c"
        "src/classement.c"
        "src/joueur.c"
        "src/partie.c"
        "src/historique.c"
        "src/stockage.c"
)

add_library(coeur STATIC ${SOURCES} ${HEADERS})
target_include_directories(coeur PUBLIC "include")
target_link_libraries(coeur PUBLIC SQLite::SQLite3)
add_library(ctrl::coeur ALIAS coeur)

# l'interface avec l'utilisateur (printf, scanf) : saisie et mode personnalise
# elle est separee du coeur, qui reste sans entree/sortie
add_library(interface STATIC
    "src/saisie.c"
    "src/personnalise.c"
    "include/saisie.h"
    "include/personnalise.h"
)
target_include_directories(interface PUBLIC "include")
target_link_libraries(interface PUBLIC ctrl::coeur)
add_library(ctrl::interface ALIAS interface)

# le programme principal
add_executable(assistant_jeu
        "src/main.c"
        "src/assistant_ia.c"
)
target_link_libraries(assistant_jeu PRIVATE ctrl::interface)
# installation et paquet (cpack)
install(TARGETS assistant_jeu RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})

set(CPACK_PACKAGE_NAME "AssistantJeu")
set(CPACK_PACKAGE_VERSION ${PROJECT_VERSION})
set(CPACK_PACKAGE_VENDOR "Universite de Poitiers")
set(CPACK_GENERATOR "ZIP;TGZ")

## partie des tests

if(ASSISTANT_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()

include(CPack)