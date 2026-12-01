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
#include "TelemetryStorage.h"

class FileParser {

private:
    TelemetryStorage& storage;

    void readFile(const std::filesystem::path& path);

public:
    static SensorType parseType(const std::string& type);
    void readDirectory(std::string directory);
    void readDirectoryThread(std::string directory);
    FileParser(TelemetryStorage& storage);




};


#endif //TELEMETRYPARSER_FILEPARSER_H
