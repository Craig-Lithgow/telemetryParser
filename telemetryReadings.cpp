//
// Created by craig on 29/11/2026.
//

#include "telemetryReadings.h"
#include <iostream>

// Getters

std::string TelemetryReadings::getTimeStamp() const {
    return timeStamp;
}

std::string TelemetryReadings::getID() const {
    return sensorID;
}

SensorType TelemetryReadings::getType() const {
    return sensorType;
}

float TelemetryReadings::getReading() const {
    return reading;
}

// Setters

void TelemetryReadings::setTimeStamp(const std::string& timeStamp) {
    this->timeStamp = timeStamp;
}

void TelemetryReadings::setID(const std::string& sensorID) {
    this->sensorID = sensorID;
}

void TelemetryReadings::setReading(float reading) {
    this->reading = reading;
}

void TelemetryReadings::setType(SensorType sensorType) {
    this->sensorType = sensorType;
}



