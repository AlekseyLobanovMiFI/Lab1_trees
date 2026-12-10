// Замеры ЛР-1: время операций в зависимости от числа элементов.
// Результаты -> results.csv (графики строит plot_results.py).
//
// Запуск:  bench.exe            — до 10^6 элементов (около минуты)
//          bench.exe 10000000   — до 10^7 (дольше и ~1 ГБ памяти)
#include <cstdlib>
#include <iostream>
#include <vector>
#include "set.h"
#include "generator.h"
#include "benchmark.h"

// Размеры: 1, 3, 10, 30, ... от 10^4 до maxN
std::vector<int> Sizes(int from, int maxN) {
    std::vector<int> sizes;
    for (long long n = from; n <= maxN; n *= 10) {
        sizes.push_back((int)n);
        if (n * 3 <= maxN) sizes.push_back((int)(n * 3));
    }
    return sizes;
}

int Repeats(int n) { return n <= 100000 ? 3 : 1; }

template <class TTree>
void Build(TTree& tree, const std::vector<int>& keys) {
    for (int k : keys) tree.Add(k);
}

// 1. Построение и поиск: обычное дерево против АВЛ на трёх видах входа
template <class TTree>
void BenchBuildFind(ResultsWriter& out, const std::string& name, InputOrder order, int maxN) {
    for (int n : Sizes(1000, maxN)) {
        if (n < 10000 && name == "avl") continue;            // АВЛ: от 10^4
        std::vector<int> keys = GenerateKeys(n, order);
        std::vector<int> queries = GenerateKeys(n, InputOrder::Random, 7);

        TTree* tree = nullptr;
        double build = BestOfMs(Repeats(n),
            [&] { delete tree; tree = new TTree(); },
            [&] { Build(*tree, keys); });
        out.Write(name, InputOrderName(order), "build", n, build);

        int found = 0;
        double find = MeasureMs([&] { for (int q : queries) found += tree->Contains(q); });
        if (found != n) std::cerr << "ERROR: find\n";
        out.Write(name, InputOrderName(order), "find", n, find);
        delete tree;
    }
}

// 2. map / where / reduce на АВЛ (случайный вход)
void BenchFunctional(ResultsWriter& out, int maxN) {
    for (int n : Sizes(10000, maxN)) {
        AVLTree<int, int> tree;
        for (int k : GenerateKeys(n, InputOrder::Random)) tree.Add(k, k);

        double map = MeasureMs([&] {
            AVLTree<int, int> r = tree.Map([](const int& v) { return v * 2; });
            if (r.GetCount() != n) std::cerr << "ERROR: map\n";
        });
        out.Write("avl", "random", "map", n, map);

        double where = MeasureMs([&] {
            AVLTree<int, int> r = tree.Where([](const int& k, const int&) { return k % 2 == 0; });
            if (r.GetCount() != (n + 1) / 2) std::cerr << "ERROR: where\n";
        });
        out.Write("avl", "random", "where", n, where);

        long long sum = 0;
        double reduce = MeasureMs([&] {
            sum = tree.Reduce([](const int&, const int& v, long long acc) { return acc + v; }, 0LL);
        });
        if (sum != (long long)n * (n - 1) / 2) std::cerr << "ERROR: reduce\n";
        out.Write("avl", "random", "reduce", n, reduce);
    }
}

// 3. Полный перебор: рекурсивный обход против перебора по прошивке.
// Два вида входа: от порядка вставки зависит, как узлы лежат в памяти,
// а перебор по прошивке прыгает по памяти в порядке цепочки next.
void BenchTraversal(ResultsWriter& out, InputOrder order, int maxN) {
    for (int n : Sizes(10000, maxN)) {
        AVLTree<int> tree;
        Build(tree, GenerateKeys(n, order));
        long long a = 0, b = 0;

        double thread = MeasureMs([&] { tree.Thread("LNR"); });
        out.Write("avl", InputOrderName(order), "thread", n, thread);

        double recursive = BestOfMs(3, [] {}, [&] {
            tree.ForEachInOrder("LNR", [&](const int& k, const Empty&) { a += k; });
        });
        out.Write("avl", InputOrderName(order), "traverse", n, recursive);

        double threaded = BestOfMs(3, [] {}, [&] {
            tree.ForEachThreaded([&](const int& k, const Empty&) { b += k; });
        });
        out.Write("avl", InputOrderName(order), "threaded_walk", n, threaded);
        if (a != b) std::cerr << "ERROR: traversal\n";
    }
}

// 4. Множества: объединение и пересечение двух множеств по n, пересекаются наполовину
void BenchSets(ResultsWriter& out, int maxN) {
    for (int n : Sizes(10000, maxN)) {
        Set<int> a, b;
        for (int k : GenerateKeys(n, InputOrder::Random, 1)) a.Add(k);
        for (int k : GenerateKeys(n, InputOrder::Random, 2)) b.Add(k + n / 2);

        double uni = MeasureMs([&] {
            if ((a + b).GetCount() != n + n / 2) std::cerr << "ERROR: union\n";
        });
        out.Write("set", "random", "union", n, uni);

        double inter = MeasureMs([&] {
            if ((a * b).GetCount() != n - n / 2) std::cerr << "ERROR: intersection\n";
        });
        out.Write("set", "random", "intersection", n, inter);
    }
}

int main(int argc, char* argv[]) {
    int maxN = (argc > 1) ? std::atoi(argv[1]) : 1000000;
    if (maxN < 10000) {
        std::cerr << "maxN должно быть не меньше 10000\n";
        return 1;
    }
    ResultsWriter out("results.csv");
    if (!out.IsOpen()) {
        std::cerr << "не удалось создать results.csv\n";
        return 1;
    }

    // обычное дерево на упорядоченном входе вырождается в цепочку:
    // построение O(n^2) и рекурсия глубины n — ограничиваем 5*10^4
    const int degenerateMax = maxN < 50000 ? maxN : 50000;

    BenchBuildFind<BinarySearchTree<int>>(out, "bst", InputOrder::Random, maxN);
    BenchBuildFind<BinarySearchTree<int>>(out, "bst", InputOrder::Ascending, degenerateMax);
    BenchBuildFind<BinarySearchTree<int>>(out, "bst", InputOrder::Descending, degenerateMax);
    BenchBuildFind<AVLTree<int>>(out, "avl", InputOrder::Random, maxN);
    BenchBuildFind<AVLTree<int>>(out, "avl", InputOrder::Ascending, maxN);
    BenchBuildFind<AVLTree<int>>(out, "avl", InputOrder::Descending, maxN);
    BenchFunctional(out, maxN);
    BenchTraversal(out, InputOrder::Random, maxN);
    BenchTraversal(out, InputOrder::Ascending, maxN);
    BenchSets(out, maxN);

    std::cout << "\nготово: results.csv; графики — python bench/plot_results.py\n";
    return 0;
}
