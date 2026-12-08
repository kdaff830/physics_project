#pragma once
#include "PendulumProject.h"
#include <SFML/Graphics.hpp>
#include <cmath>

constexpr double kRestitution = 0.6;
constexpr double kPlayerSpeed = 1200.0;

struct PassageForecast {
  bool found = false;
  bool safeNow = false;
  double waitTime = 0.0;
  double startWindow = 0.0;
  double crossingTime = 0.0;
};

struct PlayerPoint {
  double x;
  double y;
};

class Player {
public:
  double radius = 25.0;
  double mass = 1.0;
  double gravity = 981.0;
  sf::Vector2f position = sf::Vector2f(200.f, 535.f);
  sf::Vector2f velocity = sf::Vector2f(0.f, 0.f);
  double moveSpeed = 250.0;
  double jumpSpeed = 450.0;
  double moveDirection = 0.0;
  bool onGround = false;

  void Step(double dt, const sf::FloatRect& platform);
  void Draw(sf::RenderWindow& window);
  void HandleInput();
  void CheckCollisionWithPendulum(Pendulum& pendulum, sf::Vector2f pivotPosition, double scale);
  void CheckCollisionWithPlatform(const sf::FloatRect& platform);
  void CheckCollisionWithBox(const sf::FloatRect& box);
};