#include <gtest/gtest.h>

#include <vector>
#include <string>
#include <type_traits>

#include "memory_resource.hpp"
#include "forward_list.hpp"

// Сложная структура для тестирования
struct ComplexType {
    int id;
    double value;
    std::string name;
    
    ComplexType(int i = 0, double v = 0.0, const std::string& n = "") 
        : id(i), value(v), name(n) {}
    
    bool operator==(const ComplexType& other) const {
        return id == other.id && value == other.value && name == other.name;
    }
    
    friend std::ostream& operator<<(std::ostream& os, const ComplexType& obj) {
        os << "ComplexType{id=" << obj.id << ", value=" << obj.value 
           << ", name=\"" << obj.name << "\"}";
        return os;
    }
};

// Еще одна тестовая структура с разными типами полей
struct MixedType {
    int x;
    float y;
    char z;
    bool b;
    
    MixedType(int x_val = 0, float y_val = 0.0f, char z_val = 'a', bool b_val = false)
        : x(x_val), y(y_val), z(z_val), b(b_val) {}
    
    bool operator==(const MixedType& other) const {
        return x == other.x && y == other.y && z == other.z && b == other.b;
    }
};

class ForwardListTest : public ::testing::Test {
protected:
    void SetUp() override {
        resource = std::make_unique<FixedBlockMemoryResource>(2048);
    }
    
    void TearDown() override {
        resource.reset();
    }
    
    std::unique_ptr<FixedBlockMemoryResource> resource;
};

// 1. Базовый тест с простыми типами
TEST_F(ForwardListTest, SimpleTypesInt) {
    ForwardList<int> list(resource.get());
    
    for (int i = 0; i < 5; ++i) {
        list.push_front(i * 10);
    }
    
    std::vector<int> expected = {40, 30, 20, 10, 0};
    std::vector<int> actual;
    
    for (auto it = list.begin(); it != list.end(); ++it) {
        actual.push_back(*it);
    }
    
    EXPECT_EQ(actual, expected);
}

// 2. Тест операций pop_front
TEST_F(ForwardListTest, SimpleTypesPopFront) {
    ForwardList<int> list(resource.get());
    
    list.push_front(100);
    list.push_front(200);
    list.push_front(300);
    
    EXPECT_EQ(list.front(), 300);
    list.pop_front();
    EXPECT_EQ(list.front(), 200);
    list.pop_front();
    EXPECT_EQ(list.front(), 100);
    list.pop_front();
    EXPECT_TRUE(list.empty());
}

// 3. Тест со сложными типами
TEST_F(ForwardListTest, ComplexTypes) {
    ForwardList<ComplexType> list(resource.get());
    
    list.emplace_front(1, 3.14, "Первый");
    list.emplace_front(2, 2.71, "Второй");
    list.emplace_front(3, 1.41, "Третий");
    
    std::vector<ComplexType> expected = {
        ComplexType(3, 1.41, "Третий"),
        ComplexType(2, 2.71, "Второй"), 
        ComplexType(1, 3.14, "Первый")
    };
    
    std::vector<ComplexType> actual;
    for (const auto& item : list) {
        actual.push_back(item);
    }
    
    ASSERT_EQ(actual.size(), expected.size());
    for (size_t i = 0; i < actual.size(); ++i) {
        EXPECT_EQ(actual[i].id, expected[i].id);
        EXPECT_DOUBLE_EQ(actual[i].value, expected[i].value);
        EXPECT_EQ(actual[i].name, expected[i].name);
    }
}

// 4. Тест семантики перемещения
TEST_F(ForwardListTest, MoveSemantics) {
    ForwardList<ComplexType> list(resource.get());
    list.emplace_front(1, 1.0, "Original");
    
    ForwardList<ComplexType> moved_list = std::move(list);
    
    EXPECT_TRUE(list.empty());
    EXPECT_FALSE(moved_list.empty());
    EXPECT_EQ(moved_list.front().id, 1);
}

// 5. Тест операций итераторов
TEST_F(ForwardListTest, IteratorOperations) {
    ForwardList<int> list(resource.get());
    list.push_front(3);
    list.push_front(2);
    list.push_front(1);
    
    auto it = list.begin();
    
    EXPECT_EQ(*it, 1);
    EXPECT_EQ(it.operator->(), &(*it));
    
    ++it;
    EXPECT_EQ(*it, 2);
    
    auto it_copy = it++;
    EXPECT_EQ(*it_copy, 2);
    EXPECT_EQ(*it, 3);
    
    auto it2 = list.begin();
    EXPECT_FALSE(it == it2);
    EXPECT_TRUE(it != it2);
    
    ++it;
    EXPECT_TRUE(it == list.end());
}

// 6. Тест range-based for loop
TEST_F(ForwardListTest, RangeBasedForLoop) {
    ForwardList<int> list(resource.get());
    list.push_front(3);
    list.push_front(2);
    list.push_front(1);
    
    std::vector<int> result;
    for (const auto& item : list) {
        result.push_back(item);
    }
    
    EXPECT_EQ(result, std::vector<int>({1, 2, 3}));
}

// 7. Тест переиспользования памяти
TEST_F(ForwardListTest, MemoryReuse) {
    FixedBlockMemoryResource small_resource(256);
    
    {
        ForwardList<int> list(&small_resource);
        
        list.push_front(100);
        list.push_front(200);
        list.push_front(300);
        
        list.pop_front(); // 300
        list.pop_front(); // 200
        
        list.push_front(400);
        list.push_front(500);
        
        std::vector<int> expected = {500, 400, 100};
        std::vector<int> actual;
        for (const auto& item : list) {
            actual.push_back(item);
        }
        
        EXPECT_EQ(actual, expected);
    }
}

