#pragma once

#include <memory>
#include <vector>

#include "minisim/IModel.hpp"
#include "minisim/ISolver.hpp"
#include "minisim/Sample.hpp"


namespace minisim {

class Simulation{
    public:         
        Simulation(std::unique_ptr<IModel> model, std::unique_ptr<ISolver> solver);
        ~Simulation();

        Simulation(const Simulation&) = delete;

        Simulation& operator=(const Simulation&) = delete;

        Simulation(Simulation&&) noexcept;

        Simulation& operator=(Simulation&&) noexcept;

        std::vector<Sample> run(
            const State& initialState,
            double duration,
            double dt
        );

    private:
        class Impl;
        std::unique_ptr<Impl> impl_;
};

};
