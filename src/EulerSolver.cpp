#pragma once

#include <stdexcept>

#include "minisim/EulerSolver.hpp"


namespace minisim {

    State EulerSolver::step(
        const IModel& model,
        const State& state,
        double dt
    ) const {

        if(dt <= 0.0) {
            throw std::invalid_argument(
                "Time step (dt) must be positive."
            );
        }
        double acceleration = model.acceleration(state.position, state.velocity);

        State newState;
        newState.position = state.position + state.velocity * dt;
        newState.velocity = state.velocity + acceleration * dt;

        return newState;
    }

}