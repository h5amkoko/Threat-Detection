#include <iostream>
#include "Dataset.hpp"
#include "KNNClassifier.hpp"
#include "DistanceMetric.hpp"
#include "Logger.hpp"

int main() {

    std::cout << "=================================\n";
    std::cout << "  THREAT CLASSIFICATION SYSTEM  \n";
    std::cout << "=================================\n\n";

    // ----------------------------
    // Step 1 — Load the CSV
    // ----------------------------
    Dataset dataset;
    if (!dataset.loadFromCSV("contacts.csv")) {
        std::cout << "Failed to load data. Exiting.\n";
        return 1;  // exit with error
    }

    // ----------------------------
    // Step 2 — Normalize the data
    // ----------------------------
    dataset.normalize();

    // ----------------------------
    // Step 3 — Split train/test
    // ----------------------------
    dataset.splitTrainTest(0.8);  // 80% train, 20% test

    // ----------------------------
    // Step 4 — Create classifier
    // ----------------------------
    Euclidean metric;                        // use euclidean distance
    KNNClassifier knn(3, &metric);           // k=3 neighbors

    // ----------------------------
    // Step 5 — Train
    // ----------------------------
    knn.train(dataset.getTrainSet());

    // ----------------------------
    // Step 6 — Evaluate on test set
    // ----------------------------
    std::cout << "\n--- Classification Results ---\n";
    Logger logger("results.log");
    
    double accuracy = knn.evaluate(dataset.getTestSet());

    // log each test contact result
    for (const auto& contact : dataset.getTestSet()) {
        ThreatLabel predicted = knn.classify(contact);
        logger.log(contact, predicted);
    }

    logger.logAccuracy(accuracy);

    // ----------------------------
    // Step 7 — Classify a brand new unknown contact
    // ----------------------------
    std::cout << "\n--- Classifying New Unknown Contact ---\n";
    Contact unknown(280.0, 980.0, 195.0, 3.9, 51000.0, 0);  // no label — unknown
    ThreatLabel result = knn.classify(unknown);
    std::cout << "New contact classified as: " << labelToString(result) << "\n";

    std::cout << "\n=================================\n";
    std::cout << "  DONE. Check results.log        \n";
    std::cout << "=================================\n";

    return 0;  // success
}