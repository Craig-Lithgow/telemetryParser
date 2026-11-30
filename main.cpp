#include <iostream>
#include "FileParser.h"

int main() {

    FileParser parser;

    parser.readDirectory();
    parser.retrieveTelemetryReadings();

    return 0;
}
