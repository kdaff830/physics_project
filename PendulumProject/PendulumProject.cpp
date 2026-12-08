
#include "PendulumProject.h"
#include "PendulumTests.h"
#include "PendulumPlots.h"
#include "Player.h"
#include <SFML/Graphics.hpp>
#include <cmath>
#include <numbers>
#include <algorithm>
#include <sstream>
#include <vector>
#include <iomanip>

std::vector<PlayerPoint> PredictPlayerPath(const Player& player, double direction, double platformTop, double dt, double initialVx, double initialVy) {
    std::vector<PlayerPoint> path;
    double x = player.position.x;
    double y = player.position.y;
    double vx = initialVx;
    double vy = initialVy;
    double radius = player.radius;
    double maxSpeed = player.moveSpeed;
    double targetX = direction > 0.0 ? 600.0 + radius : 400.0 - radius;
    path.push_back({x, y});
    for (int i = 0; i < 300; i++) {
      vx += direction * kPlayerSpeed * dt;
        if (vx > maxSpeed) vx = maxSpeed;
        if (vx < -maxSpeed) vx = -maxSpeed;
        x += vx * dt;
        if (!player.onGround) {
            vy += player.gravity * dt;
            y += vy * dt;
            if (y + radius >= platformTop && vy > 0.0)
            {
                y = platformTop - radius;
                vy = 0.0;
            }
        }
        else {
            y = platformTop - radius;
            vy = 0.0;
        }
        path.push_back({x, y});
        if (direction > 0.0 && x >= targetX) break;
        if (direction < 0.0 && x <= targetX) break;
    }
    return path;
}

PassageForecast CalculatePassage(const Pendulum& pendulum, const Player& player, sf::Vector2f pivotPosition, double scale, double platformTop) {
    PassageForecast result;
    const double horizon = std::max(8.0, 2.0 * pendulum.GetPeriod());
    double direction;
    if (player.position.x < 400.0) direction = 1.0;
    else if (player.position.x > 600.0) direction = -1.0;
    else if (std::abs(player.velocity.x) > 1.0) direction = player.velocity.x > 0.0 ? 1.0 : -1.0;
    else if (player.moveDirection != 0.0) direction = player.moveDirection > 0.0 ? 1.0 : -1.0;
    else direction = player.position.x < 500.0 ? 1.0 : -1.0;
    std::vector<PlayerPoint> currentPath = PredictPlayerPath(player, direction, platformTop, predictionDt, player.velocity.x, player.velocity.y);
    std::vector<PlayerPoint> waitingPath = PredictPlayerPath(player, direction, platformTop, predictionDt, 0.0, 0.0);
    if (currentPath.size() < 2 || waitingPath.size() < 2) return result;
    result.crossingTime = (waitingPath.size() - 1) * predictionDt;
    int maxWaitSteps = static_cast<int>(horizon / predictionDt);
    Pendulum predictedPendulum = pendulum;
    std::vector<sf::Vector2f> pendulumPositions;
    int totalSteps = maxWaitSteps + static_cast<int>(std::max(currentPath.size(), waitingPath.size()));
    for (int i = 0; i <= totalSteps; i++) {
        double d = predictedPendulum.GetCenterDistance();
        double centerX = pivotPosition.x + scale * d * std::sin(predictedPendulum.angle);
        double centerY = pivotPosition.y + scale * d * std::cos(predictedPendulum.angle);
        pendulumPositions.push_back(sf::Vector2f(static_cast<float>(centerX), static_cast<float>(centerY)));
        predictedPendulum.Step(predictionDt);
    }
    double collisionDistance = pendulum.radius * scale + player.radius + 2.0;
    auto isPathSafe = [&](const std::vector<PlayerPoint>& path, int startStep) {
        for (int i = 0; i < static_cast<int>(path.size()); i++) {
            int pendulumStep = startStep + i;
            if (pendulumStep >= static_cast<int>(pendulumPositions.size())) return false;
            double dx = path[i].x - pendulumPositions[pendulumStep].x;
            double dy = path[i].y - pendulumPositions[pendulumStep].y;
            double distance = std::sqrt(dx * dx + dy * dy);
            if (distance <= collisionDistance) return false;
        }
        return true;
    };
    result.safeNow = isPathSafe(currentPath, 0);
    int firstSafeStep = -1;
    int lastSafeStep = -1;
    for (int startStep = 0; startStep <= maxWaitSteps; startStep++) {
        bool safe = startStep == 0 ? result.safeNow : isPathSafe(waitingPath, startStep);
        if (safe)
        {
            if (firstSafeStep == -1) firstSafeStep = startStep;
            lastSafeStep = startStep;
        }
        else if (firstSafeStep != -1) break;
    }
    if (firstSafeStep != -1) {
        result.found = true;
        result.waitTime = firstSafeStep * predictionDt;
        result.startWindow = (lastSafeStep - firstSafeStep + 1) * predictionDt;
    }
    return result;
}

