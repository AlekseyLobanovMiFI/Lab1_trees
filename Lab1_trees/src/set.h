#ifndef SET_H
#define SET_H

#include <string>
#include <sstream>
#include "avlTree.h"

// Множество на сбалансированном дереве поиска.
// Элементы хранятся как ключи AVL-дерева (значений нет — Empty),
// поэтому все элементы различны и упорядочены, операции O(log n).
template <class T>
class Set : public AVLTree<T> {
public:
    // повторное добавление — не ошибка: {1, 2} + 2 = {1, 2}
    void Add(const T& x) {
        if (this->Contains(x)){
            return;
        }
        AVLTree<T>::Add(x);
    }

    Set Intersection(const Set& other) const{
        Set result;
        auto addIfInOther = [&](const T& x, const Empty&) {
            if (other.Contains(x)){
                result.Add(x);
            }
        };
        this->ForEach(addIfInOther);
        return result;
    }

    Set Difference(const Set& other) const{
        Set result;
        auto addIfNotInOther = [&](const T& x, const Empty&) {
            if (!other.Contains(x)){
                result.Add(x);
            }
        };
        this->ForEach(addIfNotInOther);
        return result;
    }

    Set Union(const Set& other) const{
        Set result = *this;
        auto addToResult = [&](const T& x, const Empty&) {
            result.Add(x);
        };
        other.ForEach(addToResult);
        return result;
    }

    bool IsSubsetOf(const Set& other) const{
        if (this->GetCount() > other.GetCount()){
            return false;
        }
        bool ans = true;
        auto checkInOther = [&](const T& x, const Empty&){
            if (!other.Contains(x)){
                ans = false;
            }
        };
        this->ForEach(checkInOther);
        return ans;
    }

    bool Equals(const Set& other) const{
        return this->GetCount() == other.GetCount() && IsSubsetOf(other);   // размеры равны и A ⊆ B => A = B
    }

    std::string ToString() const{
        std::ostringstream out;
        bool first = true;
        out << "{";
        auto writeElem = [&](const T& x, const Empty&) {
            if (!first){
                out << ", ";           // запятая ПЕРЕД элементом, кроме первого
            }
            out << x;
            first = false;
        };
        this->ForEach(writeElem);
        out << "}";
        return out.str();
    }

    // Чтение множества из строки вида "{1, 2, 3}".
    // Порядок и повторы в строке не важны: "{3, 1, 1}" -> {1, 3}.
    void FromString(const std::string& s) {
        if (this->GetCount() != 0) {
            throw std::invalid_argument("SetNotEmpty");
        }

        std::istringstream in(s);
        char c;

        // открывающая скобка
        if (!(in >> c) || c != '{') {
            throw std::invalid_argument("BadFormat");
        }

        // пустое множество "{}"
        if (!(in >> c)) {
            throw std::invalid_argument("BadFormat");     // строка оборвалась после {
        }
        if (c == '}') {
            if (in >> c) throw std::invalid_argument("BadFormat");   // мусор после }
            return;
        }
        in.putback(c);                                   // это начало элемента — вернуть

        // элементы через запятую до }
        while (true) {
            T x;
            if (!(in >> x)) {
                throw std::invalid_argument("BadFormat");  // ожидали элемент
            }
            Add(x);

            if (!(in >> c)) {
                throw std::invalid_argument("BadFormat");  // нет ни запятой, ни }
            }
            if (c == '}') break;
            if (c != ',') {
                throw std::invalid_argument("BadFormat");  // неожиданный символ
            }
        }

        // после } ничего, кроме пробелов
        if (in >> c) {
            throw std::invalid_argument("BadFormat");
        }
    }

    // ---------- операторы: запись в духе математики ----------
    bool operator==(const Set& other) const { return Equals(other); }
    bool operator!=(const Set& other) const { return !Equals(other); }
    Set operator+(const Set& other) const { return Union(other); }
    Set operator*(const Set& other) const { return Intersection(other); }
    Set operator-(const Set& other) const { return Difference(other); }
};

template <class T>
std::ostream& operator<<(std::ostream& out, const Set<T>& s) {
    return out << s.ToString();
}

#endif
