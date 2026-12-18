cmake_minimum_required(VERSION 3.20)
project(SecureExplorer VERSION 0.1.0 LANGUAGES CXX)

# 1. Padrão C++20 estrito e exportação de comandos para o CLion
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# 2. Flags de aviso do compilador (pega bugs cedo como um engenheiro sênior)
if(CMAKE_CXX_COMPILER_ID MATCHES "Clang|AppleClang|GNU")
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# 3. Localiza a libsodium instalada via Homebrew no macOS (Apple Silicon / Intel)
find_package(PkgConfig REQUIRED)
pkg_check_modules(LIBSODIUM REQUIRED IMPORTED_TARGET libsodium)

# 4. Biblioteca Core (Toda a lógica desacoplada da UI)
add_library(explorer_core
    src/fs/FileSystemManager.cpp
    src/filter/FileFilter.cpp
)
target_include_directories(explorer_core PUBLIC src)
target_link_libraries(explorer_core PUBLIC PkgConfig::LIBSODIUM)

# 5. Executável Principal do Aplicativo
add_executable(SecureExplorer src/main.cpp)
target_link_libraries(SecureExplorer PRIVATE explorer_core)

# 6. Configuração do GoogleTest (Baixado e compilado automaticamente)
set(GTEST_BASE "https://github.com")
set(GTEST_PATH "/google/googletest/archive/refs/tags/v1.15.2.zip")

include(FetchContent)
FetchContent_Declare(
        googletest
        URL "${GTEST_BASE}${GTEST_PATH}"
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
FetchContent_MakeAvailable(googletest)

enable_testing()
add_executable(explorer_tests
    tests/fs_test.cpp
    tests/filter_test.cpp
)
target_link_libraries(explorer_tests PRIVATE explorer_core GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(explorer_tests)

