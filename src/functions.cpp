#include "laba.hpp"
#include <memory>
#include <algorithm>
#include <stdexcept>

linked_list_memory_resource::linked_list_memory_resource(size_t size) : total_memory_size(size) {
    main_memory_block = ::operator new(size);
    free_blocks.push_back({main_memory_block, size});
}

linked_list_memory_resource::~linked_list_memory_resource() {
    ::operator delete(main_memory_block);
}

void* linked_list_memory_resource::do_allocate(size_t bytes, size_t alignment) {
    for (auto it = free_blocks.begin(); it != free_blocks.end(); ++it) {
        void* block_ptr = it->pointer;
        size_t block_size = it->block_size;
        
        void* allocated_pointer = std::align(alignment, bytes, block_ptr, block_size);
        if (allocated_pointer != nullptr) {
            size_t used_space = static_cast<char*>(allocated_pointer) - static_cast<char*>(it->pointer);
            size_t remaining_size = it->block_size - used_space - bytes;
            
            free_blocks.erase(it);
            
            if (remaining_size > sizeof(void*)) {
                free_blocks.push_back({static_cast<char*>(allocated_pointer) + bytes, remaining_size});
            }
            
            return allocated_pointer;
        }
    }
    
    throw std::bad_alloc();
}

void linked_list_memory_resource::do_deallocate(void* pointer, size_t bytes, size_t alignment) {
    (void)alignment;
    
    free_blocks.push_back({pointer, bytes});
    
    std::sort(free_blocks.begin(), free_blocks.end(), [](const memory_block& a, const memory_block& b) {
        return a.pointer < b.pointer;
    });
    
    for (size_t i = 0; i + 1 < free_blocks.size(); ) {
        char* current_end = static_cast<char*>(free_blocks[i].pointer) + free_blocks[i].block_size;
        
        if (current_end == free_blocks[i + 1].pointer) {
            free_blocks[i].block_size += free_blocks[i + 1].block_size;
            free_blocks.erase(free_blocks.begin() + i + 1);
        } else {
            ++i;
        }
    }
}

bool linked_list_memory_resource::do_is_equal(const memory_resource& other) const noexcept {
    return this == &other;
}