#pragma once

#include "minisim/State.hpp"


namespace minisim {

    struct Sample {
        double time = 0.0;
        State state;
    };

}