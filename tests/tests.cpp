#include <gtest/gtest.h>
#include "laba.hpp"
#include <string>
#include <vector>

// Определяем структуру Person для тестов
struct Person {
    std::string person_name;
    int person_age;
    double person_salary;

    Person(std::string name, int age, double salary) : person_name(std::move(name)), person_age(age), person_salary(salary) {}
    
    Person(const Person&) = default;
    Person& operator=(const Person&) = default;
};

TEST(MemoryResourceTest, BasicAllocation) {
    linked_list_memory_resource resource(1024);
    
    void* ptr = resource.allocate(100, 1);
    ASSERT_NE(ptr, nullptr);
    
    resource.deallocate(ptr, 100, 1);
}

TEST(MemoryResourceTest, MultipleAllocations) {
    linked_list_memory_resource resource(1024);
    
    void* ptr1 = resource.allocate(50, 1);
    void* ptr2 = resource.allocate(100, 1);
    void* ptr3 = resource.allocate(200, 1);
    
    ASSERT_NE(ptr1, nullptr);
    ASSERT_NE(ptr2, nullptr);
    ASSERT_NE(ptr3, nullptr);
    
    resource.deallocate(ptr1, 50, 1);
    resource.deallocate(ptr2, 100, 1);
    resource.deallocate(ptr3, 200, 1);
}

TEST(MemoryResourceTest, MemoryReuse) {
    linked_list_memory_resource resource(1024);
    
    void* ptr1 = resource.allocate(100, 1);
    resource.deallocate(ptr1, 100, 1);
    
    void* ptr2 = resource.allocate(100, 1);
    ASSERT_EQ(ptr1, ptr2);
    
    resource.deallocate(ptr2, 100, 1);
}

TEST(MemoryResourceTest, Alignment) {
    linked_list_memory_resource resource(1024);
    
    void* ptr = resource.allocate(100, 16);
    ASSERT_NE(ptr, nullptr);
    ASSERT_EQ(reinterpret_cast<uintptr_t>(ptr) % 16, 0);
    
    resource.deallocate(ptr, 100, 16);
}

TEST(MemoryResourceTest, OutOfMemory) {
    linked_list_memory_resource resource(100);
    
    void* ptr1 = resource.allocate(50, 1);
    ASSERT_NE(ptr1, nullptr);
    
    // Исправлено: явно игнорируем возвращаемое значение
    EXPECT_THROW({
        (void)resource.allocate(60, 1);
    }, std::bad_alloc);
    
    resource.deallocate(ptr1, 50, 1);
}

TEST(ForwardListTest, BasicIntOperations) {
    linked_list_memory_resource resource(1024);
    forward_list<int> list(&resource);
    
    EXPECT_TRUE(list.is_empty());
    EXPECT_EQ(list.size(), 0);
    
    list.push_back(1);
    list.push_back(2);
    list.push_back(3);
    
    EXPECT_FALSE(list.is_empty());
    EXPECT_EQ(list.size(), 3);
}

TEST(ForwardListTest, IntIteration) {
    linked_list_memory_resource resource(1024);
    forward_list<int> list(&resource);
    
    list.push_back(10);
    list.push_back(20);
    list.push_back(30);
    
    std::vector<int> values;
    for (auto it = list.begin(); it != list.end(); ++it) {
        values.push_back(*it);
    }
    
    ASSERT_EQ(values.size(), 3);
    EXPECT_EQ(values[0], 10);
    EXPECT_EQ(values[1], 20);
    EXPECT_EQ(values[2], 30);
}

TEST(ForwardListTest, IntRangeBasedFor) {
    linked_list_memory_resource resource(1024);
    forward_list<int> list(&resource);
    
    list.push_back(1);
    list.push_back(2);
    list.push_back(3);
    
    int sum = 0;
    for (const auto& value : list) {
        sum += value;
    }
    
    EXPECT_EQ(sum, 6);
}

TEST(ForwardListTest, PopFrontInt) {
    linked_list_memory_resource resource(1024);
    forward_list<int> list(&resource);
    
    list.push_back(1);
    list.push_back(2);
    list.push_back(3);
    
    list.pop_front();
    EXPECT_EQ(list.size(), 2);
    EXPECT_EQ(*list.begin(), 2);
    
    list.pop_front();
    EXPECT_EQ(list.size(), 1);
    EXPECT_EQ(*list.begin(), 3);
    
    list.pop_front();
    EXPECT_TRUE(list.is_empty());
}

TEST(ForwardListTest, ClearIntList) {
    linked_list_memory_resource resource(1024);
    forward_list<int> list(&resource);
    
    for (int i = 0; i < 10; ++i) {
        list.push_back(i);
    }
    
    EXPECT_EQ(list.size(), 10);
    list.clear_list();
    EXPECT_TRUE(list.is_empty());
    EXPECT_EQ(list.size(), 0);
}

TEST(ForwardListTest, PersonOperations) {
    linked_list_memory_resource resource(1024);
    forward_list<Person> list(&resource);
    
    list.emplace_back("Alice", 25, 50000.0);
    list.emplace_back("Bob", 30, 60000.0);
    
    EXPECT_EQ(list.size(), 2);
    
    auto it = list.begin();
    EXPECT_EQ(it->person_name, "Alice");
    EXPECT_EQ(it->person_age, 25);
    EXPECT_EQ(it->person_salary, 50000.0);
    
    ++it;
    EXPECT_EQ(it->person_name, "Bob");
    EXPECT_EQ(it->person_age, 30);
    EXPECT_EQ(it->person_salary, 60000.0);
}

TEST(ForwardListTest, PersonMovePushBack) {
    linked_list_memory_resource resource(1024);
    forward_list<std::string> list(&resource);
    
    std::string name = "TestName";
    list.push_back(std::move(name));
    
    EXPECT_TRUE(name.empty());
    EXPECT_EQ(*list.begin(), "TestName");
}

TEST(ForwardListTest, ConstIterators) {
    linked_list_memory_resource resource(1024);
    forward_list<int> list(&resource);
    
    list.push_back(1);
    list.push_back(2);
    list.push_back(3);
    
    const forward_list<int>& const_list = list;
    
    int sum = 0;
    for (auto it = const_list.begin(); it != const_list.end(); ++it) {
        sum += *it;
    }
    EXPECT_EQ(sum, 6);
    
    sum = 0;
    for (auto it = const_list.cbegin(); it != const_list.cend(); ++it) {
        sum += *it;
    }
    EXPECT_EQ(sum, 6);
}

TEST(IntegrationTest, MemoryReuseInList) {
    linked_list_memory_resource resource(1024);
    
    {
        forward_list<int> list(&resource);
        
        for (int i = 0; i < 100; ++i) {
            list.push_back(i);
        }
        
        for (int i = 0; i < 50; ++i) {
            list.pop_front();
        }
        
        for (int i = 100; i < 150; ++i) {
            list.push_back(i);
        }
        
        EXPECT_EQ(list.size(), 100);
    }
    
}

TEST(ForwardListTest, ExceptionSafety) {
    linked_list_memory_resource resource(100);
    
    forward_list<int> list(&resource);
    
    EXPECT_THROW({
        for (int i = 0; i < 1000; ++i) {
            list.push_back(i);
        }
    }, std::bad_alloc);
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}