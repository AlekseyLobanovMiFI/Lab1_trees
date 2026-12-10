// Консольное меню ЛР-1: дерево поиска, сбалансированное дерево, множество.
// Каждая операция показывает данные до и после; ошибки ввода не роняют программу.
#include <iostream>
#include <string>
#include <random>
#include <limits>
#include <type_traits>
#include "set.h"
#include "person.h"

#ifdef _WIN32
#include <windows.h>
#endif

// ======================= ввод =======================

// читает значение типа T; при неверном вводе просит повторить
template <class T>
T Read(const std::string& prompt) {
    while (true) {
        std::cout << prompt;
        T x;
        if (std::cin >> x) {
            return x;
        }
        if (std::cin.eof()) {
            throw std::runtime_error("InputClosed");
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "  неверный ввод, попробуйте ещё раз\n";
    }
}

// читает всю строку (для ввода дерева/множества одной строкой)
std::string ReadLine(const std::string& prompt) {
    std::cout << prompt;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::string line;
    std::getline(std::cin, line);
    return line;
}

int ReadCount(const std::string& prompt) {
    while (true) {
        int n = Read<int>(prompt);
        if (n >= 0 && n <= 1000000) return n;
        std::cout << "  нужно число от 0 до 1000000\n";
    }
}

// ======================= случайные данные =======================

std::mt19937 rng(12345);

int RandomValue(int*)        { return (int)(rng() % 1000); }
double RandomValue(double*)  { return (rng() % 100000) / 100.0; }
std::string RandomValue(std::string*) {
    static const char* words[] = {"apple", "pear", "plum", "kiwi", "lime", "fig",
                                  "mango", "grape", "melon", "peach", "lemon", "cherry"};
    return std::string(words[rng() % 12]) + std::to_string(rng() % 100);
}

template <class T>
T RandomValue() { return RandomValue((T*)nullptr); }

// ======================= вывод =======================

template <class T>
void PrintTree(const BinarySearchTree<T>& t) {
    std::cout << "  элементов: " << t.GetCount() << "\n";
    if (t.GetCount() > 50) {
        std::cout << "  (больше 50 — содержимое не печатаем)\n";
        return;
    }
    std::cout << "  по возрастанию: ";
    t.ForEachKey([](const T& k) { std::cout << k << " "; });
    std::cout << "\n  строка (КЛП):   \"" << t.SaveToString() << "\"\n";
}

// высота есть только у AVL — печатаем, если она есть
template <class T> void PrintHeight(const AVLTree<T>& t) { std::cout << "  высота: " << t.GetHeight() << "\n"; }
template <class T> void PrintHeight(const BinarySearchTree<T>&) {}

// ======================= reduce: что посчитать =======================

// сумма — только для чисел; для строк — суммарная длина
template <class T>
typename std::enable_if<std::is_arithmetic<T>::value, T>::type
SumOf(const BinarySearchTree<T>& t) {
    return t.Reduce([](const T& x, const Empty&, T acc) { return acc + x; }, T());
}
template <class T>
typename std::enable_if<!std::is_arithmetic<T>::value, int>::type
SumOf(const BinarySearchTree<T>& t) {
    return t.Reduce([](const T& x, const Empty&, int acc) { return acc + (int)x.size(); }, 0);
}

// ======================= меню дерева =======================

template <class TTree, class T>
void TreeMenu(const std::string& title) {
    TTree tree;
    while (true) {
        std::cout << "\n===== " << title << " =====\n"
                  << " 1. Добавить элемент          2. Удалить элемент\n"
                  << " 3. Найти элемент             4. Заполнить случайно\n"
                  << " 5. Показать дерево           6. Очистить\n"
                  << " 7. where: оставить > x       8. where: оставить < x\n"
                  << " 9. reduce: сумма (для строк — сумма длин)\n"
                  << "10. Сохранить в строку        11. Прочитать из строки\n"
                  << "12. Извлечь поддерево         13. Проверить вхождение поддерева\n"
                  << "14. Все 6 обходов             15. Прошить и пройти по прошивке\n"
                  << "16. Слить с деревом из строки\n"
                  << " 0. Назад\n";
        int cmd = Read<int>("> ");
        if (cmd == 0) return;
        try {
            switch (cmd) {
            case 1: {
                T x = Read<T>("элемент: ");
                tree.Add(x);
                std::cout << "  добавлен\n";
                PrintHeight(tree);
                break;
            }
            case 2: {
                T x = Read<T>("элемент: ");
                tree.Remove(x);
                std::cout << "  удалён\n";
                break;
            }
            case 3: {
                T x = Read<T>("элемент: ");
                std::cout << (tree.Contains(x) ? "  есть\n" : "  нет\n");
                break;
            }
            case 4: {
                int n = ReadCount("сколько элементов добавить: ");
                int added = 0;
                for (int i = 0; i < n * 3 && added < n; i++) {   // повторы пропускаем
                    T x = RandomValue<T>();
                    if (!tree.Contains(x)) { tree.Add(x); added++; }
                }
                std::cout << "  добавлено: " << added << "\n";
                PrintTree(tree);
                PrintHeight(tree);
                break;
            }
            case 5:
                PrintTree(tree);
                PrintHeight(tree);
                break;
            case 6:
                tree = TTree();
                std::cout << "  дерево пустое\n";
                break;
            case 7:
            case 8: {
                T x = Read<T>("x: ");
                std::cout << "исходное:\n";
                PrintTree(tree);
                TTree r = (cmd == 7)
                    ? tree.Where([&](const T& k, const Empty&) { return x < k; })
                    : tree.Where([&](const T& k, const Empty&) { return k < x; });
                std::cout << "результат:\n";
                PrintTree(r);
                PrintHeight(r);
                break;
            }
            case 9:
                std::cout << "  результат: " << SumOf<T>(tree) << "\n";
                break;
            case 10:
                std::cout << "  \"" << tree.SaveToString() << "\"\n";
                break;
            case 11: {
                std::string s = ReadLine("строка (элементы через пробел, порядок КЛП): ");
                TTree t;
                t.LoadFromString(s);      // при ошибке исключение — дерево не трогаем
                tree = t;
                std::cout << "  прочитано\n";
                PrintTree(tree);
                break;
            }
            case 12: {
                T x = Read<T>("корень поддерева: ");
                TTree sub = tree.ExtractSubtree(x);
                std::cout << "поддерево:\n";
                PrintTree(sub);
                break;
            }
            case 13: {
                std::string s = ReadLine("искомое дерево строкой (КЛП): ");
                TTree other;
                other.LoadFromString(s);
                std::cout << (tree.ContainsSubtree(other) ? "  входит\n" : "  не входит\n");
                break;
            }
            case 14: {
                const char* orders[] = {"NLR", "NRL", "LNR", "LRN", "RNL", "RLN"};
                const char* names[]  = {"КЛП", "КПЛ", "ЛКП", "ЛПК", "ПКЛ", "ПЛК"};
                for (int i = 0; i < 6; i++) {
                    std::cout << "  " << names[i] << " (" << orders[i] << "): ";
                    tree.ForEachInOrder(orders[i], [](const T& k, const Empty&) { std::cout << k << " "; });
                    std::cout << "\n";
                }
                break;
            }
            case 15: {
                std::string order = Read<std::string>("порядок (NLR, NRL, LNR, LRN, RNL, RLN; N-корень, L-лево, R-право): ");
                tree.Thread(order);
                std::cout << "  цепочка next: ";
                tree.ForEachThreaded([](const T& k, const Empty&) { std::cout << k << " -> "; });
                std::cout << "nullptr\n";
                break;
            }
            case 16: {
                std::string s = ReadLine("второе дерево строкой (КЛП): ");
                TTree other;
                other.LoadFromString(s);
                std::cout << "первое:\n";
                PrintTree(tree);
                std::cout << "второе:\n";
                PrintTree(other);
                TTree merged = tree.Merge(other);
                std::cout << "слияние:\n";
                PrintTree(merged);
                PrintHeight(merged);
                break;
            }
            default:
                std::cout << "  нет такого пункта\n";
            }
        }
        catch (const std::runtime_error&) {
            throw;                                   // ввод закрыт — выходим совсем
        }
        catch (const std::exception& e) {
            std::cout << "  ошибка: " << e.what() << "\n";
        }
    }
}

// ======================= меню множеств =======================

template <class T>
void SetMenu(const std::string& title) {
    Set<T> a, b;
    while (true) {
        std::cout << "\n===== " << title << " =====\n"
                  << "A = " << a << "\nB = " << b << "\n"
                  << " 1. Добавить в A              2. Добавить в B\n"
                  << " 3. Удалить из A              4. Удалить из B\n"
                  << " 5. Заполнить A и B случайно  6. Очистить A и B\n"
                  << " 7. A + B (объединение)       8. A * B (пересечение)\n"
                  << " 9. A - B (разность)         10. B - A\n"
                  << "11. A ⊆ B ?                  12. A == B ?\n"
                  << "13. Ввести A строкой         14. Ввести B строкой\n"
                  << " 0. Назад\n";
        int cmd = Read<int>("> ");
        if (cmd == 0) return;
        try {
            switch (cmd) {
            case 1: a.Add(Read<T>("элемент: ")); break;
            case 2: b.Add(Read<T>("элемент: ")); break;
            case 3: a.Remove(Read<T>("элемент: ")); break;
            case 4: b.Remove(Read<T>("элемент: ")); break;
            case 5: {
                int n = ReadCount("сколько элементов в каждом: ");
                for (int i = 0; i < n; i++) { a.Add(RandomValue<T>()); b.Add(RandomValue<T>()); }
                break;
            }
            case 6: a = Set<T>(); b = Set<T>(); break;
            case 7:  std::cout << "  A + B = " << (a + b) << "\n"; break;
            case 8:  std::cout << "  A * B = " << (a * b) << "\n"; break;
            case 9:  std::cout << "  A - B = " << (a - b) << "\n"; break;
            case 10: std::cout << "  B - A = " << (b - a) << "\n"; break;
            case 11: std::cout << (a.IsSubsetOf(b) ? "  да\n" : "  нет\n"); break;
            case 12: std::cout << (a == b ? "  да\n" : "  нет\n"); break;
            case 13:
            case 14: {
                Set<T> s;
                s.FromString(ReadLine("множество, например {1, 2, 3}: "));
                (cmd == 13 ? a : b) = s;
                break;
            }
            default:
                std::cout << "  нет такого пункта\n";
            }
        }
        catch (const std::runtime_error&) {
            throw;
        }
        catch (const std::exception& e) {
            std::cout << "  ошибка: " << e.what() << "\n";
        }
    }
}

// ======================= люди: map / where / reduce на словаре =======================

void PeopleMenu() {
    // ключ — номер человека, значение — человек
    AVLTree<int, Person> people;
    static const char* first[] = {"Ivan", "Petr", "Anna", "Maria", "Oleg", "Olga"};
    static const char* last[]  = {"Ivanov", "Petrova", "Sidorov", "Smirnova", "Kuznetsov"};
    auto print = [](const AVLTree<int, Person>& t) {
        std::cout << "  людей: " << t.GetCount() << "\n";
        if (t.GetCount() > 30) { std::cout << "  (больше 30 — не печатаем)\n"; return; }
        t.ForEach([](const int& id, const Person& p) { std::cout << "  " << id << ": " << p << "\n"; });
    };

    while (true) {
        std::cout << "\n===== Люди (словарь «номер -> человек») =====\n"
                  << " 1. Заполнить случайно        2. Показать\n"
                  << " 3. where: родившиеся до года\n"
                  << " 4. map: все на N лет старше (год рождения - N)\n"
                  << " 5. reduce: самый ранний год рождения\n"
                  << " 0. Назад\n";
        int cmd = Read<int>("> ");
        if (cmd == 0) return;
        try {
            switch (cmd) {
            case 1: {
                int n = ReadCount("сколько: ");
                people = AVLTree<int, Person>();
                for (int i = 1; i <= n; i++) {
                    people.Add(i, Person(first[rng() % 6], "", last[rng() % 5], 1950 + (int)(rng() % 70)));
                }
                print(people);
                break;
            }
            case 2: print(people); break;
            case 3: {
                int year = Read<int>("год: ");
                print(people.Where([&](const int&, const Person& p) { return p.GetBirthYear() < year; }));
                break;
            }
            case 4: {
                int n = Read<int>("N: ");
                print(people.Map([&](const Person& p) {
                    return Person(p.GetFirstName(), p.GetMiddleName(), p.GetLastName(), p.GetBirthYear() - n);
                }));
                break;
            }
            case 5: {
                if (people.GetCount() == 0) { std::cout << "  пусто\n"; break; }
                int minYear = people.Reduce([](const int&, const Person& p, int acc) {
                    return p.GetBirthYear() < acc ? p.GetBirthYear() : acc;
                }, std::numeric_limits<int>::max());
                std::cout << "  самый ранний год: " << minYear << "\n";
                break;
            }
            default:
                std::cout << "  нет такого пункта\n";
            }
        }
        catch (const std::runtime_error&) {
            throw;
        }
        catch (const std::exception& e) {
            std::cout << "  ошибка: " << e.what() << "\n";
        }
    }
}

// ======================= главное меню =======================

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);       // русский текст в консоли Windows
    SetConsoleCP(CP_UTF8);
