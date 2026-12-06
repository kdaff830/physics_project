
#include "PendulumProject.h"
#include "PendulumTests.h"
#include "PendulumPlots.h"
#include <SFML/Graphics.hpp>
#include <cmath>
#include <numbers>
#include <algorithm>
#include <sstream>
#include <iomanip>



int main()
{
    PrintInstructions();
    RunPendulumTests();
    std::vector<double> angle;
    std::vector<double> omega;
    std::string resetPosition;

    sf::RenderWindow window(
        sf::VideoMode({ 1000, 700 }),
        "Pendulum Project"
    );

    window.setFramerateLimit(60);
    window.setKeyRepeatEnabled(false);

    Pendulum pendulum;

    double dt = 1.0 / 60.0;
    double initialAngle = pendulum.angle;
    double simulationTime = 0.0;

    bool paused = false;

    const float scale = 110.f;
    sf::Vector2f pivotPosition{ 500.f, 230.f };

    sf::CircleShape disk(110.f, 120);
    disk.setFillColor(sf::Color(100, 190, 150));
    disk.setOutlineColor(sf::Color(160, 220, 190));
    disk.setOutlineThickness(2.f);

    sf::RectangleShape rod;
    rod.setFillColor(sf::Color(146, 153, 163));
    rod.setOrigin({ 3.f, 0.f });
    rod.setPosition(pivotPosition);

    sf::CircleShape pivot(6.f);
    pivot.setOrigin({ 6.f, 6.f });
    pivot.setPosition(pivotPosition);
    pivot.setFillColor(sf::Color::White);

    sf::CircleShape center(5.f);
    center.setOrigin({ 5.f, 5.f });
    center.setFillColor(sf::Color(20, 24, 30));

    sf::Clock clock;
    sf::Clock titleClock;

    Screen screen = Screen::Create(Dimension::Full(), Dimension::Fixed(30));
    Scale angleScale;
    Scale omegaScale;

    Scale phaseAScale;
    Scale phaseWScale;

    sf::VertexArray trajectory(sf::PrimitiveType::LineStrip);

    

    double accumulator = 0.0;

    while (window.isOpen())
    {
        double frameTime = std::min(
            clock.restart().asSeconds(), 0.25f
        );

        bool reset = false;

        while (const auto event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();

            if (const auto* key =
                event->getIf<sf::Event::KeyPressed>())
            {
                using Key = sf::Keyboard::Key;

                switch (key->code)
                {
                case Key::Space:
                    paused = !paused;
                    frameTime = 0.0;
                    break;

                case Key::R:
                    reset = true;
                    break;

                case Key::Num1:
                    pendulum.mass = std::max(
                        0.5, pendulum.mass - 0.5);
                    reset = true;
                    break;

                case Key::Num2:
                    pendulum.mass = std::min(
                        20.0, pendulum.mass + 0.5);
                    reset = true;
                    break;

                case Key::Num3:
                    pendulum.radius = std::max(
                        0.3, pendulum.radius - 0.1);
                    reset = true;
                    break;

                case Key::Num4:
                    pendulum.radius = std::min(
                        1.5, pendulum.radius + 0.1);
                    reset = true;
                    break;

                case Key::Num5:
                    pendulum.damping = std::max(
                        0.0, pendulum.damping - 0.1);
                    reset = true;
                    break;

                case Key::Num6:
                    pendulum.damping = std::min(
                        5.0, pendulum.damping + 0.1);
                    reset = true;
                    break;

                case Key::Num7:
                    initialAngle = std::max(
                        0.05, initialAngle - 0.1);
                    reset = true;
                    break;

                case Key::Num8:
                    initialAngle = std::min(
                        std::numbers::pi,
                        initialAngle + 0.1);
                    reset = true;
                    break;

                case Key::Num9:
                    dt = std::max(1.0 / 240.0, dt / 2.0);
                    reset = true;
                    break;

                case Key::Num0:
                    dt = std::min(0.1, dt * 2.0);
                    reset = true;
                    break;

                default:
                    break;
                }
            }
        }

        if (!window.isOpen())
            break;

        if (reset)
        {
            pendulum.Reset(initialAngle);

            simulationTime = 0.0;
            accumulator = 0.0;
            frameTime = 0.0;
        }

        if (!paused)
        {
            accumulator += frameTime;

            while (accumulator >= dt)
            {
                pendulum.Step(dt);

                simulationTime += dt;
                accumulator -= dt;
            }
        }

        float r = static_cast<float>(
            pendulum.radius * scale);

        float d = static_cast<float>(
            pendulum.GetCenterDistance() * scale);

        float x = pivotPosition.x +
            d * static_cast<float>(
                std::sin(pendulum.angle));

        float y = pivotPosition.y +
            d * static_cast<float>(
                std::cos(pendulum.angle));

        disk.setRadius(r);
        disk.setOrigin({ r, r });
        disk.setPosition({ x, y });

        center.setPosition({ x, y });

        rod.setSize({ 6.f, d });
        rod.setRotation(
            sf::radians(static_cast<float>(-pendulum.angle))
        );

        if (reset || titleClock.getElapsedTime().asSeconds() >= 0.1f)
        {
            std::ostringstream title;

            title << std::fixed << std::setprecision(2)
                << (paused ? "Paused | " : "Running | ")
                << "m=" << pendulum.mass
                << " | R=" << pendulum.radius
                << " | L=" << pendulum.rodLength
                << " | k=" << pendulum.damping
                << " | a0=" << initialAngle
                << " | E=" << pendulum.GetEnergy()
                << " | t=" << simulationTime
                << std::setprecision(4)
                << " | dt=" << dt;

            window.setTitle(title.str());
            titleClock.restart();
        }

        angle.push_back(pendulum.angle);
        omega.push_back(pendulum.angularVelocity);
        if (angle.size() > 1000) {
          angle.erase(angle.begin());
          omega.erase(omega.begin());
        }

        Element document = vbox({
            hbox({
                vbox({
                    Plot(angle, "angle(t)", angleScale) | flex,
                    Plot(omega, "angularVelocity(t)", omegaScale) | flex,
                }) | flex,
                PhaseTrajectory(angle, omega, phaseAScale, phaseWScale),
            }) | flex, text("t = " + std::to_string(simulationTime)),
        });

        screen.Clear();
        Render(screen, document);

        std::cout << resetPosition;
        screen.Print();
        resetPosition = screen.ResetPosition();

        window.clear(sf::Color(20, 24, 30));

        window.draw(rod);
        window.draw(disk);
        window.draw(center);
        window.draw(pivot);

        window.display();
    }

    return 0;
}
