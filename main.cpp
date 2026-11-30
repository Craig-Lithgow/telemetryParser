#include <iostream>
#include "FileParser.h"
#include "TelemetryStorage.h"

int main() {

    TelemetryStorage telemetryStorage;

    telemetryStorage.getTelemetry();

    telemetryStorage.retrieveTelemetryReadings();

    return 0;
}
