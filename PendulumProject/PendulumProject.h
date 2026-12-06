#pragma once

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