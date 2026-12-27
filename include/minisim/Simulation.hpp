#pragma once
#include <memory>


namespace minisim {

class Simulation{
    public: 
        Simulation();
        ~Simulation();

        Simulation(const Simulation&) = delete;

        Simulation& operator=(const Simulation&) = delete;

        Simulation(Simulation&&) noexcept;

        Simulation& operator=(Simulation&&) noexcept;

        void run();

    private:
        int iterations_;

        class Impl;
        std::unique_ptr<Impl> impl_;
};

};
