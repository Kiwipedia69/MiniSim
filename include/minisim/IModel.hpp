#pragma once

namespace minisim {

    class IModel{
        public:
            virtual ~IModel() = default;

            virtual double acceleration(double position, double velocity) const = 0;
    }; 

}