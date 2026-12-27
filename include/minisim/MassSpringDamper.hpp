#pragma once

#include "minisim/IModel.hpp"

namespace minisim {

    class MassSpringDamper : public IModel {
        public:
        
            MassSpringDamper(double mass, double stiffness, double damping);

            double acceleration(double position, double velocity) const override;

            private:
                double mass_;
                double stiffness_;
                double damping_;


    };

}