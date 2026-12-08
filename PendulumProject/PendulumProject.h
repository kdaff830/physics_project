#pragma once

#include <cmath>
#include <numbers>
#include <iostream>

constexpr int kMaxGraphPoints = 1000;
constexpr double predictionDt = 0.005;
constexpr float scale = 110.f;

inline void PrintInstructions() {
  std::cout << R"(Pendulum simulation

Controls:
  P - pause / resume
  R     - reset
  1 / 2 - mass
  3 / 4 - disk radius
  K / L - rod length
  5 / 6 - damping
  7 / 8 - initial angle
  9 / 0 - time step

Player:
  <-/-> - move
  Space - Jump

Parameters:
  m  - mass (kg)
  R  - disk radius (m)
  L  - rod length (m)
  k  - damping coefficient (N*m*s/rad)
  a0 - initial angle (rad)
  E  - mechanical energy (J)
  t  - simulation time (s)
  dt - time step (s)
  
  
)";
}

class Pendulum
{
public:
    double radius = 1.0;
    double mass = 2.0;
    double rodLength = 1.0;
    double damping = 0.1;
    double gravity = 9.81;

    double angle = 1.2;
    double angularVelocity = 0.0;

    double GetCenterDistance() const;
    double GetInertia() const;
    double GetAcceleration(double theta, double omega) const;
    double GetEnergy() const;
    double GetPeriod() const;

    void Step(double dt);
    void Reset(double initialAngle);
    void ApplyCollisionImpulse(double impulse, double leverArm);
};