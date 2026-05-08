#pragma once
#include <vector>
#include "Contact.hpp"
#include "DistanceMetric.hpp"

class KNNClassifier {
public:
    // k is usually 3 or 5 — too high and you lose precision
    KNNClassifier(int k, DistanceMetric* metric);

    void train(const std::vector<Contact>& trainSet);
    ThreatLabel classify(const Contact& contact) const;

    // returns accuracy as a percentage (0-100)
    double evaluate(const std::vector<Contact>& testSet) const;

private:
    int k_;
    DistanceMetric* metric_;
    std::vector<Contact> trainSet_; // populated by train(), used by classify()
};