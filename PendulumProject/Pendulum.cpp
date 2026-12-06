#include "PendulumProject.h"
#include <cmath>
#include <numbers>

double Pendulum::GetCenterDistance() const
{
    return rodLength + radius;
}

double Pendulum::GetInertia() const
{
    double d = GetCenterDistance();

    return 0.5 * mass * radius * radius + mass * d * d;
}

double Pendulum::GetAcceleration(double theta, double omega) const
{
    double gravityTorque =
        -mass * gravity * GetCenterDistance() * std::sin(theta);

    double dampingTorque = -damping * omega;

    return (gravityTorque + dampingTorque) / GetInertia();
}

double Pendulum::GetEnergy() const
{
    double kinetic =
        0.5 * GetInertia() * angularVelocity * angularVelocity;

    double potential =
        mass * gravity * GetCenterDistance() * (1.0 - std::cos(angle));

    return kinetic + potential;
}

double Pendulum::GetPeriod() const
{
    return 2.0 * std::numbers::pi *
        std::sqrt(GetInertia() /
            (mass * gravity * GetCenterDistance()));
}

void Pendulum::Reset(double initialAngle)
{
    angle = initialAngle;
    angularVelocity = 0.0;
}

void Pendulum::Step(double dt)
{
    double k1a = angularVelocity;
    double k1v = GetAcceleration(angle, angularVelocity);

    double k2a = angularVelocity + k1v * dt / 2.0;
    double k2v = GetAcceleration(
        angle + k1a * dt / 2.0,
        angularVelocity + k1v * dt / 2.0
    );

    double k3a = angularVelocity + k2v * dt / 2.0;
    double k3v = GetAcceleration(
        angle + k2a * dt / 2.0,
        angularVelocity + k2v * dt / 2.0
    );

    double k4a = angularVelocity + k3v * dt;
    double k4v = GetAcceleration(
        angle + k3a * dt,
        angularVelocity + k3v * dt
    );

    angle += dt / 6.0 *
        (k1a + 2.0 * k2a + 2.0 * k3a + k4a);

    angularVelocity += dt / 6.0 *
        (k1v + 2.0 * k2v + 2.0 * k3v + k4v);
}

void Pendulum::ApplyCollisionImpulse( double impulse, double leverArm)
{
    angularVelocity += impulse * leverArm / GetInertia();
}