#include <stdexcept>
#include <cmath>

#include "minisim/MassSpringDamper.hpp"


namespace minisim {

    MassSpringDamper::MassSpringDamper( double mass, double stiffness, double damping)
        : mass_(mass), stiffness_(stiffness), damping_(damping) {
        if (!std::isfinite(mass_) || mass_ <= 0.0) {
            throw std::invalid_argument(
                "Mass must be finite and positive."
            );
        }

        if (!std::isfinite(stiffness_) || stiffness_ < 0.0) {
            throw std::invalid_argument(
                "Stiffness must be finite and non-negative."
            );
        }

        if (!std::isfinite(damping_) || damping_ < 0.0) {
            throw std::invalid_argument(
                "Damping must be finite and non-negative."
            );
        }
    }

    double MassSpringDamper::acceleration(double position, double velocity) const {
                return (-stiffness_ * position - damping_ * velocity) / mass_;
            };

}