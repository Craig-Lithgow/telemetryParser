//
// Created by craig on 01/12/2026.
//

#ifndef TELEMETRYPARSER_BENCHMARK_H
#define TELEMETRYPARSER_BENCHMARK_H
#include <functional>


class Benchmark {

public:
    double measure(const std::function<void()>& func);
};


#endif //TELEMETRYPARSER_BENCHMARK_H
