#include "KNNClassifier.hpp"
#include <algorithm>
#include <map>
#include <iostream>

KNNClassifier::KNNClassifier(int k, DistanceMetric* metric)
    : k_(k), metric_(metric)
{}

// KNN doesn't actually "train" — it just stores the data and computes at query time
void KNNClassifier::train(const std::vector<Contact>& trainSet) {
    trainSet_ = trainSet;
}

ThreatLabel KNNClassifier::classify(const Contact& contact) const {

    // compute distance from this contact to every training sample
    std::vector<std::pair<double, ThreatLabel>> distances;
    for (const auto& train : trainSet_) {
        double d = metric_->calculate(contact, train);
        distances.push_back({d, train.getLabel()});
    }

    // sort ascending so the k closest are at the front
    std::sort(distances.begin(), distances.end(),
        [](const auto& a, const auto& b) {
            return a.first < b.first;
        });

    // majority vote across top k neighbors
    std::map<ThreatLabel, int> votes;
    for (int i = 0; i < k_ && i < (int)distances.size(); i++)
        votes[distances[i].second]++;

    ThreatLabel best = ThreatLabel::UNKNOWN;
    int bestCount = 0;
    for (const auto& v : votes) {
        if (v.second > bestCount) {
            bestCount = v.second;
            best = v.first;
        }
    }

    return best;
}

double KNNClassifier::evaluate(const std::vector<Contact>& testSet) const {
    int correct = 0;

    for (const auto& contact : testSet) {
        ThreatLabel predicted = classify(contact);
        ThreatLabel actual    = contact.getLabel();

        if (predicted == actual) correct++;

        std::cout << labelToString(actual)
                  << " -> " << labelToString(predicted)
                  << (predicted == actual ? "  ✓" : "  ✗") << "\n";
    }

    double accuracy = (double)correct / testSet.size() * 100.0;
    std::cout << "accuracy: " << accuracy << "%\n";
    return accuracy;
}