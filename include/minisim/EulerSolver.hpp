#pragma once

#include "ISolver.hpp"


namespace minisim {

    class EulerSolver : public ISolver {
        public:
            EulerSolver() = default;
            EulerSolver(const EulerSolver&) = default;

            State step(
                const IModel& model,
                const State& state,
                double dt
            ) const override;
    };

}