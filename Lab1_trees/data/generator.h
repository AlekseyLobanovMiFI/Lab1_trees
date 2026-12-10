#ifndef GENERATOR_H
#define GENERATOR_H

#include <algorithm>
#include <random>
#include <vector>

// Генератор входных данных для замеров и тестов.
// Ключи всегда различные: 0, 1, ..., n-1 в нужном порядке
// (дерево поиска не допускает повторных ключей).
enum class InputOrder { Random, Ascending, Descending };

inline const char* InputOrderName(InputOrder order) {
    switch (order) {
    case InputOrder::Random:     return "random";
    case InputOrder::Ascending:  return "ascending";
    case InputOrder::Descending: return "descending";
    }
    return "?";
}

inline std::vector<int> GenerateKeys(int n, InputOrder order, unsigned seed = 42) {
    std::vector<int> keys(n);
    for (int i = 0; i < n; i++) {
        keys[i] = i;
    }
    if (order == InputOrder::Descending) {
        std::reverse(keys.begin(), keys.end());
    }
    else if (order == InputOrder::Random) {
        std::mt19937 rng(seed);
        std::shuffle(keys.begin(), keys.end(), rng);
    }
    return keys;
}

#endif
