#include "../../src/algorithm/WMM/worldMagneticModel.hpp"
#include "../../src/algorithm/WMM/worldMagneticModel.cpp"

#include <unity.h>

#include "../../lib/math/constants.hpp"



// convert geodetic coordinates to spherical coordinates

void test_worldMagneticModel_convertGeodeticCoordinatesToSphericalCoordinates() {
    const float altitude = 0.0;
    const float latitude = 80.0; // correct result?
    const float longitude = 0.0;

    WMM::GeodeticCoordinates geodeticCoordinates(longitude, latitude, altitude);
    WMM::SphericalCoordinates sphericalCoordinates = WMM::convertGeodeticCoordinatesToSphericalCoordinates(geodeticCoordinates);

    TEST_ASSERT_DOUBLE_WITHIN(math::doubleComparisonThreshold, 80.0, sphericalCoordinates.latitude);
    TEST_ASSERT_DOUBLE_WITHIN(math::doubleComparisonThreshold, 0.0, sphericalCoordinates.longitude);
    TEST_ASSERT_DOUBLE_WITHIN(math::doubleComparisonThreshold, 0.0, sphericalCoordinates.longitude);
}

// convert date to decimal year

void test_worldMagneticModel_dateToDecimalYear2025january1st() {
    const int day = 1;
    const int month = 1;
    const int year = 2025;
    const float result = 2025.0;
    TEST_ASSERT_DOUBLE_WITHIN(math::doubleComparisonThreshold, result, WMM::dateToDecimalYear(day, month, year));
}

void test_worldMagneticModel_dateToDecimalYear2025july2nd() {
    const int day = 3;
    const int month = 7;
    const int year = 2025;
    const float result = 2025.5; // correct result?
    TEST_ASSERT_DOUBLE_WITHIN(math::doubleComparisonThreshold, result, WMM::dateToDecimalYear(day, month, year));
}

void test_worldMagneticModel_dateToDecimalYear2026december31st() {
    const int day = 31;
    const int month = 12;
    const int year = 2025;
    const float result = 2026.0; // correct result?
    TEST_ASSERT_DOUBLE_WITHIN(math::doubleComparisonThreshold, result, WMM::dateToDecimalYear(day, month, year));
}

void test_worldMagneticModel_dateToDecimalYear2026january1st() {
    const int day = 1;
    const int month = 1;
    const int year = 2026;
    const float result = 2026.0;
    TEST_ASSERT_DOUBLE_WITHIN(math::doubleComparisonThreshold, result, WMM::dateToDecimalYear(day, month, year));
}



// calculate timely modified coefficients














// world magnetic model

void test_worldMagneticModel_calculatePointMagneticField() {

    // Field 1: Date
    // Field 2: Height above WGS84 ellipsoid (km)
    // Field 3: Geodetic Latitude (deg)
    // Field 4: Geodetic Longitude (deg)
    // Field 5: X (nT)
    // Field 6: Y (nT)
    // Field 7: Z (nT)
    // Field 8: H (nT)lear
    // Field 9: F (nT)
    // Field 10: Inclination (deg)
    // Field 11: Declination (deg)
    // 2025.0    0.0   80.0    0.0     6521.6      145.9    54791.5     6523.2    55178.5   83.21    1.28 

    const float altitude = 0;
    const float latitude = 80.0;
    const float longitude = 0.0;
    const int day = 1;
    const int moth = 1;
    const int year = 2025;

    WMM::GeomagneticElements geomagneticElements = WMM::calculatePointMagneticField(latitude, longitude, altitude, year, moth, day);

    TEST_ASSERT_FLOAT_WITHIN(math::doubleComparisonThreshold, 6521.6, geomagneticElements.X);
}


void setUp() {}
void tearDown() {}

void setup() {
    UNITY_BEGIN();

    // convert geodetic coordinates to spherical coordinates
    RUN_TEST(test_worldMagneticModel_convertGeodeticCoordinatesToSphericalCoordinates);

    // convert date to decimal year
    RUN_TEST(test_worldMagneticModel_dateToDecimalYear2025january1st);
    RUN_TEST(test_worldMagneticModel_dateToDecimalYear2025july2nd);
    RUN_TEST(test_worldMagneticModel_dateToDecimalYear2026december31st);
    RUN_TEST(test_worldMagneticModel_dateToDecimalYear2026january1st);

    // test world magnetic model
    RUN_TEST(test_worldMagneticModel_calculatePointMagneticField);

    UNITY_END();
}

void loop() {}

int main() {
    setup();
    return 0;
}