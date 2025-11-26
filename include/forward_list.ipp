#include <memory_resource>
#include <memory>
#include <utility>

template<typename T>
ForwardList<T>::ForwardList(std::pmr::memory_resource* resource) 
    : allocator_(resource) {}

template<typename T>
ForwardList<T>::ForwardList(ForwardList&& other) noexcept 
    : head_(other.head_), allocator_(std::move(other.allocator_)) {
    other.head_ = nullptr;
}

template<typename T>
ForwardList<T>& ForwardList<T>::operator=(ForwardList&& other) noexcept {
    if (this != &other) {
        clear();
        head_ = other.head_;
        allocator_ = std::move(other.allocator_);
        other.head_ = nullptr;
    }
    return *this;
}

template<typename T>
ForwardList<T>::~ForwardList() {
    clear();
}

template<typename T>
ForwardList<T>::Iterator::Iterator(Node* node) : current_(node) {}

template<typename T>
typename ForwardList<T>::Iterator::reference 
ForwardList<T>::Iterator::operator*() const { 
    return current_->data; 
}

template<typename T>
typename ForwardList<T>::Iterator::pointer 
ForwardList<T>::Iterator::operator->() const { 
    return &current_->data; 
}

template<typename T>
typename ForwardList<T>::Iterator& 
ForwardList<T>::Iterator::operator++() {
    current_ = current_->next;
    return *this;
}

template<typename T>
typename ForwardList<T>::Iterator 
ForwardList<T>::Iterator::operator++(int) {
    Iterator temp = *this;
    ++(*this);
    return temp;
}

template<typename T>
bool ForwardList<T>::Iterator::operator==(const Iterator& other) const { 
    return current_ == other.current_; 
}

template<typename T>
bool ForwardList<T>::Iterator::operator!=(const Iterator& other) const { 
    return current_ != other.current_; 
}

template<typename T>
typename ForwardList<T>::Iterator ForwardList<T>::begin() { 
    return Iterator(head_); 
}

template<typename T>
typename ForwardList<T>::Iterator ForwardList<T>::end() { 
    return Iterator(nullptr); 
}

template<typename T>
template<typename... Args>
void ForwardList<T>::emplace_front(Args&&... args) {
    using traits = std::allocator_traits<std::pmr::polymorphic_allocator<Node>>;
    
    Node* new_node = traits::allocate(allocator_, 1);
    try {
        ::new (static_cast<void*>(new_node)) Node(head_, std::forward<Args>(args)...);
    } catch (...) {
        traits::deallocate(allocator_, new_node, 1);
        throw;
    }
    head_ = new_node;
}

template<typename T>
void ForwardList<T>::push_front(const T& value) {
    emplace_front(value);
}

template<typename T>
void ForwardList<T>::push_front(T&& value) {
    emplace_front(std::move(value));
}

template<typename T>
void ForwardList<T>::pop_front() {
    if (head_) {
        Node* temp = head_;
        head_ = head_->next;
        
        using traits = std::allocator_traits<std::pmr::polymorphic_allocator<Node>>;
        traits::destroy(allocator_, temp);
        traits::deallocate(allocator_, temp, 1);
    }
}

template<typename T>
bool ForwardList<T>::empty() const {
    return head_ == nullptr;
}

template<typename T>
void ForwardList<T>::clear() {
    while (!empty()) {
        pop_front();
    }
}

template<typename T>
T& ForwardList<T>::front() {
    return head_->data;
}

template<typename T>
const T& ForwardList<T>::front() const {
    return head_->data;
}