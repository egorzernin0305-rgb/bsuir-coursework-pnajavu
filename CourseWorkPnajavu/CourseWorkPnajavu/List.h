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
