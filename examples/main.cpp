#include "minisim/MassSpringDamper.hpp"
#include "minisim/EulerSolver.hpp"
#include "minisim/Simulation.hpp"

#include <iostream>
#include <memory>

int main() {
    
    auto model = std::make_unique<minisim::MassSpringDamper>(
        10.0, 200.0, 5.0
    );

    auto solver = std::make_unique<minisim::EulerSolver>();

    minisim::Simulation simulation(
        std::move(model),
        std::move(solver)
    );

    auto results = simulation.run(
        {1.0, 0.0},
        10.0,
        0.01
    );               

    for (const auto& sample : results) {
    std::cout << sample.time << ", "
              << sample.state.position << ", "
              << sample.state.velocity << '\n';
    }

    return 0;

}
