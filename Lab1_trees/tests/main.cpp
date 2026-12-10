// Автотесты ЛР-1.
// Каждый тест — отдельная функция. CHECK(условие) считает проверки
// и печатает строку, если условие ложно. В конце — итог.
#include <iostream>
#include <sstream>
#include <string>
#include "set.h"

static int checks = 0;
static int failed = 0;

#define CHECK(cond) do {                                              \
    checks++;                                                         \
    if (!(cond)) {                                                    \
        failed++;                                                     \
        std::cout << "FAIL line " << __LINE__ << ":  " #cond "\n";    \
    }                                                                 \
} while (0)

// ---------- Where ----------

void TestWhereEven() {
    BinarySearchTree<int> t;
    for (int i = 1; i <= 10; i++) t.Add(i);
    auto even = t.Where([](const int& k, const Empty&) { return k % 2 == 0; });
    CHECK(even.GetCount() == 5);
    CHECK(even.Contains(4));
    CHECK(!even.Contains(3));
    CHECK(t.GetCount() == 10);          // исходное не изменилось
}

void TestWhereNoneAndAll() {
    BinarySearchTree<int> t;
    for (int i = 1; i <= 10; i++) t.Add(i);
    auto none = t.Where([](const int&, const Empty&) { return false; });
    auto all  = t.Where([](const int&, const Empty&) { return true; });
    CHECK(none.GetCount() == 0);        // пустой результат — не ошибка
    CHECK(all.GetCount() == 10);
}

void TestWhereEmptyTree() {
    BinarySearchTree<int> t;
    auto r = t.Where([](const int&, const Empty&) { return true; });
    CHECK(r.GetCount() == 0);
}

void TestWhereByValue() {
    BinarySearchTree<int, int> t;
    for (int i = 1; i <= 5; i++) t.Add(i, i * 10);
    auto big = t.Where([](const int&, const int& v) { return v > 25; });
    CHECK(big.GetCount() == 3);         // 30, 40, 50
    CHECK(*big.Find(4) == 40);          // значение перенеслось вместе с ключом
}

// ---------- Map ----------

void TestMapDoubles() {
    BinarySearchTree<int, int> m;
    for (int i = 1; i <= 5; i++) m.Add(i, i * 10);
    auto doubled = m.Map([](const int& v) { return v * 2; });
    CHECK(doubled.GetCount() == 5);
    CHECK(*doubled.Find(3) == 60);
    CHECK(*m.Find(3) == 30);            // исходное не изменилось
    CHECK(doubled.Contains(1) && doubled.Contains(5));   // ключи те же
    CHECK(!doubled.Contains(20));       // ключи не превратились в значения
}

void TestMapEmptyTree() {
    BinarySearchTree<int, int> m;
    auto r = m.Map([](const int& v) { return v + 1; });
    CHECK(r.GetCount() == 0);
}

// ---------- Reduce ----------

void TestReduceSum() {
    BinarySearchTree<int> t;
    for (int i = 1; i <= 10; i++) t.Add(i);
    int sum = t.Reduce([](const int& k, const Empty&, int acc) { return k + acc; }, 0);
    CHECK(sum == 55);
}

void TestReduceProduct() {
    BinarySearchTree<int> t;
    for (int i = 1; i <= 5; i++) t.Add(i);
    int prod = t.Reduce([](const int& k, const Empty&, int acc) { return k * acc; }, 1);
    CHECK(prod == 120);
}

void TestReduceEmptyTree() {
    BinarySearchTree<int> t;
    int r = t.Reduce([](const int& k, const Empty&, int acc) { return k + acc; }, 42);
    CHECK(r == 42);                     // пустое дерево -> стартовое значение
}

// пример из задания: f(x, acc) = 2x + 3acc, [1,2,3], старт 4
// f(1,4)=14, f(2,14)=46, f(3,46)=144 (в PDF опечатка: 132)
void TestReduceOrder() {
    BinarySearchTree<int> t;
    t.Add(2); t.Add(1); t.Add(3);       // порядок вставки не важен — обход по возрастанию
    int r = t.Reduce([](const int& x, const Empty&, int acc) { return 2 * x + 3 * acc; }, 4);
    CHECK(r == 144);
}

