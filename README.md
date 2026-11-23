# Assistant de jeu — Ctrl + Team

Assistant en C qui compte les points de n'importe quel jeu à partir d'une seule règle de comptage paramétrable. Les jeux (Blackjack, Uno, 7 Wonders…) ne sont que des réglages par défaut ; le mode Personnalisé permet de décrire son propre jeu.

Équipe : SERRAI Adnane, EL FADILY Marwane, FESTAL Samuel, EL ZAATARI Khaled.

## Arborescence

```
CMakeLists.txt
include/   en-têtes (.h)
src/       sources (.c)
tests/     tests unitaires GoogleTest
build/     généré, non versionné
```

Le cœur (sans entrée/sortie) est compilé dans la bibliothèque statique `coeur` (alias `ctrl::coeur`), utilisée par l'exécutable `assistant_jeu` et par les tests.

## Compiler, tester, installer

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
cmake --install build --prefix install
cpack --config build/CPackConfig.cmake
```

Options :
- `-DASSISTANT_BUILD_TESTS=OFF` pour ne pas compiler les tests.
- `-DCMAKE_BUILD_TYPE=Release` pour une version optimisée.

GoogleTest (v1.14.0) est utilisé s'il est installé, sinon il est téléchargé automatiquement avec `FetchContent` (connexion internet nécessaire la première fois).

## Pipeline GitLab

A chaque push, le fichier `.gitlab-ci.yml` lance un pipeline : le job `build` compile le projet avec CMake, puis le job `test` lance `ctest`. Le rapport de tests s'affiche dans l'onglet Tests du pipeline.

## Travail en équipe

- Une branche `feature/...` par fonctionnalité, partie de `dev`.
- Merge (pas de rebase), merge request relue par un autre membre avant la fusion.
- Includes avec chevrons : `#include <regle.h>`.
