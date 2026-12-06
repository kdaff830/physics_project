add_executable(PendulumProject
    PendulumProject.cpp
    PendulumProject.h
    Pendulum.cpp
    PendulumTests.h
    PendulumPlots.h
    Player.cpp
)

set_property(TARGET PendulumProject PROPERTY CXX_STANDARD 20)
set_property(TARGET PendulumProject PROPERTY CXX_STANDARD_REQUIRED ON)

if (WIN32)
    set(ftxui_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/../libs/ftxui-6.1.9-win64")
    set(ftxui_DIR  "${ftxui_ROOT}/lib/cmake/ftxui")
    set(SFML_ROOT  "${CMAKE_CURRENT_SOURCE_DIR}/../libs/SFML-3.0.2")
    set(SFML_DIR   "${SFML_ROOT}/lib/cmake/SFML")
endif()

find_package(ftxui 7 CONFIG REQUIRED)
find_package(SFML 3 REQUIRED COMPONENTS Graphics Window System)

target_link_libraries(PendulumProject PRIVATE
    SFML::Graphics
    SFML::Window
    SFML::System
    ftxui::screen
    ftxui::dom
)

if (WIN32)
    add_custom_command(TARGET PendulumProject POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${SFML_ROOT}/bin" "$<TARGET_FILE_DIR:PendulumProject>"
    )
    add_custom_command(TARGET PendulumProject POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${ftxui_ROOT}/bin" "$<TARGET_FILE_DIR:PendulumProject>"
    )
endif()