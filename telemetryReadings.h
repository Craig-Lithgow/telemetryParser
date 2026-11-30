//
// Created by craig on 29/11/2026.
//

#ifndef TELEMETRYPARSER_TELEMETRYREADINGS_H
#define TELEMETRYPARSER_TELEMETRYREADINGS_H
#include <string>


enum class SensorType {
    Temperature,
    Speed,
    Pressure
};


struct TelemetryReadings {

private:
    std::string timeStamp;
    std::string sensorID;
    SensorType sensorType;
    float reading;


public:
    // Getters
    [[nodiscard]] std::string getTimeStamp() const;
    [[nodiscard]] std::string getID() const;
    [[nodiscard]] SensorType getType() const;
    [[nodiscard]] float getReading() const;


    // Setters
    void setTimeStamp(const std::string& timeStamp);
    void setID(const std::string& sensorID);
    void setReading(float reading);
    void setType(SensorType sensorType);
};

#endif //TELEMETRYPARSER_TELEMETRYREADINGS_H