int main() {
    PrintInstructions();
    RunPendulumTests();
    std::vector<double> angle;
    std::vector<double> omega;
    std::vector<double> time;
    std::string resetPosition;

    sf::RenderWindow window(
        sf::VideoMode({ 1000, 700 }),
        "Pendulum Project"
    );

    window.setFramerateLimit(60);
    window.setKeyRepeatEnabled(false);

    Pendulum pendulum;
    Player player;

    double dt = 1.0 / 60.0;
    double initialAngle = pendulum.angle;
    double simulationTime = 0.0;

    bool paused = false;

    sf::Vector2f pivotPosition{ 500.f, 257.f };

    sf::CircleShape disk(110.f, 120);
    disk.setFillColor(sf::Color(130, 98,  90));
    disk.setOutlineColor(sf::Color(97,  53,  59));
    disk.setOutlineThickness(2.f);

    sf::RectangleShape rod;
    rod.setFillColor(sf::Color(20, 24, 30));
    rod.setOrigin({ 3.f, 0.f });
    rod.setPosition(pivotPosition);

    sf::CircleShape pivot(6.f);
    pivot.setOrigin({ 6.f, 6.f });
    pivot.setPosition(pivotPosition);
    pivot.setFillColor(sf::Color(90, 106, 110));

    sf::CircleShape center(5.f);
    center.setOrigin({ 5.f, 5.f });
    center.setFillColor(sf::Color(20, 24, 30));

    sf::RectangleShape platform;
    platform.setSize({1000.f, 200.f});
    platform.setPosition({0.f, 600.f});
    platform.setFillColor(sf::Color(108, 95, 44));

    sf::RectangleShape passageZone;
    double passageTop = pivotPosition.y + scale * (pendulum.rodLength + 2.0 * pendulum.radius);
    double passageBottom = platform.getGlobalBounds().position.y;
    passageZone.setPosition(sf::Vector2f(400.f, static_cast<float>(passageTop)));
    passageZone.setSize(sf::Vector2f(200.f, static_cast<float>(std::max(0.0, passageBottom - passageTop))));
    passageZone.setFillColor(sf::Color(200, 50, 50, 100));

    sf::RectangleShape box;
    box.setSize(sf::Vector2f(50.f, 50.f));
    box.setPosition(sf::Vector2f(250.f, 550.f));
    box.setFillColor(sf::Color(45, 76, 79));

    sf::Clock clock;
    sf::Clock titleClock;
    sf::Clock passageClock;
    PassageForecast passageInfo;

    Screen screen = Screen::Create(Dimension::Full(), Dimension::Fixed(30));
    Scale angleScale;
    Scale omegaScale;

    Scale phaseAScale;
    Scale phaseWScale;

    sf::VertexArray trajectory(sf::PrimitiveType::LineStrip);

    double accumulator = 0.0;

    while (window.isOpen())
    {
        double frameTime = std::min(clock.restart().asSeconds(), 0.25f);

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
                case Key::P:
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

                case Key::K:
                  pendulum.rodLength = std::max(0.2, pendulum.rodLength - 0.1);
                  reset = true;
                  break;

                case Key::L:
                  pendulum.rodLength = std::min(4.0, pendulum.rodLength + 0.1);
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

        if (passageClock.getElapsedTime().asSeconds() >= 0.1 || reset) {
            passageInfo = CalculatePassage(pendulum, player, pivotPosition, scale, platform.getGlobalBounds().position.y);
            if (passageInfo.safeNow) passageZone.setFillColor(sf::Color(55, 130, 94));
            else if (passageInfo.found) passageZone.setFillColor(sf::Color(222, 179, 8));
            else passageZone.setFillColor(sf::Color(131, 36, 30));
            passageClock.restart();
        }

        if (!paused)
        {
            player.HandleInput();
            accumulator += frameTime;

            while (accumulator >= dt)
            {
                pendulum.Step(dt);
                player.Step(dt, platform.getGlobalBounds());
                player.CheckCollisionWithBox(box.getGlobalBounds());
                player.CheckCollisionWithPendulum(pendulum, pivotPosition, scale);
                player.CheckCollisionWithPlatform(platform.getGlobalBounds());
                simulationTime += dt;
                accumulator -= dt;

                if (!time.empty() && simulationTime < time.back()) {
                  time.clear();
                  angle.clear();
                  omega.clear();
                  angleScale = Scale{};
                  omegaScale = Scale{};
                  phaseAScale = Scale{};
                  phaseWScale = Scale{};
                }

                time.push_back(simulationTime);
                angle.push_back(pendulum.angle);
                omega.push_back(pendulum.angularVelocity);

                while (time.back() - time.front() > graph_time_limit * 1.2) {
                  time.erase(time.begin());
                  angle.erase(angle.begin());
                  omega.erase(omega.begin());
                }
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
                if (passageInfo.found) {
                    if (passageInfo.safeNow) title << " | PASSAGE: SAFE NOW";
                    else title << " | WAIT: " << passageInfo.waitTime << " s";
                    title << " | START WINDOW: " << passageInfo.startWindow << " s";
                    title << " | CROSSING: " << passageInfo.crossingTime << " s";
                }
            window.setTitle(title.str());
            titleClock.restart();
        }

        if (!paused) {
          Element document = vbox({
              hbox({
                  vbox({
                      Plot(time, angle, "Angle(t)", angleScale) | flex,
                      Plot(time, omega, "Angular Velocity(t)", omegaScale) |
                          flex,
                  }) | flex,
                  PhaseTrajectory(angle, omega, phaseAScale, phaseWScale),
              }) | flex,
              text("t = " + std::to_string(simulationTime)),
          });

          screen.Clear();
          Render(screen, document);
        }

        std::cout << resetPosition;
        screen.Print();
        resetPosition = screen.ResetPosition();

        window.clear(sf::Color(161, 192, 194));

        window.draw(platform);
        window.draw(box);
        window.draw(passageZone);
        player.Draw(window);
        window.draw(rod);
        window.draw(disk);
        window.draw(center);
        window.draw(pivot);

        window.display();
    }

    return 0;
}
