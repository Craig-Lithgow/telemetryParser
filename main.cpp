#include <iostream>
#include "FileParser.h"
#include "TelemetryStorage.h"

int main() {

    TelemetryStorage storage;

    FileParser parser(storage);

    parser.readDirectory();

    storage.retrieveTelemetryReadings();

    return 0;
}
