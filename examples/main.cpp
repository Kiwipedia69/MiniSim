// #include "minisim/Simulation.hpp"
// #include <utility>

// int main()
// {
//     minisim::Simulation sim1;

//     sim1.run();
//     sim1.run();

//     minisim::Simulation sim2 = std::move(sim1);

//     sim2.run();

//     sim1.run();

//     return 0;
// }


#include "minisim/MassSpringDamper.hpp"
#include "minisim/EulerSolver.hpp"
#include "minisim/Simulation.hpp"

#include <iostream>
#include <memory>

int main() {
    // std::unique_ptr<minisim::IModel> model = std::make_unique<minisim::MassSpringDamper>(10.0, 200.0, 5.0);

    // std::cout << "Acceleration at position 1.0 and velocity 0.0: " << model->acceleration(1.0, 0.0) << std::endl;

    // minisim::MassSpringDamper model(10.0, 200.0, 5.0);
    // minisim::EulerSolver solver;

    // minisim::State state{1.0, 0.0};

    // constexpr double dt = 0.01;

    // for (int i = 0; i < 1000; ++i) {
    //     state = solver.step(model, state, dt);

    //     std::cout << "Time: " << (i + 1) * dt << "s, Position: " << state.position << ", Velocity: " << state.velocity << std::endl;
    // }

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
