#pragma once
#include <memory_resource>
#include <vector>
#include <cstddef>

class linked_list_memory_resource : public std::pmr::memory_resource {
private:
    struct memory_block {
        void* pointer;
        size_t block_size;
    };

    std::vector<memory_block> free_blocks;
    const size_t total_memory_size;
    void* main_memory_block;

public:
    explicit linked_list_memory_resource(size_t size);
    ~linked_list_memory_resource() override;

    linked_list_memory_resource(const linked_list_memory_resource&) = delete;
    linked_list_memory_resource& operator=(const linked_list_memory_resource&) = delete;
    linked_list_memory_resource(linked_list_memory_resource&&) = delete;
    linked_list_memory_resource& operator=(linked_list_memory_resource&&) = delete;

protected:
    void* do_allocate(size_t bytes, size_t alignment) override;
    void do_deallocate(void* pointer, size_t bytes, size_t alignment) override;
    bool do_is_equal(const memory_resource& other) const noexcept override;
};

template<typename T>
class forward_list {
private:
    struct list_node {
        T node_data;
        list_node* next_node;
        
        template<typename... Args>
        list_node(Args&&... args) : node_data(std::forward<Args>(args)...), next_node(nullptr) {}
    };

    using allocator_type = std::pmr::polymorphic_allocator<list_node>;
    allocator_type node_allocator;
    list_node* list_head;
    list_node* list_tail;
    size_t current_size;

public:
    using value_type = T;

    explicit forward_list(std::pmr::memory_resource* memory_resource = std::pmr::get_default_resource())
        : node_allocator(memory_resource), list_head(nullptr), list_tail(nullptr), current_size(0) {}

    ~forward_list() {
        clear_list();
    }

    class iterator {
    private:
        list_node* current_node;

    public:
        using iterator_category = std::forward_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = T*;
        using reference = T&;

        explicit iterator(list_node* node = nullptr) : current_node(node) {}

        reference operator*() const {
            return current_node->node_data;
        }

        pointer operator->() const {
            return &current_node->node_data;
        }

        iterator& operator++() {
            if (current_node) {
                current_node = current_node->next_node;
            }
            return *this;
        }

        iterator operator++(int) {
            iterator temporary_iterator = *this;
            ++(*this);
            return temporary_iterator;
        }

        bool operator==(const iterator& other_iterator) const {
            return current_node == other_iterator.current_node;
        }

        bool operator!=(const iterator& other_iterator) const {
            return current_node != other_iterator.current_node;
        }
    };

    class const_iterator {
    private:
        const list_node* current_node;

    public:
        using iterator_category = std::forward_iterator_tag;
        using value_type = const T;
        using difference_type = std::ptrdiff_t;
        using pointer = const T*;
        using reference = const T&;

        explicit const_iterator(const list_node* node = nullptr) : current_node(node) {}

        reference operator*() const {
            return current_node->node_data;
        }

        pointer operator->() const {
            return &current_node->node_data;
        }

        const_iterator& operator++() {
            if (current_node) {
                current_node = current_node->next_node;
            }
            return *this;
        }

        const_iterator operator++(int) {
            const_iterator temporary_iterator = *this;
            ++(*this);
            return temporary_iterator;
        }

        bool operator==(const const_iterator& other_iterator) const {
            return current_node == other_iterator.current_node;
        }

        bool operator!=(const const_iterator& other_iterator) const {
            // ИСПРАВЛЕНО: было current_iterator, стало current_node
            return current_node != other_iterator.current_node;
        }
    };

    iterator begin() {
        return iterator(list_head);
    }

    iterator end() {
        return iterator(nullptr);
    }
    
    const_iterator begin() const {
        return const_iterator(list_head);
    }
    
    const_iterator end() const {
        return const_iterator(nullptr);
    }
    
    const_iterator cbegin() const {
        return const_iterator(list_head);
    }
    
    const_iterator cend() const {
        return const_iterator(nullptr);
    }

    void push_back(const T& value) {
        list_node* new_node = node_allocator.allocate(1);
        try {
            node_allocator.construct(new_node, value);
        } catch (...) {
            node_allocator.deallocate(new_node, 1);
            throw;
        }

        if (list_head == nullptr) {
            list_head = new_node;
            list_tail = new_node;
        } else {
            list_tail->next_node = new_node;
            list_tail = new_node;
        }
        current_size = current_size + 1;
    }

    void push_back(T&& value) {
        list_node* new_node = node_allocator.allocate(1);
        try {
            node_allocator.construct(new_node, std::move(value));
        } catch (...) {
            node_allocator.deallocate(new_node, 1);
            throw;
        }

        if (list_head == nullptr) {
            list_head = new_node;
            list_tail = new_node;
        } else {
            list_tail->next_node = new_node;
            list_tail = new_node;
        }
        current_size = current_size + 1;
    }

    template<typename... Args>
    void emplace_back(Args&&... args) {
        list_node* new_node = node_allocator.allocate(1);
        try {
            node_allocator.construct(new_node, std::forward<Args>(args)...);
        } catch (...) {
            node_allocator.deallocate(new_node, 1);
            throw;
        }

        if (list_head == nullptr) {
            list_head = new_node;
            list_tail = new_node;
        } else {
            list_tail->next_node = new_node;
            list_tail = new_node;
        }
        current_size = current_size + 1;
    }

    void pop_front() {
        if (list_head == nullptr) {
            return;
        }
        
        list_node* node_to_delete = list_head;
        list_head = list_head->next_node;
        if (list_head == nullptr) {
            list_tail = nullptr;
        }
        
        node_allocator.destroy(node_to_delete);
        node_allocator.deallocate(node_to_delete, 1);
        current_size = current_size - 1;
    }

    void clear_list() {
        while (list_head != nullptr) {
            pop_front();
        }
    }

    bool is_empty() const {
        return list_head == nullptr;
    }

    size_t size() const {
        return current_size;
    }

    forward_list(const forward_list&) = delete;
    forward_list& operator=(const forward_list&) = delete;
    forward_list(forward_list&&) = delete;
    forward_list& operator=(forward_list&&) = delete;
};