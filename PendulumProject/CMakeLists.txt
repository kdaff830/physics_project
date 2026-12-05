add_executable(PendulumProject
    PendulumProject.cpp
    PendulumProject.h
    Pendulum.cpp
    PendulumTests.h
)

set_property(TARGET PendulumProject PROPERTY CXX_STANDARD 20)

set(SFML_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/../libs/SFML-3.0.2")

set(SFML_DIR "${SFML_ROOT}/lib/cmake/SFML")

find_package(SFML 3 REQUIRED COMPONENTS Graphics Window System)

target_link_libraries(PendulumProject PRIVATE
    SFML::Graphics
    SFML::Window
    SFML::System
)

add_custom_command(TARGET PendulumProject POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    "${SFML_ROOT}/bin"
    "$<TARGET_FILE_DIR:PendulumProject>"
)