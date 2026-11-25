# on cherche Google Test sur la machine, sinon on le telecharge
find_package(GTest QUIET)
if(NOT GTest_FOUND)
    message(STATUS "Google Test non trouve, telechargement...")
    include(FetchContent)
    FetchContent_Declare(
            googletest
            GIT_REPOSITORY https://github.com/google/googletest.git
            GIT_TAG v1.14.0
    )
    # Force le meme runtime CRT que le projet sous MSVC
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(googletest)
    message(STATUS "Google Test telecharge.")
else()
    message(STATUS "Google Test trouve")
endif()

include(GoogleTest)

# tests de la regle (Adnane)
add_executable(test_regle "test_regle.cpp")
target_link_libraries(test_regle PRIVATE ctrl::coeur GTest::gtest_main)
gtest_discover_tests(test_regle)

# tests du classement (Marwane)
add_executable(test_classement "test_classement.cpp")
target_link_libraries(test_classement PRIVATE ctrl::coeur GTest::gtest_main)
gtest_discover_tests(test_classement)

# tests de l'historique et du stockage (Khaled)
add_executable(test_historique "test_historique.cpp")
target_link_libraries(test_historique PRIVATE ctrl::coeur GTest::gtest_main)
gtest_discover_tests(test_historique)

add_executable(test_stockage "test_stockage.cpp")
target_link_libraries(test_stockage PRIVATE ctrl::coeur GTest::gtest_main)
gtest_discover_tests(test_stockage)

# tests de la saisie (Adnane)
add_executable(test_saisie "test_saisie.cpp")
target_link_libraries(test_saisie PRIVATE ctrl::interface GTest::gtest_main)
gtest_discover_tests(test_saisie)