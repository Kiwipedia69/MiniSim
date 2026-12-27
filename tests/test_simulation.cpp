#include <gtest/gtest.h>

#include "minisim/Simulation.hpp"
#include "minisim/MassSpringDamper.hpp"
#include "minisim/EulerSolver.hpp"

TEST(SimulationTest, RejectsNonPositiveDuration)
{
    auto model = std::make_unique<minisim::MassSpringDamper>(10.0, 200.0, 5.0);
    auto solver = std::make_unique<minisim::EulerSolver>();

    minisim::Simulation simulation(std::move(model), std::move(solver));

    EXPECT_THROW(
        simulation.run({1.0, 0.0}, 0.0, 0.01),
        std::invalid_argument
    );

    EXPECT_THROW(
        simulation.run({1.0, 0.0}, -1.0, 0.01),
        std::invalid_argument
    );
}

TEST(SimulationTest, ChecksNumberOfSteps)
{
    auto model = std::make_unique<minisim::MassSpringDamper>(10.0, 200.0, 5.0);
    auto solver = std::make_unique<minisim::EulerSolver>();

    minisim::Simulation simulation(std::move(model), std::move(solver));

    const double duration = 1.0;
    const double dt = 0.1;

    const auto results = simulation.run({1.0, 0.0}, duration, dt);

    EXPECT_EQ(results.size(), static_cast<size_t>(duration / dt) + 1);
}