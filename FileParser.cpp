//
// Created by craig on 29/11/2026.
//

#include "FileParser.h"
#include "telemetryReadings.h"
#include <iostream>
#include <filesystem>
#include <fstream>
#include <limits>
#include <vector>
#include <map>


bool isEmpty(const std::string& value) {
    return value.find_first_not_of(" \t\r\n") == std::string::npos; // checks entry contains only whitespace or is empty.
}

void FileParser::readDirectory(std::map<SensorType, std::vector<TelemetryReadings>>& telemetryMap) {
    for (const auto& entry : std::filesystem::directory_iterator("sensorFiles")) {

        if (entry.is_regular_file() && entry.path().extension() == ".csv") {
            try {
                readFile(entry.path(), telemetryMap);
            }
            catch (std::exception& e) {
                std::cerr << "Error processing file: " << entry.path() << ": " << e.what() << std::endl;
            }

        }
    }
}


void FileParser::readFile(const std::filesystem::path& path, std::map<SensorType, std::vector<TelemetryReadings>>& telemetryMap) {
        std::ifstream file(path);

        if (file.is_open()) {



            std::string currentLine;
            std::string type;

            getline(file, currentLine);
            std::stringstream headerStream(currentLine);

            headerStream.ignore(std::numeric_limits<std::streamsize>::max(), ',');
            headerStream.ignore(std::numeric_limits<std::streamsize>::max(), ',');
            getline(headerStream, type, ',');

            if (!type.empty() && type.back() == '\r') { // error handling for linux
                type.pop_back();
            }

            const SensorType sensorType = parseType(type);


            while (getline(file,currentLine)) { // starts from second line


                std::string timeStamp;
                std::string ID;
                std::string reading;

                TelemetryReadings telemetryReadings;

                std::stringstream ss(currentLine);

                if (!getline(ss, timeStamp, ',') || !getline(ss, ID, ',') ||!getline(ss, reading, ',')) {
                    std::cerr << "Malformed CSV row in " << path << "\n";
                    continue;
                }

                if (!ss.eof()) { // checks for anything past the current entry
                    std::cerr << "Unexpected extra CSV column in " << path << "\n";
                    continue;
                }

                if (isEmpty(ID) || isEmpty(reading) || isEmpty(timeStamp)) {
                    std::cerr << "Missing telemetry reading in " << path << std::endl;
                    continue;
                }

                telemetryReadings.setType(sensorType);
                telemetryReadings.setTimeStamp(timeStamp);
                telemetryReadings.setID(ID);

                try {
                    telemetryReadings.setReading(std::stof(reading));
                }
                catch (std::invalid_argument& e ) {
                    std::cerr << "Invalid reading" << std::endl;
                    continue;
                }
                catch (std::out_of_range& e ) {
                    std::cerr << "Out of range" << std::endl;
                    continue;
                }

                telemetryMap[sensorType].push_back(telemetryReadings);

            };
        }
}


    SensorType FileParser::parseType(const std::string& type) {
    if (type == "temperature") {
        return SensorType::Temperature;
    }
    else if (type == "speed") {
        return SensorType::Speed;
    }
    else if (type == "pressure") {
        return SensorType::Pressure;
    }
    throw std::invalid_argument("Unexpected sensor type");
}
