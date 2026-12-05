
#include "PendulumProject.h"
#include "PendulumTests.h"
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

    const float scale = 140.f;
    sf::Vector2f pivotPosition{ 500.f, 220.f };

    sf::CircleShape disk(140.f, 120);
    disk.setFillColor(sf::Color(100, 190, 150));
    disk.setOutlineColor(sf::Color(160, 220, 190));
    disk.setOutlineThickness(2.f);

    sf::CircleShape pivot(6.f);
    pivot.setOrigin({ 6.f, 6.f });
    pivot.setPosition(pivotPosition);
    pivot.setFillColor(sf::Color::White);

    sf::CircleShape center(5.f);
    center.setOrigin({ 5.f, 5.f });
    center.setFillColor(sf::Color(20, 24, 30));

    sf::Clock clock;
    sf::Clock titleClock;
    double accumulator = 0.0;

    while (window.isOpen())
    {
        double frameTime = std::min(
            clock.restart().asSeconds(), 0.25f
        );

        bool reset = false;

        // INPUT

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
                    pendulum.mass += 0.5;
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
                    pendulum.damping += 0.1;
                    reset = true;
                    break;

                case Key::Num7:
                    initialAngle = std::max(
                        0.05, initialAngle - 0.1);
                    reset = true;
                    break;

                case Key::Num8:
                    initialAngle = std::min(
                        std::numbers::pi / 2.0,
                        initialAngle + 0.1);
                    reset = true;
                    break;

                case Key::Num9:
                    dt = std::max(1.0 / 240.0, dt / 2.0);
                    reset = true;
                    break;

                case Key::Num0:
                    dt = std::min(0.2, dt * 2.0);
                    reset = true;
                    break;

                default:
                    break;
                }
            }
        }

        if (!window.isOpen())
            break;

        // RESET

        if (reset)
        {
            pendulum.Reset(initialAngle);
            simulationTime = 0.0;
            accumulator = 0.0;
            frameTime = 0.0;
        }

        // SIMULATION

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

        // GEOMETRY

        float r = static_cast<float>(
            pendulum.radius * scale);

        float x = pivotPosition.x +
            r * static_cast<float>(
                std::sin(pendulum.angle));

        float y = pivotPosition.y +
            r * static_cast<float>(
                std::cos(pendulum.angle));

        disk.setRadius(r);
        disk.setOrigin({ r, r });
        disk.setPosition({ x, y });

        center.setPosition({ x, y });

        // WINDOW TITLE

        if (reset || titleClock.getElapsedTime().asSeconds() >= 0.1f)
        {
            std::ostringstream title;

            title << std::fixed << std::setprecision(2)
                << (paused ? "[PAUSED] " : "[RUNNING] ")
                << "m=" << pendulum.mass
                << " | R=" << pendulum.radius
                << " | k=" << pendulum.damping
                << " | a0=" << initialAngle
                << " | E=" << pendulum.GetEnergy()
                << std::setprecision(4)
                << " | dt=" << dt;

            window.setTitle(title.str());
            titleClock.restart();
        }

        // RENDERING

        window.clear(sf::Color(20, 24, 30));

        window.draw(disk);
        window.draw(center);
        window.draw(pivot);

        window.display();
    }

    return 0;
}
