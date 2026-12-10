#ifndef BINARY_SEARCH_TREE_H
#define BINARY_SEARCH_TREE_H

#include <stdexcept>
#include <algorithm>
#include <utility>
#include <sstream>
#include <string>

// Пустое значение: дерево без значений — это множество ключей.
struct Empty {};

inline std::ostream& operator<<(std::ostream& out, const Empty&) { return out; }
inline std::istream& operator>>(std::istream& in, Empty&) { return in; }

// Дерево поиска «ключ → значение».
// Порядок задаётся только ключами через operator< (требование к TKey).
// Значения дерево никогда не сравнивает, от TValue нужно только копирование.
// BinarySearchTree<int> (TValue = Empty) — множество чисел.
//
// Точки расширения для наследников:
//   CreateNode  — какой узел создать (AVL создаёт узел с высотой);
//   AfterChange — что сделать с узлом после вставки/удаления под ним (AVL балансирует).
template <class TKey, class TValue = Empty>
class BinarySearchTree{
protected:

    struct Node{
        TKey key;
        TValue value;
        Node* left;
        Node* right;
        Node* next;
        Node(const TKey& k, const TValue& v) : key(k), value(v), left(nullptr), right(nullptr), next(nullptr){}
        virtual ~Node() = default;   // наследник AvlNode удаляется через Node*
    };

    Node* root;
    int count;
    Node* head;//первый узел цепочки
    bool threaded;//актуальность цепочки

    virtual Node* CreateNode(const TKey& key, const TValue& value) const {
        return new Node(key, value);
    }

    virtual Node* AfterChange(Node* n) {
        return n;                    // в обычном BST ничего не делаем
    }

    Node* InsertNode(Node* node, const TKey& key, const TValue& value){
        if (!node){
            return CreateNode(key, value);
        }
        if (key < node->key){
            node->left = InsertNode(node->left, key, value);
        }
        else if (node->key < key){
            node->right = InsertNode(node->right, key, value);
        }
        else{
            throw std::invalid_argument("KeyAlreadyExists");
        }
        return AfterChange(node);
    }

    Node* RemoveNode(Node* node, const TKey& key){
        if (!node){
            throw std::invalid_argument("KeyNotFound");
        }
        if (key < node->key){
            node->left = RemoveNode(node->left, key);
        }
        else if (node->key < key){
            node->right = RemoveNode(node->right, key);
        }
        else{
            if (!node->left || !node->right){
                Node* temp = node->left ? node->left : node->right;
                delete node;
                return temp;
            }
            Node* next = MinNode(node->right);     // преемник
            node->key = next->key;
            node->value = next->value;
            node->right = RemoveNode(node->right, next->key);
        }
        return AfterChange(node);
    }

    Node* MinNode(Node* n) const{
        while (n->left){
            n = n->left;
        }
        return n;
    }

    Node* FindNode(const TKey& key) const{
        Node* cur = root;
        while (cur){
            if (key < cur->key){
                cur = cur->left;
            }
            else if (cur->key < key){
                cur = cur->right;
            }
            else{
                return cur;
            }
        }
        return nullptr;
    }

    // симметричный обход: левое → узел → правое, ключи по возрастанию
    template <typename F>
    void InOrder(Node* n, F& f) const {
        if (n) {
            InOrder(n->left, f);
            f(n->key, n->value);
            InOrder(n->right, f);
        }
    }

    void Clear(Node* n){
        if (n){
            Clear(n->left);
            Clear(n->right);
            delete n;
        }
    }

    // глубокая копия поддерева: новые узлы того же вида (CreateNode),
    // поэтому AVL-копия получит AvlNode
    Node* CloneNode(const Node* n) {
        if (!n){
            return nullptr;
        }
        Node* copy = CreateNode(n->key, n->value);
        copy->left = CloneNode(n->left);
        copy->right = CloneNode(n->right);
        return AfterChange(copy);   // в AVL пересчитает высоту (дерево уже сбалансировано)
    }

    template <typename TResult, typename F>
    TResult WhereInto(F& f) const {
        TResult result;
        ForEach([&](const TKey& key, const TValue& value) {
            if (f(key, value)){
                result.Add(key, value);
            }
        });
        return result;
    }

    template <typename TResult, typename F>
    TResult MapInto(F& f) const {
        TResult result;
        ForEach([&](const TKey& key, const TValue& value) {
            result.Add(key, f(value));
        });
        return result;
    }

    void SaveNode(const Node* n, std::ostream& out) const{
        if (n){
            out << n->key << " " << n->value << " ";
            SaveNode(n->left, out);
            SaveNode(n->right, out);
        }
    }

    int CountNodes(const Node* n) const{
        if (!n){
            return 0;
        }
        return 1 + CountNodes(n->left) + CountNodes(n->right);
    }

    template <typename TResult>
    TResult SubtreeInto(const TKey& key) const{
        Node* n = FindNode(key);
        if (!n){
            throw std::invalid_argument("KeyNotFound");
        }
        TResult result;
        result.root = result.CloneNode(n);   // у result: узлы его вида (AVL -> AvlNode)
        result.count = CountNodes(result.root);
        return result;
    }

    // слияние: копия себя + ключи other, которых у нас нет.
    // При совпадении ключа остаётся СВОЁ значение (other его не перезаписывает).
    template <typename TResult>
    TResult MergeInto(const BinarySearchTree& other) const {
        TResult result;
        result.root = result.CloneNode(root);   // копия из узлов вида TResult
        result.count = count;
        other.ForEach([&](const TKey& key, const TValue& value) {
            if (!result.Contains(key)) {
                result.Add(key, value);
            }
        });
        return result;
    }

