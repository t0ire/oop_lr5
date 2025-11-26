#include <iostream>
#include "memory_resource.hpp"
#include "forward_list.hpp"

int main() {
    std::cout << "Демонстрация работы ForwardList с FixedBlockMemoryResource\n\n";
    
    // Простейшая демонстрация
    FixedBlockMemoryResource resource(1024);
    ForwardList<int> list(&resource);
    
    // Добавляем несколько элементов
    list.push_front(3);
    list.push_front(2);
    list.push_front(1);
    
    // Выводим содержимое
    std::cout << "Содержимое списка: ";
    for (const auto& item : list) {
        std::cout << item << " ";
    }
    std::cout << "\n";
    
    std::cout << "Первый элемент: " << list.front() << "\n";
    
    // Удаляем первый элемент
    list.pop_front();
    std::cout << "После удаления первого элемента: " << list.front() << "\n";
    
    std::cout << "Программа завершена успешно!\n";
    
    return 0;
}