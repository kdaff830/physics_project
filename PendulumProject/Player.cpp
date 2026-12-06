#include "Player.h"
#include <cmath>

void Player::CheckCollisionWithPendulum(Pendulum& pendulum, sf::Vector2f pivotPosition, double scale) {
  double d = pendulum.GetCenterDistance();
  double centerX = pivotPosition.x + scale * d * std::sin(pendulum.angle);
  double centerY = pivotPosition.y + scale * d * std::cos(pendulum.angle);
  double dx = position.x - centerX;
  double dy = position.y - centerY;
  double distance = std::sqrt(dx * dx + dy * dy);
  double diskRadius = pendulum.radius * scale;
  double minDistance = radius + diskRadius;

  if (distance >= minDistance || distance < 1e-9) return;

  double nx = dx / distance;
  double ny = dy / distance;
  double overlap = minDistance - distance;

  position.x += static_cast<float>(nx * overlap);
  position.y += static_cast<float>(ny * overlap);

  double rx = d * std::sin(pendulum.angle) + pendulum.radius * nx;
  double ry = d * std::cos(pendulum.angle) + pendulum.radius * ny;
  double pendulumVx = pendulum.angularVelocity * ry;
  double pendulumVy = -pendulum.angularVelocity * rx;
  double playerVx = velocity.x / scale;
  double playerVy = velocity.y / scale;
  double relativeVelocity = (playerVx - pendulumVx) * nx + (playerVy - pendulumVy) * ny;

  if (relativeVelocity >= 0.0) return;

  double leverArm = rx * ny - ry * nx;
  double restitution = 0.2;
  double effectiveMass = 1.0 / mass + leverArm * leverArm / pendulum.GetInertia();

  double impulse = -(1.0 + restitution) * relativeVelocity / effectiveMass;
  velocity.x += static_cast<float>(impulse * nx / mass * scale);
  velocity.y += static_cast<float>(impulse * ny / mass * scale);

  pendulum.ApplyCollisionImpulse(impulse, leverArm);
}

void Player::Step(double dt, const sf::FloatRect& platform) {
  velocity.x += moveDirection * 1200.0 * dt;
  if (velocity.x > moveSpeed) velocity.x = moveSpeed;
  if (velocity.x < -moveSpeed) velocity.x = -moveSpeed;
  velocity.y += gravity * dt;
  position.x += velocity.x * dt;
  position.y += velocity.y * dt;
  onGround = false;
  CheckCollisionWithPlatform(platform);
}

void Player::CheckCollisionWithPlatform(const sf::FloatRect& platform) {
  double playerBottom = position.y + radius;
  double platformTop = platform.position.y;
  if (playerBottom >= platformTop && velocity.y > 0 && position.x + radius > platform.position.x && position.x - radius < platform.position.x + platform.size.x) {
    position.y = platformTop - radius;
    velocity.y = 0.0;
    onGround = true;
  }
}

void Player::HandleInput() {
  moveDirection = 0.0;
  if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) moveDirection -= 1.0;;
  if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) moveDirection += 1.0;;
  if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space) && onGround) {
    velocity.y = -jumpSpeed;
    onGround = false;
  }
}

void Player::CheckCollisionWithBox(const sf::FloatRect& box) {
  double left = box.position.x;
  double right = box.position.x + box.size.x;
  double top = box.position.y;
  double bottom = box.position.y + box.size.y;
  double playerLeft = position.x - radius;
  double playerRight = position.x + radius;
  double playerTop = position.y - radius;
  double playerBottom = position.y + radius;
  if (playerRight > left && playerLeft < right && playerBottom > top && playerTop < bottom) {
    double overlapLeft = playerRight - left;
    double overlapRight = right - playerLeft;
    double overlapTop = playerBottom - top;
    double overlapBottom = bottom - playerTop;
    double minOverlap = std::min({overlapLeft, overlapRight, overlapTop, overlapBottom});
    if (minOverlap == overlapTop && velocity.y > 0.0) {
      position.y = top - radius;
      velocity.y = 0.0;
      onGround = true;
    }
    else if (minOverlap == overlapBottom && velocity.y < 0.0) {
      position.y = bottom + radius;
      velocity.y = 0.0;
    }
    else if (minOverlap == overlapLeft) {
      position.x = left - radius;
      velocity.x = 0.0;
    }
    else if (minOverlap == overlapRight) {
      position.x = right + radius;
      velocity.x = 0.0;
    }
  }
}

void Player::Draw(sf::RenderWindow& window) {
  sf::CircleShape circle(static_cast<float>(radius));
  circle.setOrigin({static_cast<float>(radius), static_cast<float>(radius)});
  circle.setPosition(position);
  circle.setFillColor(sf::Color(72, 57, 72));
  window.draw(circle);
}