void TestReduceValues() {
    BinarySearchTree<int, int> m;
    for (int i = 1; i <= 4; i++) m.Add(i, i * 10);
    int sum = m.Reduce([](const int&, const int& v, int acc) { return v + acc; }, 0);
    CHECK(sum == 100);
}

// ---------- AVL: where/map возвращают сбалансированное дерево ----------

void TestAvlWhereBalanced() {
    AVLTree<int> a;
    for (int i = 1; i <= 1000; i++) a.Add(i);
    auto r = a.Where([](const int&, const Empty&) { return true; });
    CHECK(r.GetCount() == 1000);
    CHECK(r.GetHeight() <= 15);         // у палки было бы 1000
}

void TestAvlWhereFilter() {
    AVLTree<int> a;
    for (int i = 1; i <= 1000; i++) a.Add(i);
    auto r = a.Where([](const int& k, const Empty&) { return k % 3 == 0; });
    CHECK(r.GetCount() == 333);
    CHECK(r.Contains(999) && !r.Contains(1000));
    CHECK(r.GetHeight() <= 13);
}

void TestAvlMapBalanced() {
    AVLTree<int, int> a;
    for (int i = 1; i <= 1000; i++) a.Add(i, i);
    auto r = a.Map([](const int& v) { return -v; });
    CHECK(r.GetCount() == 1000);
    CHECK(*r.Find(500) == -500);
    CHECK(r.GetHeight() <= 15);
}

void TestBstWhereStillWorks() {         // базовая версия не сломалась
    BinarySearchTree<int> t;
    for (int i = 1; i <= 10; i++) t.Add(i);
    auto r = t.Where([](const int& k, const Empty&) { return k > 5; });
    CHECK(r.GetCount() == 5);
}

// ---------- Сохранение в строку (КЛП) ----------

void TestSaveSet() {
    BinarySearchTree<int> t;
    t.Add(4); t.Add(2); t.Add(6); t.Add(1); t.Add(3);
    //        4
    //      2   6
    //     1 3
    CHECK(t.SaveToString() == "4  2  1  3  6  ");   // КЛП; двойной пробел — пустое значение
}

void TestSaveMap() {
    BinarySearchTree<int, int> m;
    m.Add(4, 40); m.Add(2, 20); m.Add(6, 60);
    CHECK(m.SaveToString() == "4 40 2 20 6 60 ");
}

void TestSaveEmpty() {
    BinarySearchTree<int> t;
    CHECK(t.SaveToString() == "");
}

void TestSaveAvlShape() {
    AVLTree<int> a;
    a.Add(1); a.Add(2); a.Add(3);       // после поворота корень 2
    CHECK(a.SaveToString() == "2  1  3  ");
}

// ---------- Чтение из строки ----------

void TestLoadRoundTripSet() {
    BinarySearchTree<int> t;
    int keys[] = {50, 30, 70, 20, 40, 60, 80, 35};
    for (int k : keys) t.Add(k);
    BinarySearchTree<int> copy;
    copy.LoadFromString(t.SaveToString());
    CHECK(copy.GetCount() == t.GetCount());
    CHECK(copy.SaveToString() == t.SaveToString());   // та же форма дерева
}

void TestLoadRoundTripMap() {
    BinarySearchTree<int, int> m;
    m.Add(4, 40); m.Add(2, 20); m.Add(6, 60);
    BinarySearchTree<int, int> copy;
    copy.LoadFromString(m.SaveToString());
    CHECK(*copy.Find(2) == 20);
    CHECK(copy.SaveToString() == m.SaveToString());
}

void TestLoadEmptyString() {
    BinarySearchTree<int> t;
    t.LoadFromString("");
    CHECK(t.GetCount() == 0);
}

// ожидаем, что вызов бросит исключение
template <typename Action>
bool Throws(Action a) {
    try { a(); } catch (const std::exception&) { return true; }
    return false;
}

