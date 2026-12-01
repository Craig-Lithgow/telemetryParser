//
// Created by craig on 01/12/2026.
//

#include "Benchmark.h"
#include <chrono>
#include <iostream>

double Benchmark::measure(const std::function<void()>& func) {

    auto start = std::chrono::steady_clock::now();

    func();

    auto end = std::chrono::steady_clock::now();

    std::chrono::duration<double, std::milli> duration = end - start;

    return duration.count();
}