#pragma once

#include "PendulumProject.h"
#include <iostream>
#include <iomanip>
#include <cmath>
#include <algorithm>

inline void PrintInstructions()
{
    std::cout << R"(
========================================
           PENDULUM SIMULATION
========================================

CONTROLS

Space - Pause / Resume
R     - Reset simulation

1 / 2 - Decrease / Increase mass
3 / 4 - Decrease / Increase radius
5 / 6 - Decrease / Increase damping
7 / 8 - Decrease / Increase initial angle
9 / 0 - Decrease / Increase time step

PARAMETERS

m  - Mass (kg)
R  - Radius (m)
k  - Damping coefficient (N*m*s/rad)
a0 - Initial angle (rad)
E  - Mechanical energy (J)
dt - Simulation time step (s)

PHYSICAL MODEL

Uniform solid disk pivoted at its edge.
Gravity and rotational damping.
Runge-Kutta 4 integration method.

========================================
)" << std::endl;
}

inline void RunPendulumTests()
{
    std::cout << std::fixed << std::setprecision(10);

    // TEST 1: PERIOD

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

    std::cout << "\n=== PERIOD TEST ===\n";
    std::cout << "Theoretical: " << p.GetPeriod() << " s\n";
    std::cout << "Measured:    " << measuredPeriod << " s\n";
    std::cout << "Error:       "
        << std::abs(measuredPeriod - p.GetPeriod())
        / p.GetPeriod() * 100.0 << " %\n";

    // TEST 2: ENERGY CONSERVATION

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

    std::cout << "\n=== ENERGY CONSERVATION ===\n";
    std::cout << "Initial energy: " << initialEnergy << " J\n";
    std::cout << "Final energy:   " << p.GetEnergy() << " J\n";
    std::cout << "Max error:      "
        << maxError / initialEnergy * 100.0 << " %\n";

    // TEST 3: DAMPING

    p.damping = 0.5;
    p.Reset(1.2);

    initialEnergy = p.GetEnergy();

    for (int i = 0; i < 1200; ++i)
        p.Step(dt);

    std::cout << "\n=== DAMPING TEST ===\n";
    std::cout << "Initial energy: " << initialEnergy << " J\n";
    std::cout << "Final energy:   " << p.GetEnergy() << " J\n";
    std::cout << "Energy loss:    "
        << (1.0 - p.GetEnergy() / initialEnergy)
        * 100.0 << " %\n";

    // TEST 4: TIME STEP

    std::cout << "\n=== TIME STEP TEST ===\n";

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

        int count = static_cast<int>(std::round(20.0 / step));

        for (int i = 0; i < count; ++i)
        {
            p.Step(step);

            maxError = std::max(maxError,
                std::abs(p.GetEnergy() - initialEnergy));
        }

        std::cout << "dt = " << step
            << " s | Error = "
            << maxError / initialEnergy * 100.0
            << " %\n";
    }

    std::cout << "\n=== TESTS COMPLETE ===\n";
}