void TestLoadErrors() {
    CHECK(Throws([] { BinarySearchTree<int, int> m; m.LoadFromString("4 40 2"); }));     // нет значения
    CHECK(Throws([] { BinarySearchTree<int, int> m; m.LoadFromString("4 40 abc"); }));   // мусор
    CHECK(Throws([] { BinarySearchTree<int> t; t.LoadFromString("4 x"); }));             // мусор во множестве
    CHECK(Throws([] { BinarySearchTree<int> t; t.Add(1); t.LoadFromString("2"); }));     // дерево не пустое
    CHECK(Throws([] { BinarySearchTree<int> t; t.LoadFromString("1 1"); }));             // повторный ключ
}

// ---------- Извлечение поддерева ----------

void TestExtractSubtree() {
    BinarySearchTree<int> t;
    int keys[] = {50, 30, 70, 20, 40, 35};
    for (int k : keys) t.Add(k);
    auto sub = t.ExtractSubtree(30);
    CHECK(sub.GetCount() == 4);                        // 30, 20, 40, 35
    CHECK(sub.SaveToString() == "30  20  40  35  ");
    CHECK(!sub.Contains(50));
    CHECK(t.GetCount() == 6);                          // оригинал не тронут
}

void TestExtractIndependent() {
    BinarySearchTree<int> t;
    int keys[] = {50, 30, 70, 20, 40};
    for (int k : keys) t.Add(k);
    auto sub = t.ExtractSubtree(30);
    sub.Add(25);                                       // меняем копию
    sub.Remove(40);
    CHECK(!t.Contains(25));                            // оригинал не изменился
    CHECK(t.Contains(40));
}

void TestExtractLeafAndRoot() {
    BinarySearchTree<int> t;
    int keys[] = {50, 30, 70};
    for (int k : keys) t.Add(k);
    CHECK(t.ExtractSubtree(70).GetCount() == 1);       // лист
    CHECK(t.ExtractSubtree(50).GetCount() == 3);       // корень = всё дерево
    CHECK(Throws([&] { t.ExtractSubtree(999); }));     // нет такого ключа
}

void TestExtractAvl() {
    AVLTree<int> a;
    for (int i = 1; i <= 1000; i++) a.Add(i);
    auto sub = a.ExtractSubtree(256);                  // где-то внутри дерева
    CHECK(sub.GetCount() > 1);
    CHECK(sub.GetHeight() <= a.GetHeight());           // это AVL, у него есть высота
    sub.Add(100000);                                   // копия продолжает балансироваться
    CHECK(sub.Contains(100000));
}

// ---------- Поиск на вхождение поддерева ----------

void TestContainsSubtree() {
    BinarySearchTree<int> t;
    int keys[] = {50, 30, 70, 20, 40, 35, 60, 80};
    for (int k : keys) t.Add(k);
    CHECK(t.ContainsSubtree(t.ExtractSubtree(30)));   // извлечённое — находится
    CHECK(t.ContainsSubtree(t.ExtractSubtree(70)));
    CHECK(t.ContainsSubtree(t.ExtractSubtree(35)));   // лист
    CHECK(t.ContainsSubtree(t));                      // дерево входит само в себя
}

void TestContainsSubtreeNegative() {
    BinarySearchTree<int> t;
    int keys[] = {50, 30, 70, 20, 40};
    for (int k : keys) t.Add(k);

    auto sub = t.ExtractSubtree(30);                   // 30 20 40
    sub.Add(45);                                       // другая форма
    CHECK(!t.ContainsSubtree(sub));

    BinarySearchTree<int> onlyRoot;                    // 30 без детей — форма не та
    onlyRoot.Add(30);
    CHECK(!t.ContainsSubtree(onlyRoot));

    BinarySearchTree<int> absent;                      // корня нет в дереве
    absent.Add(999);
    CHECK(!t.ContainsSubtree(absent));
}

void TestContainsSubtreeEmpty() {
    BinarySearchTree<int> t, empty;
    t.Add(1);
    CHECK(t.ContainsSubtree(empty));                   // пустое входит в любое
    CHECK(empty.ContainsSubtree(empty));
    CHECK(!empty.ContainsSubtree(t));
}

// ---------- Множество ----------

void TestSetAddNoDuplicates() {
    Set<int> s;
    s.Add(1); s.Add(2); s.Add(2); s.Add(1);   // повторы — не ошибка
    CHECK(s.GetCount() == 2);
    CHECK(s.Contains(1) && s.Contains(2));
}

