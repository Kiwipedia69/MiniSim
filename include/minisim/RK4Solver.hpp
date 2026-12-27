#pragma once

#include "minisim/ISolver.hpp"


namespace minisim {

    class RK4Solver : public ISolver {
        public:
            RK4Solver() = default;
            RK4Solver(const RK4Solver&) = default;

            State step(
                const IModel& model,
                const State& state,
                double dt
            ) const override;
    };


}
