//
// Created by craig on 29/11/2026.
//

#ifndef TELEMETRYPARSER_FILEPARSER_H
#define TELEMETRYPARSER_FILEPARSER_H
#include <string>
#include "telemetryReadings.h"
#include <map>
#include <vector>
#include <filesystem>

class FileParser {

private:



    void readFile(const std::filesystem::path& path, std::map<SensorType, std::vector<TelemetryReadings>>& telemetryMap);

public:
    static SensorType parseType(const std::string& type);
    void readDirectory(std::map<SensorType, std::vector<TelemetryReadings>>& telemetryMap);

};


#endif //TELEMETRYPARSER_FILEPARSER_H