void TestSetRemove() {
    Set<int> s;
    for (int i = 1; i <= 5; i++) s.Add(i);
    s.Remove(3);
    CHECK(s.GetCount() == 4);
    CHECK(!s.Contains(3));
    CHECK(Throws([&] { s.Remove(3); }));       // удалить отсутствующий — ошибка
}

void TestSetBalanced() {
    Set<int> s;
    for (int i = 1; i <= 1000; i++) s.Add(i); // по возрастанию — для AVL не страшно
    CHECK(s.GetCount() == 1000);
    CHECK(s.GetHeight() <= 15);
}

void TestSetStrings() {
    Set<std::string> s;
    s.Add("b"); s.Add("a"); s.Add("b");
    CHECK(s.GetCount() == 2);
    CHECK(s.Contains("a"));
}

void TestSetIntersection() {
    Set<int> a, b;
    for (int i = 1; i <= 4; i++) a.Add(i);   // {1,2,3,4}
    for (int i = 3; i <= 5; i++) b.Add(i);   // {3,4,5}
    Set<int> c = a.Intersection(b);
    CHECK(c.GetCount() == 2);
    CHECK(c.Contains(3) && c.Contains(4));
    CHECK(!c.Contains(1) && !c.Contains(5));
    CHECK(a.GetCount() == 4 && b.GetCount() == 3);   // исходные не изменились
    CHECK(b.Intersection(a).GetCount() == 2);        // A ∩ B = B ∩ A
}

void TestSetIntersectionEmpty() {
    Set<int> a, b, empty;
    a.Add(1); a.Add(2);
    b.Add(3);
    CHECK(a.Intersection(b).GetCount() == 0);        // не пересекаются
    CHECK(a.Intersection(empty).GetCount() == 0);
    CHECK(a.Intersection(a).GetCount() == 2);        // A ∩ A = A
}

void TestSetDifference() {
    Set<int> a, b;
    for (int i = 1; i <= 4; i++) a.Add(i);   // {1,2,3,4}
    for (int i = 3; i <= 5; i++) b.Add(i);   // {3,4,5}
    Set<int> d = a.Difference(b);
    CHECK(d.GetCount() == 2);
    CHECK(d.Contains(1) && d.Contains(2));
    CHECK(!d.Contains(3) && !d.Contains(5));
    CHECK(b.Difference(a).GetCount() == 1);         // {5}: вычитание не симметрично
    CHECK(a.Difference(a).GetCount() == 0);         // A − A = пусто
}

void TestSetUnion() {
    Set<int> a, b, empty;
    for (int i = 1; i <= 4; i++) a.Add(i);
    for (int i = 3; i <= 5; i++) b.Add(i);
    Set<int> u = a.Union(b);
    CHECK(u.GetCount() == 5);                       // общие 3, 4 — по одному разу
    for (int i = 1; i <= 5; i++) CHECK(u.Contains(i));
    CHECK(a.GetCount() == 4 && b.GetCount() == 3);  // исходные не изменились
    CHECK(a.Union(empty).GetCount() == 4);
    CHECK(empty.Union(b).GetCount() == 3);
}

void TestSetSubset() {
    Set<int> a, b, c, empty;
    a.Add(1); a.Add(2);                      // {1,2}
    for (int i = 1; i <= 3; i++) b.Add(i);   // {1,2,3}
    c.Add(1); c.Add(4);                      // {1,4}
    CHECK(a.IsSubsetOf(b));
    CHECK(!b.IsSubsetOf(a));                 // больше элементов — не подмножество
    CHECK(!c.IsSubsetOf(b));                 // 4 нет в b
    CHECK(empty.IsSubsetOf(a));              // пустое — подмножество любого
    CHECK(empty.IsSubsetOf(empty));
    CHECK(b.IsSubsetOf(b));                  // A ⊆ A
}

void TestSetEquals() {
    Set<int> a, b, c;
    a.Add(1); a.Add(2); a.Add(3);
    b.Add(3); b.Add(1); b.Add(2);            // тот же состав, другой порядок
    c.Add(1); c.Add(2);
    CHECK(a.Equals(b));
    CHECK(b.Equals(a));
    CHECK(!a.Equals(c));
    CHECK(!c.Equals(a));
    Set<int> d; d.Add(1); d.Add(5);          // размер как у c, состав другой
    CHECK(!c.Equals(d));
}

