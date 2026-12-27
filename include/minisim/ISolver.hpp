#pragma once

#include "minisim/IModel.hpp"
#include "minisim/State.hpp"


namespace minisim {


    class ISolver {
        public:
            virtual ~ISolver() = default;

        virtual State step(
            const IModel& model,
            const State& state,
            double dt
        ) const = 0;

    };


}