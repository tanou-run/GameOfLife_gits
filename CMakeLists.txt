cmake_minimum_required(VERSION 3.16)
project(JeuDeLaVie LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Threads REQUIRED)

add_library(moteur
    src/EtatCellule.cpp
    src/Cellule.cpp
    src/Grille.cpp
    src/Motif.cpp
    src/EntreesSorties.cpp
    src/Jeu.cpp
    src/Tests.cpp
    src/Menu.cpp
)
target_include_directories(moteur PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(moteur PUBLIC Threads::Threads)
target_compile_options(moteur PRIVATE -Wall -Wextra -Wpedantic)

add_executable(jeu_de_la_vie app/main.cpp)
target_link_libraries(jeu_de_la_vie PRIVATE moteur)

# L'interface graphique est construite automatiquement si SFML 3 est installee.
find_package(SFML 3 COMPONENTS Graphics Window System QUIET)
if(SFML_FOUND)
    message(STATUS "SFML 3 trouvee : activation de l'interface graphique.")
    add_library(interface_graphique gui/ModeGraphique.cpp gui/VueGrille.cpp)
    target_include_directories(interface_graphique PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
    target_link_libraries(interface_graphique PUBLIC moteur SFML::Graphics SFML::Window SFML::System)
    target_compile_options(interface_graphique PRIVATE -Wall -Wextra -Wpedantic)
    target_link_libraries(jeu_de_la_vie PRIVATE interface_graphique)
    target_compile_definitions(jeu_de_la_vie PRIVATE JEU_AVEC_SFML=1)
else()
    message(WARNING "SFML 3 non trouvee : seul le menu console sera disponible.")
endif()

add_executable(tests_jeu tests/test_main.cpp)
target_link_libraries(tests_jeu PRIVATE moteur)

enable_testing()
add_test(NAME tests_jeu COMMAND tests_jeu)
