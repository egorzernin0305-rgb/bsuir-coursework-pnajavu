#pragma once
#include <cstddef>

// Собственный шаблонный контейнер: двусвязный список.
// Используется для журнала приказов.
// ВАЖНО: определения методов шаблона должны быть в этом же .h файле (ниже объявления)
// или в подключаемом из него .tpp файле - иначе линковщик их не найдёт.
template <class T>
class List {
private:
    struct Node {
        T value;     // хранимое значение
        Node* prev;  // предыдущий узел
        Node* next;  // следующий узел
    };
    Node* head_;     // первый узел
    Node* tail_;     // последний узел
    size_t size_;    // количество элементов

public:
    // Итератор для обхода списка (работает в for (auto& x : list)).
    class Iterator {
    private:
        Node* node_;  // текущий узел
        friend class List<T>;

    public:
        explicit Iterator(Node* node = nullptr);
        T& operator*() const;                  // значение текущего элемента
        T* operator->() const;                 // доступ к полям элемента
        Iterator& operator++();                // перейти к следующему элементу
        Iterator& operator--();                // перейти к предыдущему элементу
        bool operator==(const Iterator& other) const;
        bool operator!=(const Iterator& other) const;
    };

    List();                                    // пустой список
    List(const List& other);                   // глубокая копия
    List& operator=(const List& other);        // присваивание (копирование)
    ~List();                                   // освобождает все узлы

    void pushBack(const T& value);             // добавить в конец
    void pushFront(const T& value);            // добавить в начало
    void erase(Iterator pos);                  // удалить элемент, на который указывает pos
    void clear();                              // удалить все элементы
    size_t size() const;                       // количество элементов
    bool empty() const;                        // пуст ли список

    Iterator begin() const;                    // итератор на первый элемент
    Iterator end() const;                      // итератор "за последним" (nullptr)

    // Сортировка слиянием по компаратору comp(a, b) -> true, если a должен стоять раньше b.
    template <class Compare>
    void sort(Compare comp);
};


// ======================= Реализация методов шаблона =======================
#include <utility>

// ---------- Iterator ----------
template <class T>
List<T>::Iterator::Iterator(Node* node) : node_(node) {}

template <class T>
T& List<T>::Iterator::operator*() const { return node_->value; }

template <class T>
T* List<T>::Iterator::operator->() const { return &node_->value; }

template <class T>
typename List<T>::Iterator& List<T>::Iterator::operator++() {
    node_ = node_->next;
    return *this;
}

template <class T>
typename List<T>::Iterator& List<T>::Iterator::operator--() {
    node_ = node_->prev;
    return *this;
}

template <class T>
bool List<T>::Iterator::operator==(const Iterator& other) const { return node_ == other.node_; }

template <class T>
bool List<T>::Iterator::operator!=(const Iterator& other) const { return node_ != other.node_; }

// ---------- List ----------
template <class T>
List<T>::List() : head_(nullptr), tail_(nullptr), size_(0) {}

template <class T>
List<T>::List(const List& other) : head_(nullptr), tail_(nullptr), size_(0) {
    for (Node* n = other.head_; n != nullptr; n = n->next)
        pushBack(n->value);
}

template <class T>
List<T>& List<T>::operator=(const List& other) {
    if (this != &other) {
        List tmp(other);  // копия; если копирование упадёт - this не пострадает
        std::swap(head_, tmp.head_);
        std::swap(tail_, tmp.tail_);
        std::swap(size_, tmp.size_);
    }
    return *this;
}

template <class T>
List<T>::~List() { clear(); }

template <class T>
void List<T>::pushBack(const T& value) {
    Node* n = new Node{value, tail_, nullptr};
    if (tail_ != nullptr) tail_->next = n;
    else head_ = n;
    tail_ = n;
    ++size_;
}

template <class T>
void List<T>::pushFront(const T& value) {
    Node* n = new Node{value, nullptr, head_};
    if (head_ != nullptr) head_->prev = n;
    else tail_ = n;
    head_ = n;
    ++size_;
}

template <class T>
void List<T>::erase(Iterator pos) {
    Node* n = pos.node_;
    if (n == nullptr) return;
    if (n->prev != nullptr) n->prev->next = n->next;
    else head_ = n->next;
    if (n->next != nullptr) n->next->prev = n->prev;
    else tail_ = n->prev;
    delete n;
    --size_;
}

template <class T>
void List<T>::clear() {
    while (head_ != nullptr) {
        Node* next = head_->next;
        delete head_;
        head_ = next;
    }
    tail_ = nullptr;
    size_ = 0;
}

template <class T>
size_t List<T>::size() const { return size_; }

template <class T>
bool List<T>::empty() const { return size_ == 0; }

template <class T>
typename List<T>::Iterator List<T>::begin() const { return Iterator(head_); }

template <class T>
typename List<T>::Iterator List<T>::end() const { return Iterator(nullptr); }

// Сортировка слиянием: цепочка узлов делится пополам, половины сортируются
// рекурсивно и сливаются. Сортировка устойчивая (равные элементы не меняют порядок).
template <class T>
template <class Compare>
void List<T>::sort(Compare comp) {
    if (size_ < 2) return;

    // Локальный класс с вспомогательными функциями (имеет доступ к Node).
    struct Merger {
        static Node* merge(Node* a, Node* b, Compare& cmp) {
            Node* head = nullptr;
            Node* tail = nullptr;
            while (a != nullptr && b != nullptr) {
                Node* take;
                if (cmp(b->value, a->value)) { take = b; b = b->next; }
                else                         { take = a; a = a->next; }
                if (head == nullptr) head = take;
                else tail->next = take;
                tail = take;
            }
            Node* rest = (a != nullptr) ? a : b;
            if (head == nullptr) return rest;
            tail->next = rest;
            return head;
        }

        static Node* sortChain(Node* h, Compare& cmp) {
            if (h == nullptr || h->next == nullptr) return h;
            Node* slow = h;
            Node* fast = h->next;
            while (fast != nullptr && fast->next != nullptr) {
                slow = slow->next;
                fast = fast->next->next;
            }
            Node* second = slow->next;
            slow->next = nullptr;
            return merge(sortChain(h, cmp), sortChain(second, cmp), cmp);
        }
    };

    head_ = Merger::sortChain(head_, comp);

    // Восстанавливаем ссылки prev и указатель на хвост.
    Node* prev = nullptr;
    for (Node* n = head_; n != nullptr; n = n->next) {
        n->prev = prev;
        prev = n;
    }
    tail_ = prev;
}