void TestSetLaws() {                         // законы алгебры множеств
    Set<int> a, b;
    for (int i = 1; i <= 50; i++) if (i % 2) a.Add(i);
    for (int i = 1; i <= 50; i++) if (i % 3) b.Add(i);
    CHECK(a.Intersection(b).IsSubsetOf(a));
    CHECK(a.IsSubsetOf(a.Union(b)));
    CHECK(a.Union(b).Equals(b.Union(a)));                          // коммутативность
    CHECK(a.Difference(b).Union(a.Intersection(b)).Equals(a));     // (A−B) ∪ (A∩B) = A
    CHECK(a.Difference(b).Intersection(b).GetCount() == 0);        // (A−B) ∩ B = ∅
}

void TestSetToString() {
    Set<int> s, empty, one;
    s.Add(3); s.Add(1); s.Add(2);
    CHECK(s.ToString() == "{1, 2, 3}");      // по возрастанию, без лишних запятых
    CHECK(empty.ToString() == "{}");
    one.Add(7);
    CHECK(one.ToString() == "{7}");
}

void TestSetFromString() {
    Set<int> s;
    s.FromString("{3, 1, 2, 2}");            // порядок и повторы не важны
    CHECK(s.GetCount() == 3);
    CHECK(s.ToString() == "{1, 2, 3}");

    Set<int> e;
    e.FromString("  { }  ");                 // пустое, с пробелами
    CHECK(e.GetCount() == 0);

    Set<int> r;                              // туда и обратно
    for (int i = 10; i >= 1; i--) r.Add(i * 3);
    Set<int> r2;
    r2.FromString(r.ToString());
    CHECK(r2.Equals(r));
}

void TestSetFromStringErrors() {
    CHECK(Throws([] { Set<int> s; s.FromString(""); }));
    CHECK(Throws([] { Set<int> s; s.FromString("1, 2"); }));        // нет {
    CHECK(Throws([] { Set<int> s; s.FromString("{1, 2"); }));       // нет }
    CHECK(Throws([] { Set<int> s; s.FromString("{1; 2}"); }));      // не та запятая
    CHECK(Throws([] { Set<int> s; s.FromString("{1,}"); }));        // нет элемента
    CHECK(Throws([] { Set<int> s; s.FromString("{1} x"); }));       // мусор после }
    CHECK(Throws([] { Set<int> s; s.FromString("{a}"); }));         // не число
    CHECK(Throws([] { Set<int> s; s.Add(1); s.FromString("{2}"); })); // не пустое
}

void TestSetOperators() {
    Set<int> a, b;
    for (int i = 1; i <= 4; i++) a.Add(i);   // {1,2,3,4}
    for (int i = 3; i <= 5; i++) b.Add(i);   // {3,4,5}
    CHECK((a + b).ToString() == "{1, 2, 3, 4, 5}");
    CHECK((a * b).ToString() == "{3, 4}");
    CHECK((a - b).ToString() == "{1, 2}");
    CHECK((a * b) + (a - b) == a);           // закон через операторы
    CHECK(a != b);
    CHECK(!(a == b));

    std::ostringstream out;
    out << a << " " << b;                    // цепочка вывода
    CHECK(out.str() == "{1, 2, 3, 4} {3, 4, 5}");
}

// ---------- Обходы в любом порядке ----------

// дерево        4
//             2   6
//            1 3 5 7
template <class TTree>
std::string Walk(const TTree& t, const std::string& order) {
    std::ostringstream out;
    t.ForEachInOrder(order, [&](const int& k, const Empty&) { out << k << " "; });
    return out.str();
}

void TestTraverseAllOrders() {
    BinarySearchTree<int> t;
    int keys[] = {4, 2, 6, 1, 3, 5, 7};
    for (int k : keys) t.Add(k);
    CHECK(Walk(t, "NLR") == "4 2 1 3 6 5 7 ");   // КЛП
    CHECK(Walk(t, "NRL") == "4 6 7 5 2 3 1 ");   // КПЛ
    CHECK(Walk(t, "LNR") == "1 2 3 4 5 6 7 ");   // ЛКП — по возрастанию
    CHECK(Walk(t, "LRN") == "1 3 2 5 7 6 4 ");   // ЛПК
    CHECK(Walk(t, "RNL") == "7 6 5 4 3 2 1 ");   // ПКЛ — по убыванию
    CHECK(Walk(t, "RLN") == "7 5 6 3 1 2 4 ");   // ПЛК
}

