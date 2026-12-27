#include <gtest/gtest.h>
#include <stdexcept>

#include "minisim/MassSpringDamper.hpp"

TEST(MassSpringDamperTest, ComputesAcceleration)
{
    minisim::MassSpringDamper model(10.0, 200.0, 5.0);

    const double acceleration = model.acceleration(1.0, 0.0);

    EXPECT_DOUBLE_EQ(acceleration, -20.0);
}

TEST(MassSpringDamperTest, RejectsZeroMass)
{
    EXPECT_THROW(
        minisim::MassSpringDamper(0.0, 200.0, 5.0),
        std::invalid_argument
    );
}

TEST(MassSpringDamperTest, RejectsNegativeMass)
{
    EXPECT_THROW(
        minisim::MassSpringDamper(-1.0, 200.0, 5.0),
        std::invalid_argument
    );
}

TEST(MassSpringDamperTest, RejectsNegativeStiffness)
{
    EXPECT_THROW(
        minisim::MassSpringDamper(10.0, -200.0, 5.0),
        std::invalid_argument
    );
}

TEST(MassSpringDamperTest, RejectsNegativeDamping)
{
    EXPECT_THROW(
        minisim::MassSpringDamper(10.0, 200.0, -5.0),
        std::invalid_argument
    );
}

TEST(MassSpringDamperTest, RejectsNonFiniteMass)
{
    EXPECT_THROW(
        minisim::MassSpringDamper(std::numeric_limits<double>::infinity(), 200.0, 5.0),
        std::invalid_argument
    );
}

TEST(MassSpringDamperTest, RejectsNonFiniteStiffness)
{
    EXPECT_THROW(
        minisim::MassSpringDamper(10.0, std::numeric_limits<double>::infinity(), 5.0),
        std::invalid_argument
    );
}

TEST(MassSpringDamperTest, RejectsNonFiniteDamping)
{
    EXPECT_THROW(
        minisim::MassSpringDamper(10.0, 200.0, std::numeric_limits<double>::infinity()),
        std::invalid_argument
    );
}

TEST(MassSpringDamperTest, RejectsNaNMass)
{
    EXPECT_THROW(
        minisim::MassSpringDamper(std::numeric_limits<double>::quiet_NaN(), 200.0, 5.0),
        std::invalid_argument
    );
}

TEST(MassSpringDamperTest, RejectsNaNStiffness)
{
    EXPECT_THROW(
        minisim::MassSpringDamper(10.0, std::numeric_limits<double>::quiet_NaN(), 5.0),
        std::invalid_argument
    );
}

TEST(MassSpringDamperTest, RejectsNaNDamping)
{
    EXPECT_THROW(
        minisim::MassSpringDamper(10.0, 200.0, std::numeric_limits<double>::quiet_NaN()),
        std::invalid_argument
    );
}

TEST(MassSpringDamperTest, ComputesAccelerationWithNonZeroVelocity)
{
    minisim::MassSpringDamper model(10.0, 200.0, 5.0);

    const double acceleration = model.acceleration(1.0, 2.0);

    EXPECT_DOUBLE_EQ(acceleration, -21.0);
}

TEST(MassSpringDamperTest, ComputesAccelerationWithZeroPosition)
{
    minisim::MassSpringDamper model(10.0, 200.0, 5.0);

    const double acceleration = model.acceleration(0.0, 2.0);

    EXPECT_DOUBLE_EQ(acceleration, -1.0);
}

TEST(MassSpringDamperTest, ComputesAccelerationWithZeroVelocity)
{
    minisim::MassSpringDamper model(10.0, 200.0, 5.0);

    const double acceleration = model.acceleration(1.0, 0.0);

    EXPECT_DOUBLE_EQ(acceleration, -20.0);
}

TEST(MassSpringDamperTest, ComputesAccelerationWithZeroPositionAndVelocity)
{
    minisim::MassSpringDamper model(10.0, 200.0, 5.0);

    const double acceleration = model.acceleration(0.0, 0.0);

    EXPECT_DOUBLE_EQ(acceleration, 0.0);
}

TEST(MassSpringDamperTest, ComputesAccelerationWithNegativePosition)
{
    minisim::MassSpringDamper model(10.0, 200.0, 5.0);

    const double acceleration = model.acceleration(-1.0, 0.0);

    EXPECT_DOUBLE_EQ(acceleration, 20.0);
}