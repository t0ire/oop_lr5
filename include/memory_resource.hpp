#pragma once

#include <memory_resource>  
#include <cstddef>          
#include <vector>           

class FixedBlockMemoryResource : public std::pmr::memory_resource {
private:
    
    struct BlockInfo {
        void* ptr; //на нач блока 
        std::size_t size;   
        std::size_t alignment; 
        bool is_allocated;  //true - блок занят, false - свободен
        
        BlockInfo(void* p, std::size_t s, std::size_t a, bool alloc)
            : ptr(p), size(s), alignment(a), is_allocated(alloc) {}
    };

    std::vector<char> buffer_;         
    std::vector<BlockInfo> blocks_; //учет блоков
    std::size_t current_pos_;          

public:
    explicit FixedBlockMemoryResource(std::size_t buffer_size);

    ~FixedBlockMemoryResource();

private:
    //виртуальное выделение
    void* do_allocate(std::size_t bytes, std::size_t alignment) override;

    //виртуальное освобождение
    void do_deallocate(void* ptr, std::size_t bytes, std::size_t alignment) override;

    bool do_is_equal(const std::pmr::memory_resource& other) const noexcept override;

    FixedBlockMemoryResource(const FixedBlockMemoryResource&) = delete;
    FixedBlockMemoryResource& operator=(const FixedBlockMemoryResource&) = delete;
};