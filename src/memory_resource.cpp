#include <iostream>     
#include <stdexcept>    

#include "memory_resource.hpp"

FixedBlockMemoryResource::FixedBlockMemoryResource(std::size_t buffer_size)
    : buffer_(buffer_size),  
      current_pos_(0) {}      // начинаем с начала буфера


FixedBlockMemoryResource::~FixedBlockMemoryResource() {
    bool has_leaks = false;
    for (const auto& block : blocks_) {
        if (block.is_allocated) {
            has_leaks = true;
            std::cout << "есть утечка: блок по адресу " << block.ptr<<"\n";
        }
    }
    
    if (!has_leaks) {
        std::cout << "утечек нет\n";
    }
    
}

void* FixedBlockMemoryResource::do_allocate(std::size_t bytes, std::size_t alignment) {
    
    //ищем свободный блок
    for (auto& block : blocks_) {
        if (!block.is_allocated && block.size >= bytes && block.alignment >= alignment) {
            std::cout << "Переиспользуем свободный блок: " << block.ptr 
                      << " размером " << block.size << " байт\n";
            block.is_allocated = true;
            return block.ptr;
        }
    }
    
    //если нет, выделяем новый 
    std::size_t aligned_pos = current_pos_; //выравнивание
    if (alignment > 1) {
        std::size_t remainder = current_pos_ % alignment;
        if (remainder != 0) {
            aligned_pos += alignment - remainder;
        }
    }
    
    if (aligned_pos + bytes > buffer_.size()) {
        throw std::bad_alloc();  
    }
    
    void* allocated_ptr = static_cast<void*>(buffer_.data() + aligned_pos);
    
    blocks_.emplace_back(allocated_ptr, bytes, alignment, true);
    
    current_pos_ = aligned_pos + bytes;//тек позиция
    
    return allocated_ptr;
}

void FixedBlockMemoryResource::do_deallocate(void* ptr, std::size_t bytes, std::size_t alignment) {
    
    for (auto& block : blocks_) { //ищем блок
        if (block.ptr == ptr && block.is_allocated) {
            //помечаем блок как свободный 
            block.is_allocated = false;
            std::cout << "свободный: " << ptr << "\n";
            return;
        }
    }
    
    std::cout << "блока нет" << ptr << "\n";
}

bool FixedBlockMemoryResource::do_is_equal(const std::pmr::memory_resource& other) const noexcept {
    return this == &other;
}