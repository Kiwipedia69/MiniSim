#include <iostream>

#include "minisim/Simulation.hpp"


namespace minisim {

    class Simulation::Impl {
        public:

        Impl(std::unique_ptr<IModel> model, std::unique_ptr<ISolver> solver)
            : model_(std::move(model)), solver_(std::move(solver)) {}

        std::vector<Sample> run(const State& initialState, double duration, double dt) {
            if (!model_ ) {
                throw std::logic_error(
                    "Simulation object is in an invalid state (no model)."
                );
            }

            if (!solver_) {
                throw std::logic_error(
                    "Simulation object is in an invalid state (no solver)."
                );
            }

            if (duration <= 0.0) {
                throw std::invalid_argument(
                    "Duration must be positive."
                );
            }

            if (dt <= 0.0) {
                throw std::invalid_argument(
                    "Time step (dt) must be positive."
                );
            }

            if (duration < dt) {
                throw std::invalid_argument(
                    "Duration must be greater than or equal to the time step (dt)."
                );
            }
            

            std::vector<Sample> samples;

            State currentState = initialState;

            int numSteps = static_cast<int>(duration / dt);

            samples.reserve(numSteps + 1);

            samples.push_back({0.0, initialState});


            for (int step = 0; step < numSteps; ++step) {
                currentState = solver_->step(*model_, currentState, dt);
                samples.push_back({(step + 1) * dt, currentState});
            }

            return samples;
        }

        private:
        std::unique_ptr<IModel> model_;
        std::unique_ptr<ISolver> solver_;
    };

  Simulation::Simulation( std::unique_ptr<IModel> model, std::unique_ptr<ISolver> solver)
    : impl_(std::make_unique<Impl>( std::move(model), std::move(solver))){}

    Simulation::~Simulation() = default;

    Simulation::Simulation(Simulation&&) noexcept = default;

    Simulation& Simulation::operator=(Simulation&&) noexcept
        = default;

    std::vector<Sample> Simulation::run(
        const State& initialState,
        double duration,
        double dt
    ) {
        if (!impl_) {
            throw std::logic_error(
                "Simulation object is in an invalid state."
            );
        }
        return impl_->run(initialState, duration, dt);
    }
}