#include "minisim/Simulation.hpp"
#include <iostream>

namespace minisim {

    class Simulation::Impl {
        public:
        void run() {
            iterations_++;
            std::cout << "Simulation iteration: " << iterations_ << std::endl;
        }

        private:
        int iterations_ = 0;
    };

    Simulation::Simulation() : impl_(std::make_unique<Impl>()) {}

    Simulation::~Simulation() = default;

    Simulation::Simulation(Simulation&&) noexcept = default;

    Simulation& Simulation::operator=(Simulation&&) noexcept
        = default;

    void Simulation::run() {
        if (!impl_) {
            throw std::logic_error(
                "Simulation object is in an invalid state."
            );
        }
        impl_->run();
    }
}