#pragma once

#include <memory_resource>
#include <iterator>

template<typename T>
class ForwardList {
private:
    struct Node {
        T data;
        Node* next;
        
        //простой конструктор для одного значения
        template<typename U>
        Node(U&& value, Node* n = nullptr) 
            : data(std::forward<U>(value)), next(n) {}
        
        //конструктор для создания на месте (для emplace)
        template<typename... Args>
        Node(Node* n, Args&&... args) 
            : data(std::forward<Args>(args)...), next(n) {}
    };

    Node* head_ = nullptr;
    std::pmr::polymorphic_allocator<Node> allocator_;

public:
    using value_type = T;

    explicit ForwardList(std::pmr::memory_resource* resource = nullptr);
    
    ForwardList(const ForwardList& other) = delete;
    ForwardList& operator=(const ForwardList& other) = delete;
    
    ForwardList(ForwardList&& other) noexcept;
    ForwardList& operator=(ForwardList&& other) noexcept;
    
    ~ForwardList();

    class Iterator {
    private:
        Node* current_;
    
    public:
        using iterator_category = std::forward_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = T*;
        using reference = T&;
    
        explicit Iterator(Node* node = nullptr);
    
        reference operator*() const;
        pointer operator->() const;
    
        Iterator& operator++();
        Iterator operator++(int);
    
        bool operator==(const Iterator& other) const;
        bool operator!=(const Iterator& other) const;
    };

    Iterator begin();
    Iterator end();

    template<typename... Args>
    void emplace_front(Args&&... args);

    void push_front(const T& value);
    void push_front(T&& value);
    void pop_front();
    bool empty() const;
    void clear();
    T& front();
    const T& front() const;
};

#include "forward_list.ipp"