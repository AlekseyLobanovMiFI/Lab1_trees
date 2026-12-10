#ifndef BENCHMARK_H
#define BENCHMARK_H

#include <chrono>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>

// Замер времени одного действия в миллисекундах.
template <typename F>
double MeasureMs(F&& action) {
    auto start = std::chrono::steady_clock::now();
    action();
    auto finish = std::chrono::steady_clock::now();
    return std::chrono::duration<double, std::milli>(finish - start).count();
}

// Лучшее время из нескольких повторов: убирает случайные задержки системы.
// prepare() вызывается перед каждым повтором и в замер не входит.
template <typename P, typename F>
double BestOfMs(int repeats, P&& prepare, F&& action) {
    double best = -1;
    for (int i = 0; i < repeats; i++) {
        prepare();
        double ms = MeasureMs(action);
        if (best < 0 || ms < best) best = ms;
    }
    return best;
}

// Запись результатов: CSV для графиков + строка в консоль.
class ResultsWriter {
private:
    std::ofstream file;

public:
    explicit ResultsWriter(const std::string& path) : file(path) {
        file << "structure,input,operation,n,ms\n";
        std::cout << std::left << std::setw(10) << "structure" << std::setw(12) << "input"
                  << std::setw(18) << "operation" << std::right << std::setw(10) << "n"
                  << std::setw(14) << "ms" << "\n";
    }

    bool IsOpen() const { return file.is_open(); }

    void Write(const std::string& structure, const std::string& input,
               const std::string& operation, int n, double ms) {
        file << structure << "," << input << "," << operation << "," << n << "," << ms << "\n";
        file.flush();
        std::cout << std::left << std::setw(10) << structure << std::setw(12) << input
                  << std::setw(18) << operation << std::right << std::setw(10) << n
                  << std::setw(14) << std::fixed << std::setprecision(3) << ms << "\n";
    }
};

#endif
