cmake_minimum_required(VERSION 3.15)
project(CardBattleServer)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find packages
find_package(Crow CONFIG REQUIRED)

# Create executable
add_executable(card_battle_server src/main.cpp)

# Link libraries
target_link_libraries(card_battle_server PRIVATE Crow::Crow)

# Set output directory
set_target_properties(card_battle_server PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)