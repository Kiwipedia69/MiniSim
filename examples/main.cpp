#include "minisim/Simulation.hpp"
#include <utility>

int main()
{
    minisim::Simulation sim1;

    sim1.run();
    sim1.run();

    minisim::Simulation sim2 = std::move(sim1);

    sim2.run();

    sim1.run();

    return 0;
}
