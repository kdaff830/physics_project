add_executable(PendulumProject
    PendulumProject.cpp
    PendulumProject.h
    Pendulum.cpp
    PendulumTests.h
    PendulumPlots.h
)

set_property(TARGET PendulumProject PROPERTY CXX_STANDARD 20)

set(SFML_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/../libs/SFML-3.0.2")

set(SFML_DIR "${SFML_ROOT}/lib/cmake/SFML")

set(ftxui_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/../libs/ftxui-6.1.9-win64")

set(ftxui_DIR "${ftxui_ROOT}/lib/cmake/ftxui")

find_package(ftxui 6 CONFIG REQUIRED)

find_package(SFML 3 REQUIRED COMPONENTS Graphics Window System)

target_link_libraries(PendulumProject PRIVATE
    SFML::Graphics
    SFML::Window
    SFML::System
    ftxui::screen
    ftxui::dom
)

add_custom_command(TARGET PendulumProject POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    "${SFML_ROOT}/bin"
    "${ftxui_ROOT}/bin"
    "$<TARGET_FILE_DIR:PendulumProject>"
)