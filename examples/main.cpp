#include "minisim/MassSpringDamper.hpp"
#include "minisim/EulerSolver.hpp"
#include "minisim/RK4Solver.hpp"
#include "minisim/Simulation.hpp"

#include <iostream>
#include <memory>
#include <algorithm>
#include <vector>
#include <iomanip>


void showCompareResults(const std::vector<minisim::Sample>& resultsEuler, const std::vector<minisim::Sample>& resultsRK4) {
    constexpr int width = 15;

    std::cout << std::fixed << std::setprecision(5)
            << std::right;

    std::cout << std::setw(width) << "Time"
            << std::setw(width) << "Euler Position"
            << std::setw(width) << "RK4 Position"
            << std::setw(width) << "Euler Velocity"
            << std::setw(width) << "RK4 Velocity"
            << '\n';

    std::cout << std::string(width * 5, '-') << '\n';

    std::size_t numSamples = std::min(resultsEuler.size(), resultsRK4.size());

    for (std::size_t i = 0; i < numSamples; ++i) {
        const auto& sampleEuler = resultsEuler[i];
        const auto& sampleRK4 = resultsRK4[i];

        std::cout << std::setw(width) << sampleEuler.time 
                  << std::setw(width) << sampleEuler.state.position 
                  << std::setw(width) << sampleRK4.state.position 
                  << std::setw(width) << sampleEuler.state.velocity 
                  << std::setw(width) << sampleRK4.state.velocity << "\n";
    }
    
};


int main() {

    // EulerSolver simulation
    auto model1 = std::make_unique<minisim::MassSpringDamper>(
        10.0, 200.0, 5.0
    );

    auto solverEuler = std::make_unique<minisim::EulerSolver>();

    minisim::Simulation simulationEuler(
        std::move(model1),
        std::move(solverEuler)
    );

    auto resultsEuler = simulationEuler.run(
        {1.0, 0.0},
        10.0,
        0.01
    );               

    // for (const auto& sample : resultsEuler) {
    // std::cout << sample.time << ", "
    //           << sample.state.position << ", "
    //           << sample.state.velocity << '\n';
    // }

    // RK4Solver simulation
    auto model2 = std::make_unique<minisim::MassSpringDamper>(
        10.0, 200.0, 5.0
    );

    auto solverRK4 = std::make_unique<minisim::RK4Solver>();
    
    minisim::Simulation simulationRK4(
        std::move(model2),
        std::move(solverRK4)
    );

    auto resultsRK4 = simulationRK4.run(
        {1.0, 0.0},
        10.0,
        0.01
    );

    // for (const auto& sample : resultsRK4) {
    //     std::cout << sample.time << ", "
    //               << sample.state.position << ", "
    //               << sample.state.velocity << '\n';
    // }

    showCompareResults(resultsEuler, resultsRK4);

    return 0;

}
