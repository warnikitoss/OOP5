// main.cpp (остается без изменений)
#include "laba.hpp"
#include <string>
#include <iostream>

struct Person {
    std::string person_name;
    int person_age;
    double person_salary;

    Person(std::string name, int age, double salary) : person_name(std::move(name)), person_age(age), person_salary(salary) {}
    
    Person(const Person&) = default;
    Person& operator=(const Person&) = default;
    
    friend std::ostream& operator<<(std::ostream& output_stream, const Person& person) {
        output_stream << "Person{name='" << person.person_name << "', age=" << person.person_age << ", salary=" << person.person_salary << "}";
        return output_stream;
    }
};

void test_integer_list() {
    std::cout << "=== Testing with integers ===\n";
    linked_list_memory_resource memory_resource(1024);
    
    forward_list<int> integer_list(&memory_resource);
    
    for (int counter = 0; counter < 5; ++counter) {
        integer_list.push_back(counter * 10);
    }
    
    std::cout << "List contents: ";
    for (auto iterator = integer_list.begin(); iterator != integer_list.end(); ++iterator) {
        std::cout << *iterator << " ";
    }
    std::cout << "\nSize: " << integer_list.size() << "\n\n";
    
    integer_list.clear_list();
}

void test_person_list() {
    std::cout << "=== Testing with Person objects ===\n";
    linked_list_memory_resource memory_resource(1024);
    
    forward_list<Person> person_list(&memory_resource);
    
    person_list.emplace_back("Alice", 30, 50000.0);
    person_list.emplace_back("Bob", 25, 45000.0);
    person_list.emplace_back("Charlie", 35, 60000.0);
    
    std::cout << "List contents:\n";
    for (const auto& person : person_list) {
        std::cout << "  " << person << "\n";
    }
    std::cout << "Size: " << person_list.size() << "\n\n";
    
    person_list.clear_list();
}

void test_memory_reuse() {
    std::cout << "=== Testing memory reuse ===\n";
    linked_list_memory_resource memory_resource(1024);
    
    forward_list<int> test_list(&memory_resource);
    
    for (int counter = 0; counter < 10; ++counter) {
        test_list.push_back(counter);
    }
    
    std::cout << "After filling: " << test_list.size() << " elements\n";
    
    for (int counter = 0; counter < 5; ++counter) {
        test_list.pop_front();
    }
    
    std::cout << "After popping 5 elements: " << test_list.size() << " elements\n";
    
    for (int counter = 100; counter < 105; ++counter) {
        test_list.push_back(counter);
    }
    
    std::cout << "After adding 5 more: " << test_list.size() << " elements\n";
    std::cout << "Final contents: ";
    for (const auto& value : test_list) {
        std::cout << value << " ";
    }
    std::cout << "\n";
    
    test_list.clear_list();
}

int main() {
    try {
        test_integer_list();
        test_person_list();
        test_memory_reuse();
        
        std::cout << "\nAll tests completed successfully!\n";
    } catch (const std::exception& exception) {
        std::cerr << "Error: " << exception.what() << std::endl;
        return 1;
    }
    
    return 0;
}