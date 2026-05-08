#pragma once
#include <string>
#include "ThreatLabel.hpp"  // ThreatLabel lives in its own file

class Contact {
public:
    Contact();
    Contact(double range, double speed, double bearing,
            double rcs, double altitude, int iff, ThreatLabel label = ThreatLabel::UNKNOWN);

    double      getRange()    const;
    double      getSpeed()    const;
    double      getBearing()  const;
    double      getRCS()      const;
    double      getAltitude() const;
    int         getIFF()      const;
    ThreatLabel getLabel()    const;

    void setLabel(ThreatLabel label);
    void print() const;

private:
    double      range_;
    double      speed_;
    double      bearing_;
    double      rcs_;
    double      altitude_;
    int         iff_;
    ThreatLabel label_;
};