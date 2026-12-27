#include <gtest/gtest.h>

#include "minisim/EulerSolver.hpp"
#include "minisim/MassSpringDamper.hpp"

TEST(EulerSolverTest, ComputesFirstStep)
{
    minisim::MassSpringDamper model(10.0, 200.0, 5.0);
    minisim::EulerSolver solver;

    const minisim::State initialState{1.0, 0.0};

    const auto result = solver.step(
        model,
        initialState,
        0.01
    );

    EXPECT_NEAR(result.position, 1.0, 1e-12);
    EXPECT_NEAR(result.velocity, -0.2, 1e-12);
}

TEST(EulerSolverTest, RejectsNonPositiveTimeStep)
{
    minisim::MassSpringDamper model(10.0, 200.0, 5.0);
    minisim::EulerSolver solver;

    const minisim::State initialState{1.0, 0.0};

    EXPECT_THROW(
        solver.step(model, initialState, 0.0),
        std::invalid_argument
    );

    EXPECT_THROW(
        solver.step(model, initialState, -0.01),
        std::invalid_argument
    );
}