#endif
    try {
        while (true) {
            std::cout << "\n========== ЛР-1: деревья поиска ==========\n"
                      << " 1. Дерево поиска, целые числа\n"
                      << " 2. Сбалансированное (АВЛ) дерево, целые числа\n"
                      << " 3. Сбалансированное дерево, вещественные числа\n"
                      << " 4. Сбалансированное дерево, строки\n"
                      << " 5. Множества целых чисел\n"
                      << " 6. Множества строк\n"
                      << " 7. Люди: map / where / reduce\n"
                      << " 0. Выход\n";
            int cmd = Read<int>("> ");
            switch (cmd) {
            case 0: return 0;
            case 1: TreeMenu<BinarySearchTree<int>, int>("Дерево поиска (int)"); break;
            case 2: TreeMenu<AVLTree<int>, int>("АВЛ-дерево (int)"); break;
            case 3: TreeMenu<AVLTree<double>, double>("АВЛ-дерево (double)"); break;
            case 4: TreeMenu<AVLTree<std::string>, std::string>("АВЛ-дерево (string)"); break;
            case 5: SetMenu<int>("Множества (int)"); break;
            case 6: SetMenu<std::string>("Множества (string)"); break;
            case 7: PeopleMenu(); break;
            default: std::cout << "  нет такого пункта\n";
            }
        }
    }
    catch (const std::runtime_error&) {
        // ввод закончился (Ctrl+Z / конец файла) — просто выходим
    }
    return 0;
}
