cmake_minimum_required(VERSION 4.4)
project(telemetryParser)

set(CMAKE_CXX_STANDARD 20)

add_executable(telemetryParser main.cpp
        telemetryReadings.cpp
        telemetryReadings.h
        FileParser.cpp
        FileParser.h
        TelemetryStorage.cpp
        TelemetryStorage.h
        Benchmark.cpp
        Benchmark.h)
