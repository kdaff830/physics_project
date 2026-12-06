
#pragma once

#include "PendulumProject.h"
#include <iostream>
#include <iomanip>
#include <cmath>
#include <algorithm>

inline void PrintInstructions()
{
    std::cout << R"(Pendulum simulation

Controls:
  Space - pause / resume
  R     - reset
  1 / 2 - mass
  3 / 4 - disk radius
  5 / 6 - damping
  7 / 8 - initial angle
  9 / 0 - time step

Parameters:
  m  - mass (kg)
  R  - disk radius (m)
  L  - rod length (m)
  k  - damping coefficient (N*m*s/rad)
  a0 - initial angle (rad)
  E  - mechanical energy (J)
  t  - simulation time (s)
  dt - time step (s)

The pendulum consists of a uniform disk
attached to a rigid massless rod.
Motion is calculated using the RK4 method.
)";
}

inline void RunPendulumTests()
{
    std::cout << std::fixed << std::setprecision(10);

    Pendulum p;

    p.damping = 0.0;
    p.Reset(0.1);

    double dt = 1.0 / 240.0;
    double time = 0.0;
    double firstCrossing = -1.0;
    double measuredPeriod = 0.0;

    while (time < 20.0)
    {
        double previousAngle = p.angle;

        p.Step(dt);

        if (previousAngle > 0.0 && p.angle <= 0.0)
        {
            double crossing = time + dt *
                previousAngle / (previousAngle - p.angle);

            if (firstCrossing < 0.0)
                firstCrossing = crossing;
            else
            {
                measuredPeriod = crossing - firstCrossing;
                break;
            }
        }

        time += dt;
    }

    std::cout << "\nPeriod test (a0 = 0.1 rad, k = 0)\n";
    std::cout << "  Theoretical: " << p.GetPeriod() << " s\n";

    if (measuredPeriod > 0.0)
    {
        std::cout << "  Measured:    " << measuredPeriod << " s\n";
        std::cout << "  Difference:  "
            << std::abs(measuredPeriod - p.GetPeriod())
            / p.GetPeriod() * 100.0 << " %\n";
    }
    else
    {
        std::cout << "  Period could not be measured\n";
    }

    p.damping = 0.0;
    p.Reset(1.2);

    double initialEnergy = p.GetEnergy();
    double maxError = 0.0;

    dt = 1.0 / 60.0;

    for (int i = 0; i < 1200; ++i)
    {
        p.Step(dt);

        maxError = std::max(maxError,
            std::abs(p.GetEnergy() - initialEnergy));
    }

    std::cout << "\nEnergy conservation (k = 0, t = 20 s)\n";
    std::cout << "  Initial energy: " << initialEnergy << " J\n";
    std::cout << "  Final energy:   " << p.GetEnergy() << " J\n";
    std::cout << "  Max error:      "
        << maxError / initialEnergy * 100.0 << " %\n";

    p.damping = 0.5;
    p.Reset(1.2);

    initialEnergy = p.GetEnergy();

    for (int i = 0; i < 1200; ++i)
        p.Step(dt);

    std::cout << "\nDamping test (k = 0.5, t = 20 s)\n";
    std::cout << "  Initial energy: " << initialEnergy << " J\n";
    std::cout << "  Final energy:   " << p.GetEnergy() << " J\n";
    std::cout << "  Energy loss:    "
        << (1.0 - p.GetEnergy() / initialEnergy)
        * 100.0 << " %\n";

    std::cout << "\nTime step comparison (k = 0, t = 20 s)\n";

    double steps[] = {
        1.0 / 240.0,
        1.0 / 60.0,
        1.0 / 15.0,
        1.0 / 5.0
    };

    for (double step : steps)
    {
        p.damping = 0.0;
        p.Reset(1.2);

        initialEnergy = p.GetEnergy();
        maxError = 0.0;

        int count = static_cast<int>(
            std::round(20.0 / step));

        for (int i = 0; i < count; ++i)
        {
            p.Step(step);

            maxError = std::max(maxError,
                std::abs(p.GetEnergy() - initialEnergy));
        }

        std::cout << "  dt = " << step
            << " s, error = "
            << maxError / initialEnergy * 100.0
            << " %\n";
    }

    std::cout << std::endl;
}
