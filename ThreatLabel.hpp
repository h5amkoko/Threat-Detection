#pragma once
#include <string>

enum class ThreatLabel {
    FRIENDLY,
    HOSTILE,
    UNKNOWN
};

inline std::string labelToString(ThreatLabel label) {
    switch (label) {
        case ThreatLabel::FRIENDLY: return "FRIENDLY";
        case ThreatLabel::HOSTILE:  return "HOSTILE";
        case ThreatLabel::UNKNOWN:  return "UNKNOWN";
        default:                    return "UNDEFINED";
    }
}