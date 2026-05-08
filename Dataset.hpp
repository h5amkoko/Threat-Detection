#pragma once
#include <vector>
#include <string>
#include "Contact.hpp"

class Dataset {
public:
    Dataset();

    bool loadFromCSV(const std::string& filename);

    // scales all features to [0,1] — run this before splitting
    void normalize();
    void splitTrainTest(double trainRatio = 0.8);

    std::vector<Contact> getTrainSet()    const;
    std::vector<Contact> getTestSet()     const;
    std::vector<Contact> getAllContacts() const;

    void print() const;

private:
    std::vector<Contact> allContacts_;
    std::vector<Contact> trainSet_;
    std::vector<Contact> testSet_;

    // stored after normalize() for reference
    double minRange_,    maxRange_;
    double minSpeed_,    maxSpeed_;
    double minBearing_,  maxBearing_;
    double minRCS_,      maxRCS_;
    double minAltitude_, maxAltitude_;
};