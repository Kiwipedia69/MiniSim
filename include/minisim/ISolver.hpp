#pragma once

#include "State.hpp"
#include "IModel.hpp"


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