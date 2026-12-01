#include <iostream>
#include "FileParser.h"
#include "TelemetryStorage.h"
#include "Benchmark.h"
int main() {

    Benchmark benchmark;

    // performance testing

    std::vector<double> sequentialTimes;
    std::vector<double> concurrentTimes;

    for (int i = 0; i < 10; i++) {

        TelemetryStorage sequentialStorage;
        TelemetryStorage concurrentStorage;

        FileParser sequentialParser(sequentialStorage);
        FileParser concurrentParser(concurrentStorage);

        sequentialTimes.push_back(benchmark.measure([&]() {
            sequentialParser.readDirectory("benchmarkFiles");
        }));
        // std::cout << "Sequential entries: " << sequentialStorage.getTotalReadings() << std::endl;

        concurrentTimes.push_back(benchmark.measure([&]() {
            concurrentParser.readDirectoryThread("benchmarkFiles");
        }));
        // std::cout << "concurrent entries: " << concurrentStorage.getTotalReadings() << std::endl;
    }

    double sequentialTotal = 0;
    double concurrentTotal = 0;


    std::cout << "Sequential results:" << std::endl;
    for (const auto& time : sequentialTimes) {
        std::cout << time << "ms" << std::endl;
        sequentialTotal += time;
    }

    double sequentialAverage = sequentialTotal / sequentialTimes.size();
    std::cout << "Sequential Average: " << sequentialAverage << std::endl;


    std::cout << "\nConcurrent results:" << std::endl;
    for (const auto& time : concurrentTimes) {
        std::cout << time << "ms" << std::endl;
        concurrentTotal += time;
    }

    double concurrentAverage = concurrentTotal / concurrentTimes.size();
    std::cout << "Concurrent Average: " << concurrentAverage << std::endl;





    return 0;
}
