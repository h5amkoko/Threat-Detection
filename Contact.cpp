#include "Contact.hpp"
#include <iostream>

Contact::Contact()
    : range_(0.0), speed_(0.0), bearing_(0.0),
      rcs_(0.0), altitude_(0.0), iff_(0),
      label_(ThreatLabel::UNKNOWN)
{}

Contact::Contact(double range, double speed, double bearing,
                 double rcs, double altitude, int iff, ThreatLabel label)
    : range_(range), speed_(speed), bearing_(bearing),
      rcs_(rcs), altitude_(altitude), iff_(iff),
      label_(label)
{}

double      Contact::getRange()    const { return range_;    }
double      Contact::getSpeed()    const { return speed_;    }
double      Contact::getBearing()  const { return bearing_;  }
double      Contact::getRCS()      const { return rcs_;      }
double      Contact::getAltitude() const { return altitude_; }
int         Contact::getIFF()      const { return iff_;      }
ThreatLabel Contact::getLabel()    const { return label_;    }

void Contact::setLabel(ThreatLabel label) {
    label_ = label;
}

void Contact::print() const {
    std::cout << "range="    << range_    << " speed="   << speed_
              << " bearing=" << bearing_  << " rcs="     << rcs_
              << " alt="     << altitude_ << " iff="     << iff_
              << " label="   << labelToString(label_) << "\n";
}