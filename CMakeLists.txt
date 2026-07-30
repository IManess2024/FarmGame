cmake_minimum_required(VERSION 3.28)

project(SFMLTemplate LANGUAGES CXX)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)



find_package(SFML 3 REQUIRED COMPONENTS Graphics Audio)



add_executable(farm_game main.cpp)

# Copy game images beside the executable after every build.
add_custom_command(
    TARGET farm_game POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${CMAKE_SOURCE_DIR}/Textures
            $<TARGET_FILE_DIR:farm_game>/Textures
)

target_compile_features(farm_game PRIVATE cxx_std_17)
target_link_libraries(farm_game PRIVATE SFML::Graphics SFML::Audio)

set_property(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR} PROPERTY VS_STARTUP_PROJECT sfml_template)
