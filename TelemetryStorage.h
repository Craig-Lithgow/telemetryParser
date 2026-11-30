//
// Created by craig on 30/11/2026.
//

#ifndef TELEMETRYPARSER_TELEMETRYSTORAGE_H
#define TELEMETRYPARSER_TELEMETRYSTORAGE_H
#include <string>
#include "telemetryReadings.h"
#include <map>
#include <vector>
#include <filesystem>

class TelemetryStorage {
private:
    std::map<SensorType, std::vector<TelemetryReadings>> telemetryMap;


public:
    void getTelemetry();
    void displayData(const std::vector<TelemetryReadings>& telemetryVector);
    void retrieveTelemetryReadings();
    void addReading(const TelemetryReadings& reading);

};


#endif //TELEMETRYPARSER_TELEMETRYSTORAGE_H
