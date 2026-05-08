## Motivation

Geospatial data has always been interesting to me, such as figuring out what's happening 
where and why it matters. It is one of the reasons why I pursued an education in Geography and Data Science.
Radar contacts are essentially a spatial problem: 
objects moving through space with measurable attributes. That connection is 
what drew me to this.

I also wanted to build something ML-adjacent without leaning on packages. 
Usually, you can just call sklearn and move on. I wanted actually to write the
distance calculations, the voting logic, and the normalization to understand what's 
happening before abstracting it away.

## How it works

1. Loads radar contact data from a CSV (range, speed, bearing, RCS, altitude, IFF)
2. Normalizes all features to [0,1] so no single feature dominates distance
3. Splits data 80/20 into train and test sets
4. Classifies unknown contacts by finding the K nearest neighbors and majority voting
5. Logs all results and final accuracy to results.log

## Features

- KNN implemented from scratch — no external ML libraries
- Abstract distance metric interface — swap Euclidean for Manhattan in one line
- Full data pipeline — CSV ingestion, min-max normalization, train/test split
- File-based classification logger

## Project Structure


ThreatDetection/
├── Contact.hpp / .cpp        # radar contact data model
├── Dataset.hpp / .cpp        # CSV loading, normalization, splitting
├── DistanceMetric.hpp        # Euclidean and Manhattan distance strategies
├── KNNClassifier.hpp / .cpp  # KNN training, classification, evaluation
├── Logger.hpp                # logs results to file
├── ThreatLabel.hpp           # FRIENDLY / HOSTILE / UNKNOWN enum
├── contacts.csv              # mock radar training data
└── main.cpp                  # entry point