void TestTraverseEdgeCases() {
    BinarySearchTree<int> empty, one;
    CHECK(Walk(empty, "NLR") == "");             // пустое дерево — ничего
    one.Add(42);
    CHECK(Walk(one, "RLN") == "42 ");            // один узел — в любом порядке он

    AVLTree<int> a;                              // у АВЛ тоже работает
    for (int i = 1; i <= 7; i++) a.Add(i);
    CHECK(Walk(a, "LNR") == "1 2 3 4 5 6 7 ");
    CHECK(Walk(a, "RNL") == "7 6 5 4 3 2 1 ");
}

void TestTraverseBadOrder() {
    BinarySearchTree<int> t;
    t.Add(1);
    CHECK(Throws([&] { Walk(t, "NL"); }));       // короткая
    CHECK(Throws([&] { Walk(t, "NLRN"); }));     // длинная
    CHECK(Throws([&] { Walk(t, "NNR"); }));      // нет L
    CHECK(Throws([&] { Walk(t, "LLR"); }));      // нет N
    CHECK(Throws([&] { Walk(t, "NLX"); }));      // нет R
    CHECK(Throws([&] { Walk(t, "nlr"); }));      // регистр важен
    CHECK(Throws([&] { Walk(t, ""); }));         // пустая
}

// ---------- Прошивка ----------

// перебор по прошивке в строку
template <class TTree>
std::string Chain(const TTree& t) {
    std::ostringstream out;
    t.ForEachThreaded([&](const int& k, const Empty&) { out << k << " "; });
    return out.str();
}

void TestThreadAllOrders() {
    BinarySearchTree<int> t;
    int keys[] = {4, 2, 6, 1, 3, 5, 7};
    for (int k : keys) t.Add(k);
    const char* orders[] = {"NLR", "NRL", "LNR", "LRN", "RNL", "RLN"};
    for (const char* o : orders) {
        t.Thread(o);
        CHECK(t.IsThreaded());
        CHECK(Chain(t) == Walk(t, o));         // цепочка = обход в том же порядке
    }
}

void TestThreadRethread() {
    BinarySearchTree<int> t;
    int keys[] = {4, 2, 6, 1, 3, 5, 7};
    for (int k : keys) t.Add(k);
    t.Thread("LNR");
    CHECK(Chain(t) == "1 2 3 4 5 6 7 ");
    t.Thread("NLR");                            // перепрошили — старые next перезаписаны
    CHECK(Chain(t) == "4 2 1 3 6 5 7 ");       // и цепочка закончилась на 7, не ушла дальше
    t.Thread("RNL");
    CHECK(Chain(t) == "7 6 5 4 3 2 1 ");
}

void TestThreadInvalidation() {
    BinarySearchTree<int> t;
    t.Add(2); t.Add(1); t.Add(3);
    CHECK(!t.IsThreaded());                     // новое дерево не прошито
    CHECK(Throws([&] { Chain(t); }));           // перебор без прошивки — ошибка
    t.Thread("LNR");
    CHECK(t.IsThreaded());
    t.Add(4);
    CHECK(!t.IsThreaded());                     // Add сбросил прошивку
    t.Thread("LNR");
    CHECK(Chain(t) == "1 2 3 4 ");              // новый узел в цепочке
    t.Remove(2);
    CHECK(!t.IsThreaded());                     // Remove тоже
    t.Thread("LNR");
    CHECK(Chain(t) == "1 3 4 ");
}

void TestThreadEdgeCases() {
    BinarySearchTree<int> empty, one;
    empty.Thread("NLR");
    CHECK(Chain(empty) == "");                  // пустое дерево — пустая цепочка
    one.Add(42);
    one.Thread("RLN");
    CHECK(Chain(one) == "42 ");
    CHECK(Throws([&] { one.Thread("NNR"); }));  // неверный порядок
}

