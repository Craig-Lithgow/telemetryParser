//
// Created by craig on 30/11/2026.
//

#include "TelemetryStorage.h"

#include <iostream>
#include "FileParser.h"


void TelemetryStorage::displayData(const std::vector<TelemetryReadings>& telemetryVector) {
    std::cout << "total valid entries: " << telemetryVector.size() << "\n" << std::endl;

    for (const auto& telemetry : telemetryVector) {
        std::cout << "Time Stamp: " << telemetry.getTimeStamp() << std::endl;
        std::cout << "ID: " << telemetry.getID() << std::endl;
        std::cout << "Reading: " << telemetry.getReading() << "\n" << std::endl;
    }
}

void TelemetryStorage::retrieveTelemetryReadings() {
    std::string type;
    std::cout << "What sensor would you like to retrieve data from?" << std::endl;
    std::cin >> type;

    try {
        displayData(telemetryMap.at(FileParser::parseType(type)) );
    }
    catch (const std::invalid_argument& e) {
        std::cerr << "Invalid argument for type:  " << type << std::endl;
    }
    catch (const std::out_of_range& e) {
        std::cerr << "No reading for:  " << type << std::endl;
    }

}


void TelemetryStorage::addReadings(SensorType type, std::vector<TelemetryReadings>&& readings) {

    std::lock_guard lock(mtx);

    auto& destination = telemetryMap[type];


    if (destination.empty()) {
        destination = std::move(readings);
    }
    else {
        destination.insert(
            destination.end(),
            std::make_move_iterator(readings.begin()),
            std::make_move_iterator(readings.end())
        );
    }
}

std::size_t TelemetryStorage::getTotalReadings() const {
    std::size_t total = 0;

    for (const auto& entry : telemetryMap) {
        total += entry.second.size();
    }
    return total;
}
