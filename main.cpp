#include <iostream>
#include "FileParser.h"
#include "TelemetryStorage.h"

int main() {

    TelemetryStorage storage;

    FileParser parser(storage);

    parser.readDirectoryThread();

    storage.retrieveTelemetryReadings();

    return 0;
}
