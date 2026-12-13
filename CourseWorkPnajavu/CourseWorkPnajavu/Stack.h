#pragma once
#include <iostream>
#include <stdexcept>


template <typename T>
class Stack
{
private:
    struct Node
    {
        T data;
        Node* next;
        Node(Node* n) : data(), next(n) {} // объект создаётся конструктором по умолчанию
    };

    Node* head_;                                    // вершина стека
    unsigned size_;                                 // количество элементов

    Node* nodeAt(unsigned pos) const                // узел по позиции (1 = вершина)
    {
        if (pos < 1 || pos > size_)
            throw std::out_of_range("Stack: invalid position");
        Node* cur = head_;
        for (unsigned i = 1; i < pos; ++i)
            cur = cur->next;
        return cur;
    }

public:
    Stack() : head_(nullptr), size_(0) {}
    ~Stack() { clear(); }

    Stack(const Stack&) = delete;                   // копировать стек не нужно
    Stack& operator=(const Stack&) = delete;

    unsigned size() const { return size_; }
    bool empty() const { return size_ == 0; }

    // Добавление элемента: создаёт новый элемент на вершине и возвращает ссылку на него
    // (дальше его можно заполнить, например cin >> stack.emplace()).
    T& emplace()
    {
        head_ = new Node(head_);
        ++size_;
        return head_->data;
    }

    // Добавление готового значения (только для типов, которые можно копировать, например int)
    void push(const T& value)
    {
        emplace() = value;
    }

    // Удаление элемента с позиции pos (1 = вершина)
    void remove(unsigned pos)
    {
        if (pos < 1 || pos > size_)
            throw std::out_of_range("Stack::remove: invalid position");

        Node* del;
        if (pos == 1)
        {
            del = head_;
            head_ = head_->next;
        }
        else
        {
            Node* prev = nodeAt(pos - 1);
            del = prev->next;
            prev->next = del->next;
        }
        delete del;
        --size_;
    }

    // Доступ к элементу по позиции (с проверкой)
    T& at(unsigned pos) { return nodeAt(pos)->data; }
    const T& at(unsigned pos) const { return nodeAt(pos)->data; }

    // Поиск: позиция первого элемента (начиная с from), для которого pred(элемент) == true.
    // Возвращает 0, если не найден. Для поиска следующего: find(pred, найденная_позиция + 1).
    template <typename Pred>
    unsigned find(Pred pred, unsigned from = 1) const
    {
        unsigned pos = 1;
        for (Node* cur = head_; cur != nullptr; cur = cur->next, ++pos)
            if (pos >= from && pred(cur->data))
                return pos;
        return 0;
    }

    // Обход: f(элемент) для каждого, от вершины к дну
    template <typename F>
    void forEach(F f)
    {
        for (Node* cur = head_; cur != nullptr; cur = cur->next)
            f(cur->data);
    }

    // Вывод стека на экран (для элемента используется его operator<<)
    void print(std::ostream& out = std::cout) const
    {
        if (empty())
        {
            out << "stack is empty" << std::endl;
            return;
        }
        unsigned pos = 1;
        for (Node* cur = head_; cur != nullptr; cur = cur->next, ++pos)
            out << pos << ") " << cur->data << std::endl;
    }

    // Очистка стека
    void clear()
    {
        while (head_ != nullptr)
        {
            Node* next = head_->next;
            delete head_;
            head_ = next;
        }
        size_ = 0;
    }
};
