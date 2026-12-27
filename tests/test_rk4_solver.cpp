#include <gtest/gtest.h>

#include "minisim/RK4Solver.hpp"
#include "minisim/MassSpringDamper.hpp"

TEST(RK4SolverTest, ComputesFirstStep)
{
    minisim::MassSpringDamper model(10.0, 200.0, 5.0);
    minisim::RK4Solver solver;

    const minisim::State initialState{1.0, 0.0};

    const auto result = solver.step(
        model,
        initialState,
        0.01
    );

    EXPECT_NEAR(result.position, 0.99900183125, 1e-12);
    EXPECT_NEAR(result.velocity, -0.1994343322916667, 1e-12);
}

TEST(RK4SolverTest, MatchesAnalyticalSolution)
{
    minisim::MassSpringDamper model(10.0, 200.0, 5.0);
    minisim::RK4Solver solver;

    minisim::State state{1.0, 0.0};

    constexpr double dt = 0.01;

    for (int i = 0; i < 100; ++i) {
        state = solver.step(model, state, dt);
    }

    EXPECT_NEAR(state.position, -0.23287814677, 1e-6);
    EXPECT_NEAR(state.velocity, 3.38227700970, 1e-6);
}

TEST(RK4SolverTest, ConvergenceWithSmallerTimeStep)
{
    minisim::MassSpringDamper model(10.0, 200.0, 5.0);
    minisim::RK4Solver solver;

    minisim::State state1{1.0, 0.0};
    minisim::State state2{1.0, 0.0};

    constexpr double dt1 = 0.1;
    constexpr double dt2 = 0.05;

    for (int i = 0; i < 10; ++i) {
        state1 = solver.step(model, state1, dt1);
    }

    for (int i = 0; i < 20; ++i) {
        state2 = solver.step(model, state2, dt2);
    }

    constexpr double expectedPosition = -0.23287814677;
    constexpr double expectedVelocity = 3.38227700970;

    const double coarsePositionError =
        std::abs(state1.position - expectedPosition);

    const double finePositionError =
        std::abs(state2.position - expectedPosition);

    const double coarseVelocityError =
        std::abs(state1.velocity - expectedVelocity);

    const double fineVelocityError =
        std::abs(state2.velocity - expectedVelocity);

    EXPECT_LT(finePositionError, coarsePositionError / 10.0);
    EXPECT_LT(fineVelocityError, coarseVelocityError / 10.0);
}

