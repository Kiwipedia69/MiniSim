#include "minisim/RK4Solver.hpp"

#include <stdexcept>


namespace minisim {

    State RK4Solver::step(
        const IModel& model,
        const State& state,
        double dt
    ) const {

        if(dt <= 0.0) {
            throw std::invalid_argument(
                "Time step (dt) must be positive."
            );
        }

        double k1_v = model.acceleration(state.position, state.velocity);
        double k1_x = state.velocity;

        double k2_v = model.acceleration(
            state.position + 0.5 * k1_x * dt,
            state.velocity + 0.5 * k1_v * dt
        );
        double k2_x = state.velocity + 0.5 * k1_v * dt;

        double k3_v = model.acceleration(
            state.position + 0.5 * k2_x * dt,
            state.velocity + 0.5 * k2_v * dt
        );
        double k3_x = state.velocity + 0.5 * k2_v * dt;

        double k4_v = model.acceleration(
            state.position + k3_x * dt,
            state.velocity + k3_v * dt
        );
        double k4_x = state.velocity + k3_v * dt;

        State newState;
        newState.position = state.position + (dt / 6.0) *
                            (k1_x + 2.0 * k2_x + 2.0 * k3_x + k4_x);
        newState.velocity = state.velocity + (dt / 6.0) *
                            (k1_v + 2.0 * k2_v + 2.0 * k3_v + k4_v);

        return newState;
    }

}