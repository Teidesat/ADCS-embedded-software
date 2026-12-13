#pragma once

#include <array>
#include "constants/staticMagneticModel.hpp"

namespace WMM {

class GeodeticCoordinates {
    public:
        double longitude; //lambda?
        double latitude; // phi?
        double heightAboveEllipsoid; //height above the ellipsoid (HaE)?
        GeodeticCoordinates(const float newLongitude, const float newLatitude, const float newHeightAboveEllipsoid);  // use nameofvarNew or nameofvarValue for the constructor parameters names?
};

class SphericalCoordinates {
    public:    
        double longitude = 0.0; //lambda?
        double latitude = 0.0; //phig?
        double radius = 0.0; //r?
        SphericalCoordinates(const double newLongitude, const double newLatitude, const double newRadius);
};

class TimedMagneticModel {
    public:
        std::array<double, StaticMagneticModel::numberOfTerms> mainFieldCoefficientsG = {}; // Gauss coefficients of main geomagnetic model (nT)
        std::array<double, StaticMagneticModel::numberOfTerms> mainFieldCoefficientsH = {}; // Gauss coefficients of main geomagnetic model (nT)

        int year = 0;
        int month = 0;
        int day = 0;
};


class SphericalHarmonicVariables {
    public:
        std::array<double, StaticMagneticModel::nMax + 1> relativeRadiusPower;
        std::array<double, StaticMagneticModel::nMax + 1> cosMlambda;
        std::array<double, StaticMagneticModel::nMax + 1> sinMlambda;
};


class LegendreFunction {
    public:
        std::array<double, StaticMagneticModel::numberOfTerms + 1> Pcup;
        std::array<double, StaticMagneticModel::numberOfTerms + 1> derivedPcup;
};

class MagneticResults {
    public:
        float Bx = 0.0; // North
        float By = 0.0; // East
        float Bz = 0.0; // Down
};

class GeomagneticElements {
    public:
        float Decl; // Angle between the magnetic field vector and true north, positive east
        float Incl; // Angle between the magnetic field vector and the horizontal plane, positive down
        float F; // Magnetic Field Strength
        float H; // Horizontal Magnetic Field Strength
        float X; // Northern component of the magnetic field vector
        float Y; // Eastern component of the magnetic field vector
        float Z; // Downward component of the magnetic field vector
};

SphericalCoordinates convertGeodeticCoordinatesToSphericalCoordinates(const GeodeticCoordinates& geodeticCoordinates);

double dateToDecimalYear(const int day, const int month, const int year);

TimedMagneticModel timelyModifyMagneticModelCoefficients(const int day, const int month, const int year);

SphericalHarmonicVariables computeSphericalHarmonicVariables(const SphericalCoordinates& CoordSpherical);


LegendreFunction computePcupLow(const double sineOfLatitude, const double cosineOfLatitude);
LegendreFunction computePcupHigh(const double sineOfLatitude, const double cosineOfLatitude);

LegendreFunction computedAssociatedLegendreFunction(const SphericalCoordinates& sphericalCoordinates);


float summationSpecial(const TimedMagneticModel& timedMagneticModel,
                       const SphericalHarmonicVariables& spericalHarmonicVariables,
                       const SphericalCoordinates& sphericalCoordinates);

MagneticResults summation(const TimedMagneticModel& timedMagneticModel,
                          const LegendreFunction& legendreFunction,
                          const SphericalHarmonicVariables& spericalHarmonicVariables,
                          const SphericalCoordinates& sphericalCoordinates);
        
MagneticResults rotateMagneticVector(const SphericalCoordinates& sphericalCoordinates,
                                     const GeodeticCoordinates& geodeticCoordinates,
                                     const MagneticResults& magneticResultsInput);
                                     
GeomagneticElements calculateGeoMagneticElements(const MagneticResults& magneticResultsGeo);

GeomagneticElements calculateGeomagneticError(const double H);

GeomagneticElements calculateGeomagneticResults(const TimedMagneticModel& timedMagneticModel,
                                                const SphericalCoordinates& CoordSpherical,
                                                const GeodeticCoordinates& CoordGeodetic);


GeomagneticElements calculatePointMagneticField(const double latitude,
                                                const double longitude,
                                                const double altitude,
                                                const int year,
                                                const int month,
                                                const int day);

}