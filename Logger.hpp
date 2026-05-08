#pragma once
#include <fstream>
#include <string>
#include <iostream>
#include "Contact.hpp"

class Logger {
public:

    Logger(const std::string& filename) {
        file_.open(filename, std::ios::app);
        if (!file_.is_open())
            std::cerr << "failed to open log file: " << filename << "\n";
    }

    ~Logger() {
        if (file_.is_open())
            file_.close();
    }

    void log(const Contact& contact, ThreatLabel predicted) {
        file_ << labelToString(contact.getLabel())
              << " -> " << labelToString(predicted)
              << " | range=" << contact.getRange()
              << " speed=" << contact.getSpeed()
              << " iff=" << contact.getIFF()
              << "\n";
    }

    void logAccuracy(double accuracy) {
        file_ << "accuracy: " << accuracy << "%\n";
    }

private:
    std::ofstream file_;
};