//
// Created by craig on 30/11/2026.
//

#ifndef TELEMETRYPARSER_TELEMETRYSTORAGE_H
#define TELEMETRYPARSER_TELEMETRYSTORAGE_H
#include "telemetryReadings.h"
#include <map>
#include <vector>
#include <mutex>

class TelemetryStorage {

private:
    std::map<SensorType, std::vector<TelemetryReadings>> telemetryMap;
    std::mutex mtx;

public:
    void getTelemetry();
    void displayData(const std::vector<TelemetryReadings>& telemetryVector);
    void retrieveTelemetryReadings();
    // void addReading(const TelemetryReadings& reading);
    void addReadings(SensorType type, const std::vector<TelemetryReadings>& reading);



    std::size_t getTotalReadings() const;


};


#endif //TELEMETRYPARSER_TELEMETRYSTORAGE_H