// 8. Тест операций с пустым списком
TEST_F(ForwardListTest, EmptyListOperations) {
    ForwardList<int> list(resource.get());
    
    EXPECT_TRUE(list.empty());
    EXPECT_EQ(list.begin(), list.end());
    
    list.pop_front(); // Не должно падать
    EXPECT_TRUE(list.empty());
}

// 9. Тест методов front()
TEST_F(ForwardListTest, FrontMethods) {
    ForwardList<int> list(resource.get());
    list.push_front(42);
    
    EXPECT_EQ(list.front(), 42);
    
    list.front() = 100;
    EXPECT_EQ(list.front(), 100);
    
    const ForwardList<int>& const_list = list;
    EXPECT_EQ(const_list.front(), 100);
}

// 10. Тест безопасности итераторов
TEST_F(ForwardListTest, IteratorSafety) {
    ForwardList<int> list(resource.get());
    list.push_front(1);
    list.push_front(2);
    list.push_front(3);
    
    auto end_it = list.end();
    EXPECT_NO_THROW({
        auto it = list.begin();
        while (it != end_it) {
            ++it;
        }
    });
}

// 11. Тест очистки списка
TEST_F(ForwardListTest, ClearOperations) {
    ForwardList<int> list(resource.get());
    
    for (int i = 0; i < 10; ++i) {
        list.push_front(i);
    }
    
    EXPECT_FALSE(list.empty());
    list.clear();
    EXPECT_TRUE(list.empty());
    EXPECT_EQ(list.begin(), list.end());
}

// 12. Тест с большим количеством элементов
TEST_F(ForwardListTest, LargeNumberOfElements) {
    ForwardList<int> list(resource.get());
    const int count = 50;
    
    for (int i = 0; i < count; ++i) {
        list.push_front(i);
    }
    
    int sum = 0;
    for (const auto& item : list) {
        sum += item;
    }
    
    EXPECT_GT(sum, 0); // Простая проверка, что все элементы добавлены
    EXPECT_FALSE(list.empty());
}

// 13. Тест с разными типами данных
TEST_F(ForwardListTest, DifferentDataTypes) {
    ForwardList<std::string> string_list(resource.get());
    string_list.push_front("world");
    string_list.push_front("hello");
    
    std::vector<std::string> expected = {"hello", "world"};
    std::vector<std::string> actual;
    for (const auto& item : string_list) {
        actual.push_back(item);
    }
    
    EXPECT_EQ(actual, expected);
}

// 14. Тест с типом MixedType
TEST_F(ForwardListTest, MixedTypeTest) {
    ForwardList<MixedType> list(resource.get());
    
    list.emplace_front(1, 1.1f, 'a', true);
    list.emplace_front(2, 2.2f, 'b', false);
    list.emplace_front(3, 3.3f, 'c', true);
    
    EXPECT_EQ(list.front().x, 3);
    EXPECT_FLOAT_EQ(list.front().y, 3.3f);
    EXPECT_EQ(list.front().z, 'c');
    EXPECT_TRUE(list.front().b);
}

// 15. Тест последовательных операций добавления/удаления
TEST_F(ForwardListTest, SequentialOperations) {
    ForwardList<int> list(resource.get());
    
    // Добавляем
    for (int i = 0; i < 5; ++i) {
        list.push_front(i);
    }
    
    // Удаляем некоторые
    list.pop_front();
    list.pop_front();
    
    // Добавляем еще
    list.push_front(10);
    list.push_front(20);
    
    std::vector<int> result;
    for (const auto& item : list) {
        result.push_back(item);
    }
    
    // Ожидаемый порядок: 20, 10, 2, 1, 0
    std::vector<int> expected = {20, 10, 2, 1, 0};
    EXPECT_EQ(result, expected);
}

// 16. Тест с разными аллокаторами
TEST_F(ForwardListTest, DifferentAllocators) {
    FixedBlockMemoryResource resource1(512);
    FixedBlockMemoryResource resource2(512);
    
    ForwardList<int> list1(&resource1);
    ForwardList<int> list2(&resource2);
    
    list1.push_front(1);
    list2.push_front(2);
    
    EXPECT_EQ(list1.front(), 1);
    EXPECT_EQ(list2.front(), 2);
}

// 17. Тест на утечки памяти
TEST_F(ForwardListTest, MemoryLeakCheck) {
    {
        ForwardList<int> list(resource.get());
        for (int i = 0; i < 10; ++i) {
            list.push_front(i);
        }
        // При выходе из scope все должно очиститься
    }
    // Деструктор FixedBlockMemoryResource проверит утечки
}

// 18. Тест с bool типом
TEST_F(ForwardListTest, BoolTypeTest) {
    ForwardList<bool> list(resource.get());
    
    list.push_front(true);
    list.push_front(false);
    list.push_front(true);
    
    std::vector<bool> expected = {true, false, true};
    std::vector<bool> actual;
    for (const auto& item : list) {
        actual.push_back(item);
    }
    
    EXPECT_EQ(actual, expected);
}

// 19. Тест производительности (не стрессовый, но проверяющий корректность)
TEST_F(ForwardListTest, PerformanceTest) {
    ForwardList<int> list(resource.get());
    const int iterations = 100;
    
    for (int i = 0; i < iterations; ++i) {
        list.push_front(i);
    }
    
    int count = 0;
    for (auto it = list.begin(); it != list.end(); ++it) {
        ++count;
    }
    
    EXPECT_EQ(count, iterations);
}