void TestThreadAvlAndCopy() {
    AVLTree<int> a;
    for (int i = 1; i <= 100; i++) a.Add(i);    // с поворотами
    a.Thread("LNR");
    CHECK(Chain(a) == Walk(a, "LNR"));
    a.Thread("LRN");
    CHECK(Chain(a) == Walk(a, "LRN"));

    AVLTree<int> copy(a);
    CHECK(!copy.IsThreaded());                  // копия — новые узлы, не прошита
    AVLTree<int> moved(std::move(a));
    CHECK(moved.IsThreaded());                  // перемещение забирает прошивку
    CHECK(Chain(moved) == Walk(moved, "LRN"));
    CHECK(!a.IsThreaded());                     // у источника ничего не осталось

    AVLTree<int> assigned;
    assigned = moved;                           // присваивание через копию
    CHECK(!assigned.IsThreaded());
}

// ---------- Слияние ----------

void TestMerge() {
    BinarySearchTree<int, int> a, b;
    a.Add(1, 10); a.Add(3, 30);
    b.Add(2, 20); b.Add(3, 99);                  // ключ 3 есть в обоих
    auto m = a.Merge(b);
    CHECK(m.GetCount() == 3);
    CHECK(*m.Find(1) == 10 && *m.Find(2) == 20);
    CHECK(*m.Find(3) == 30);                     // при совпадении — своё значение
    CHECK(a.GetCount() == 2 && b.GetCount() == 2); // исходные не изменились
    CHECK(*b.Find(3) == 99);
}

void TestMergeEmpty() {
    BinarySearchTree<int> a, empty;
    a.Add(5); a.Add(1);
    CHECK(a.Merge(empty).SaveToString() == a.SaveToString());   // A + ∅ = A той же формы
    CHECK(empty.Merge(a).GetCount() == 2);
    CHECK(empty.Merge(empty).GetCount() == 0);
}

void TestMergeAvl() {
    AVLTree<int> a, b;
    for (int i = 1; i <= 500; i++) a.Add(i);
    for (int i = 501; i <= 1000; i++) b.Add(i); // всё «справа» — без балансировки была бы палка
    AVLTree<int> m = a.Merge(b);                 // результат — AVL
    CHECK(m.GetCount() == 1000);
    CHECK(m.GetHeight() <= 15);
    m.Add(0);                                    // результат — независимое дерево
    CHECK(!a.Contains(0));
}

int main() {
    TestWhereEven();
    TestWhereNoneAndAll();
    TestWhereEmptyTree();
    TestWhereByValue();
    TestMapDoubles();
    TestMapEmptyTree();
    TestReduceSum();
    TestReduceProduct();
    TestReduceEmptyTree();
    TestReduceOrder();
    TestReduceValues();
    TestAvlWhereBalanced();
    TestAvlWhereFilter();
    TestAvlMapBalanced();
    TestBstWhereStillWorks();
    TestSaveSet();
    TestSaveMap();
    TestSaveEmpty();
    TestSaveAvlShape();
    TestLoadRoundTripSet();
    TestLoadRoundTripMap();
    TestLoadEmptyString();
    TestLoadErrors();
    TestExtractSubtree();
    TestExtractIndependent();
    TestExtractLeafAndRoot();
    TestExtractAvl();
    TestContainsSubtree();
    TestContainsSubtreeNegative();
    TestContainsSubtreeEmpty();
    TestSetAddNoDuplicates();
    TestSetRemove();
    TestSetBalanced();
    TestSetStrings();
    TestSetIntersection();
    TestSetIntersectionEmpty();
    TestSetDifference();
    TestSetUnion();
    TestSetSubset();
    TestSetEquals();
    TestSetLaws();
    TestSetToString();
    TestSetFromString();
    TestSetFromStringErrors();
    TestSetOperators();
    TestTraverseAllOrders();
    TestTraverseEdgeCases();
    TestTraverseBadOrder();
    TestThreadAllOrders();
    TestThreadRethread();
    TestThreadInvalidation();
    TestThreadEdgeCases();
    TestThreadAvlAndCopy();
    TestMerge();
    TestMergeEmpty();
    TestMergeAvl();

    std::cout << "checks: " << checks << ", failed: " << failed << "\n";
    return failed ? 1 : 0;
}