    bool SameShape(const Node* a, const Node* b) const{
        if (!a && !b) return true;
        if (!a || !b) return false;
        if ((a->key < b->key) || (b->key < a->key)) return false;
        return SameShape(a->left, b->left) && SameShape(a->right, b->right);
    }

    template <typename F>
    void Traverse(const Node* n, const std::string& order, F& f) const{
        if (!n){
            return;
        }
        for (char c : order){
            if (c == 'N'){
                f(n->key, n->value);
            }
            else if (c == 'L'){
                Traverse(n->left, order, f);
            }
            else if (c == 'R'){
                Traverse(n->right, order, f);
            }
        }
    }

    static void CheckOrder(const std::string& order){
        if ((order.size() != 3) || (order.find('N') == std::string::npos) || (order.find('L') == std::string::npos) || (order.find('R') == std::string::npos)){
            throw std::invalid_argument("BadOrder");
        }
    }

    template <typename F>
    void TraverseNodes(Node* n, const std::string& order, F& f){
        if (!n){
            return;
        }
        for (char c : order){
            if (c == 'N'){
                f(n);
            }
            else if (c == 'L'){
                TraverseNodes(n->left, order, f);
            }
            else if (c == 'R'){
                TraverseNodes(n->right, order, f);
            }
        }
    }

public:
    BinarySearchTree() : root(nullptr), count(0), head(nullptr), threaded(false){}
    virtual ~BinarySearchTree(){ Clear(root); }

    // копирование: своё дерево из новых узлов
    // (в конструкторе виртуальные функции вызываются из BST,
    //  поэтому наследник копирует сам — см. AVLTree)
    BinarySearchTree(const BinarySearchTree& other) : root(nullptr), count(other.count), head(nullptr), threaded(false){
        root = CloneNode(other.root);
    }

    // перемещение: забираем узлы, у other оставляем пустое дерево
    BinarySearchTree(BinarySearchTree&& other) noexcept : root(other.root), count(other.count), head(other.head), threaded(other.threaded){
        other.root = nullptr;
        other.count = 0;
        other.head = nullptr;
        other.threaded = false;
    }

    // copy-and-swap: other уже копия (или перемещён), просто меняемся
    BinarySearchTree& operator=(BinarySearchTree other){
        std::swap(root, other.root);
        std::swap(count, other.count);
        std::swap(head, other.head);
        std::swap(threaded, other.threaded);
        return *this;
    }

    // для множества значение можно не передавать
    void Add(const TKey& key, const TValue& value = TValue()){
        root = InsertNode(root, key, value);
        count++;
        threaded = false;
    }

    void Remove(const TKey& key){
        root = RemoveNode(root, key);
        count--;
        threaded = false;
    }

    // указатель на значение по ключу или nullptr
    const TValue* Find(const TKey& key) const{
        Node* n = FindNode(key);
        return n ? &n->value : nullptr;
    }

    bool Contains(const TKey& key) const{
        return FindNode(key) != nullptr;
    }

    // обход по возрастанию ключей: f(key, value)
    template <typename F>
    void ForEach(F&& f) const{
        InOrder(root, f);
    }

    // обход по возрастанию, только ключи: f(key) — удобно для множества
    template <typename F>
    void ForEachKey(F&& f) const{
        auto onlyKey = [&f](const TKey& key, const TValue&) { f(key); };
        InOrder(root, onlyKey);
    }

    int GetCount() const{
        return count;
    }

    template <typename F>
    BinarySearchTree Where(F&& f) const {
        return WhereInto<BinarySearchTree>(f);
    }

    template <typename F>
    BinarySearchTree Map(F&& f) const{
        return MapInto<BinarySearchTree>(f);
    }

    template <typename F, typename T>
    T Reduce(F&& f, T start) const{
        T acc = start;
        ForEach([&](const TKey& key, const TValue& value){
            acc = f(key, value, acc);
        });
        return acc;
    }

    std::string SaveToString() const{
        std::ostringstream out;
        SaveNode(root, out);
        return out.str();
    }

    void LoadFromString(const std::string& s){
        if (count != 0){
            throw std::invalid_argument("TreeNotEmpty");
        }
        std::istringstream in(s);
        TKey key;
        TValue value;
        while (in >> key){
            if (!(in >> value)){
                throw std::invalid_argument("ValueMissing");
            }
            Add(key, value);
        }
        if (!in.eof()) throw std::invalid_argument("BadFormat");
    }

    BinarySearchTree ExtractSubtree(const TKey& key) const{
        return SubtreeInto<BinarySearchTree>(key);
    }

    BinarySearchTree Merge(const BinarySearchTree& other) const {
        return MergeInto<BinarySearchTree>(other);
    }

    bool ContainsSubtree(const BinarySearchTree& other) const{
        if (!other.root) return true;
        Node* n = FindNode(other.root->key);
        if (!n) return false;
        return SameShape(n, other.root);
    }

    template <typename F>
    void ForEachInOrder(const std::string& order, F&& f) const{
        CheckOrder(order);
        Traverse(root, order, f);
    }

    void Thread(const std::string& order) {
        CheckOrder(order);
        Node* prev = nullptr;
        head = nullptr;

        auto link = [&](Node* n) {
            if (!prev){
                head = n;
            }
            else{
                prev->next = n;
            }
            prev = n;
        };
        TraverseNodes(root, order, link);

        if (prev) prev->next = nullptr;
        threaded = true;
    }

    // актуальна ли прошивка (сбрасывается при Add/Remove)
    bool IsThreaded() const {
        return threaded;
    }

    // перебор по прошивке: без рекурсии, шаг O(1)
    template <typename F>
    void ForEachThreaded(F&& f) const {
        if (!threaded) {
            throw std::logic_error("NotThreaded");
        }
        for (const Node* n = head; n; n = n->next) {
            f(n->key, n->value);
        }
    }
};

#endif
