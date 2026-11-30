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


void FileParser::readDirectory() {
    for (const auto& entry : std::filesystem::directory_iterator("sensorFiles")) {

        if (entry.is_regular_file() && entry.path().extension() == ".csv") {
            readFile(entry.path());
        }
    }
}


void FileParser::readFile(const std::filesystem::path& path) {
        std::ifstream file(path);

        if (file.is_open()) {



            std::string currentLine;
            std::string type;
            std::string timeStamp;
            std::string ID;
            std::string reading;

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

                TelemetryReadings telemetryReadings;

                std::stringstream ss(currentLine);

                telemetryReadings.setType(sensorType);

                getline(ss,timeStamp,',');
                telemetryReadings.setTimeStamp(timeStamp);


                getline(ss,ID,',');
                telemetryReadings.setID(ID);


                getline(ss,reading,',');
                telemetryReadings.setReading(std::stof(reading));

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

void displayData(const std::vector<TelemetryReadings>& telemetryVector) {
    std::cout << telemetryVector.size() << std::endl;

    for (const auto& telemetry : telemetryVector) {
        std::cout << telemetry.getTimeStamp() << std::endl;
        std::cout << telemetry.getID() << std::endl;
        std::cout << telemetry.getReading() << std::endl;
    }
}



void FileParser::retrieveTelemetryReadings() {
    std::string type;
    std::cout << "What sensor would you like to retrieve data from?" << std::endl;
    std::cin >> type;

    displayData(telemetryMap.at(parseType(type)) );
}
