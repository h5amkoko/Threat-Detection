#include <iostream>
#include "Dataset.hpp"
#include "KNNClassifier.hpp"
#include "DistanceMetric.hpp"
#include "Logger.hpp"

int main() {

    // load training data
    Dataset dataset;
    if (!dataset.loadFromCSV("contacts.csv")) {
        std::cerr << "could not open contacts.csv\n";
        return 1;
    }

    dataset.normalize();
    dataset.splitTrainTest(0.8);

    // set up classifier with k=3 and euclidean distance
    Euclidean metric;
    KNNClassifier knn(3, &metric);
    knn.train(dataset.getTrainSet());

    // run on test set and log results
    Logger logger("results.log");
    double accuracy = knn.evaluate(dataset.getTestSet());

    for (const auto& contact : dataset.getTestSet()) {
        ThreatLabel predicted = knn.classify(contact);
        logger.log(contact, predicted);
    }

    logger.logAccuracy(accuracy);

    // classify a new unknown contact
    // range 280km, speed 980kts, bearing 195, rcs 3.9, alt 51000ft, iff off
    Contact unknown(280.0, 980.0, 195.0, 3.9, 51000.0, 0);
    ThreatLabel result = knn.classify(unknown);
    std::cout << "contact classified as: " << labelToString(result) << "\n";

    return 0;
}