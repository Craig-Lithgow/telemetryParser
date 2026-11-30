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
    SensorType parseType(const std::string& type);

    std::map<SensorType, std::vector<TelemetryReadings>> telemetryMap;


    void readFile(const std::filesystem::path& path);

public:

    void readDirectory();
    void retrieveTelemetryReadings();

};


#endif //TELEMETRYPARSER_FILEPARSER_H
