#pragma once
#include <cmath>
#include "Contact.hpp"

// pure virtual — swap in any distance metric without touching the classifier
class DistanceMetric {
public:
    virtual double calculate(const Contact& a, const Contact& b) const = 0;
    virtual ~DistanceMetric() {}
};

class Euclidean : public DistanceMetric {
public:
    double calculate(const Contact& a, const Contact& b) const override {
        double dRange    = a.getRange()    - b.getRange();
        double dSpeed    = a.getSpeed()    - b.getSpeed();
        double dBearing  = a.getBearing()  - b.getBearing();
        double dRCS      = a.getRCS()      - b.getRCS();
        double dAltitude = a.getAltitude() - b.getAltitude();

        return std::sqrt(
            dRange    * dRange  +
            dSpeed    * dSpeed  +
            dBearing  * dBearing +
            dRCS      * dRCS    +
            dAltitude * dAltitude
        );
    }
};

// useful for high-dimensional data where outliers can skew euclidean
class Manhattan : public DistanceMetric {
public:
    double calculate(const Contact& a, const Contact& b) const override {
        return std::abs(a.getRange()    - b.getRange())   +
               std::abs(a.getSpeed()    - b.getSpeed())   +
               std::abs(a.getBearing()  - b.getBearing()) +
               std::abs(a.getRCS()      - b.getRCS())     +
               std::abs(a.getAltitude() - b.getAltitude());
    }
};