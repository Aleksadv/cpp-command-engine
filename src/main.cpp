#include "Engine.h"
#include "Wrapper.h"
#include <iostream>
#include <memory>
#include <cassert>
#include <string>

// Тестовый класс с различными методами
class Calculator {
public:
    int add(int a, int b) { return a + b; }
    int multiply(int a, int b) { return a * b; }
    int subtract(int a, int b) { return a - b; }
    int square(int x) { return x * x; }
    int sumThree(int a, int b, int c) { return a + b + c; }
    int identity(int x) { return x; }
    void printNumber(int x) { /* ничего не выводим в тестах */ }
    std::string numberToString(int x) { return "Number: " + std::to_string(x); }
};

// ==============================
// ЮНИТ-ТЕСТЫ
// ==============================

void test_basic_registration_and_execution() {
    std::cout << "Test 1: Basic registration and execution" << std::endl;
    
    Calculator calc;
    Engine engine;
    
    // Как в задании
    auto wrapper = make_wrapper(&calc, &Calculator::add, {{"arg1", 0}, {"arg2", 0}});
    engine.register_command(std::move(wrapper), "command1");
    
    auto result = engine.execute("command1", { {"arg1", 4}, {"arg2", 5} });
    
    assert(std::any_cast<int>(result) == 9);
    assert(engine.has_command("command1"));
    assert(!engine.has_command("unknown_command"));
    
    std::cout << "  PASSED" << std::endl;
}

void test_different_operations() {
    std::cout << "Test 2: Different mathematical operations" << std::endl;
    
    Calculator calc;
    Engine engine;
    
    engine.register_command(
        make_wrapper(&calc, &Calculator::add, {{"a", 0}, {"b", 0}}),
        "add"
    );
    
    engine.register_command(
        make_wrapper(&calc, &Calculator::multiply, {{"x", 1}, {"y", 1}}),
        "multiply"
    );
    
    engine.register_command(
        make_wrapper(&calc, &Calculator::subtract, {{"first", 0}, {"second", 0}}),
        "subtract"
    );
    
    auto addResult = engine.execute("add", {{"a", 10}, {"b", 20}});
    auto mulResult = engine.execute("multiply", {{"x", 7}, {"y", 6}});
    auto subResult = engine.execute("subtract", {{"first", 50}, {"second", 15}});
    
    assert(std::any_cast<int>(addResult) == 30);
    assert(std::any_cast<int>(mulResult) == 42);
    assert(std::any_cast<int>(subResult) == 35);
    
    std::cout << "  PASSED" << std::endl;
}

void test_default_values() {
    std::cout << "Test 3: Default values usage" << std::endl;
    
    Calculator calc;
    Engine engine;
    
    engine.register_command(
        make_wrapper(&calc, &Calculator::square, {{"value", 2}}),
        "square"
    );
    
    // Без аргументов - используем значение по умолчанию (2^2 = 4)
    auto result1 = engine.execute("square", {});
    
    // С переопределением аргумента
    auto result2 = engine.execute("square", {{"value", 5}});
    
    // Частичное переопределение (в данном случае только один аргумент)
    auto result3 = engine.execute("square", {{"value", 3}});
    
    assert(std::any_cast<int>(result1) == 4);   // 2^2
    assert(std::any_cast<int>(result2) == 25);  // 5^2
    assert(std::any_cast<int>(result3) == 9);   // 3^2
    
    std::cout << "  PASSED" << std::endl;
}

void test_three_arguments() {
    std::cout << "Test 4: Method with three arguments" << std::endl;
    
    Calculator calc;
    Engine engine;
    
    engine.register_command(
        make_wrapper(&calc, &Calculator::sumThree, {{"a", 1}, {"b", 2}, {"c", 3}}),
        "sum3"
    );
    
    // Все аргументы по умолчанию
    auto result1 = engine.execute("sum3", {});
    
    // Все аргументы заданы
    auto result2 = engine.execute("sum3", {{"a", 10}, {"b", 20}, {"c", 30}});
    
    // Частичное задание аргументов
    auto result3 = engine.execute("sum3", {{"a", 5}, {"c", 15}});
    
    assert(std::any_cast<int>(result1) == 6);   // 1+2+3
    assert(std::any_cast<int>(result2) == 60);  // 10+20+30
    assert(std::any_cast<int>(result3) == 22);  // 5+2+15
    
    std::cout << "  PASSED" << std::endl;
}

void test_no_arguments() {
    std::cout << "Test 5: Method with no arguments" << std::endl;
    
    class ConstantProvider {
    public:
        int getAnswer() { return 42; }
        std::string getName() { return "TestClass"; }
    };
    
    ConstantProvider provider;
    Engine engine;
    
    engine.register_command(
        make_wrapper(&provider, &ConstantProvider::getAnswer, {}),
        "get_answer"
    );
    
    engine.register_command(
        make_wrapper(&provider, &ConstantProvider::getName, {}),
        "get_name"
    );
    
    auto result1 = engine.execute("get_answer");
    auto result2 = engine.execute("get_name");
    
    assert(std::any_cast<int>(result1) == 42);
    assert(std::any_cast<std::string>(result2) == "TestClass");
    
    std::cout << "  PASSED" << std::endl;
}

void test_different_return_types() {
    std::cout << "Test 6: Different return types" << std::endl;
    
    Calculator calc;
    Engine engine;
    
    engine.register_command(
        make_wrapper(&calc, &Calculator::identity, {{"x", 0}}),
        "get_int"
    );
    
    engine.register_command(
        make_wrapper(&calc, &Calculator::numberToString, {{"value", 0}}),
        "get_string"
    );
    
    auto intResult = engine.execute("get_int", {{"x", 123}});
    auto stringResult = engine.execute("get_string", {{"value", 456}});
    
    assert(std::any_cast<int>(intResult) == 123);
    assert(std::any_cast<std::string>(stringResult) == "Number: 456");
    
    std::cout << "  PASSED" << std::endl;
}

void test_error_handling() {
    std::cout << "Test 7: Error handling" << std::endl;
    
    Calculator calc;
    Engine engine;
    
    engine.register_command(
        make_wrapper(&calc, &Calculator::add, {{"a", 0}, {"b", 0}}),
        "test_add"
    );
    
    // Тест 7.1: Неизвестная команда
    bool caught1 = false;
    try {
        engine.execute("unknown_command");
    } catch (const std::runtime_error&) {
        caught1 = true;
    }
    assert(caught1);
    
    // Тест 7.2: Неизвестный аргумент
    bool caught2 = false;
    try {
        engine.execute("test_add", {{"unknown_arg", 10}});
    } catch (const std::invalid_argument&) {
        caught2 = true;
    }
    assert(caught2);
    
    // Тест 7.3: Слишком много аргументов
    bool caught3 = false;
    try {
        engine.execute("test_add", {{"a", 1}, {"b", 2}, {"extra", 3}});
    } catch (const std::invalid_argument&) {
        caught3 = true;
    }
    assert(caught3);
    
    // Тест 7.4: Дублирование регистрации
    bool caught4 = false;
    try {
        engine.register_command(
            make_wrapper(&calc, &Calculator::add, {{"a", 0}, {"b", 0}}),
            "test_add"  // Такое же имя
        );
    } catch (const std::runtime_error&) {
        caught4 = true;
    }
    assert(caught4);
    
    std::cout << "  PASSED" << std::endl;
}

void test_command_inspection() {
    std::cout << "Test 8: Command inspection methods" << std::endl;
    
    Calculator calc;
    Engine engine;
    
    engine.register_command(
        make_wrapper(&calc, &Calculator::add, {{"first", 10}, {"second", 20}}),
        "inspect_me"
    );
    
    assert(engine.has_command("inspect_me"));
    
    auto names = engine.get_command_names();
    assert(names.size() == 1);
    assert(names[0] == "inspect_me");
    
    // Метод print_command_info просто выводит информацию, не проверяем assert
    // но убедимся, что он не падает
    engine.print_command_info("inspect_me");
    
    std::cout << "  PASSED" << std::endl;
}

void test_multiple_commands() {
    std::cout << "Test 9: Multiple commands in engine" << std::endl;
    
    Calculator calc;
    Engine engine;
    
    // Регистрируем несколько команд
    engine.register_command(
        make_wrapper(&calc, &Calculator::add, {{"a", 0}, {"b", 0}}),
        "cmd1"
    );
    
    engine.register_command(
        make_wrapper(&calc, &Calculator::multiply, {{"x", 1}, {"y", 1}}),
        "cmd2"
    );
    
    engine.register_command(
        make_wrapper(&calc, &Calculator::square, {{"value", 2}}),
        "cmd3"
    );
    
    assert(engine.has_command("cmd1"));
    assert(engine.has_command("cmd2"));
    assert(engine.has_command("cmd3"));
    assert(!engine.has_command("cmd4"));
    
    auto names = engine.get_command_names();
    assert(names.size() == 3);
    
    // Выполняем все команды
    auto r1 = engine.execute("cmd1", {{"a", 3}, {"b", 4}});
    auto r2 = engine.execute("cmd2", {{"x", 5}, {"y", 6}});
    auto r3 = engine.execute("cmd3", {{"value", 7}});
    
    assert(std::any_cast<int>(r1) == 7);
    assert(std::any_cast<int>(r2) == 30);
    assert(std::any_cast<int>(r3) == 49);
    
    std::cout << "  PASSED" << std::endl;
}

void test_edge_cases() {
    std::cout << "Test 10: Edge cases" << std::endl;
    
    Calculator calc;
    Engine engine;
    
    // Тест 10.1: Отрицательные числа
    engine.register_command(
        make_wrapper(&calc, &Calculator::add, {{"a", 0}, {"b", 0}}),
        "negative_test"
    );
    
    auto result1 = engine.execute("negative_test", {{"a", -5}, {"b", 10}});
    assert(std::any_cast<int>(result1) == 5);
    
    // Тест 10.2: Большие числа
    auto result2 = engine.execute("negative_test", {{"a", 1000}, {"b", 2000}});
    assert(std::any_cast<int>(result2) == 3000);
    
    // Тест 10.3: Нулевые значения
    auto result3 = engine.execute("negative_test", {{"a", 0}, {"b", 0}});
    assert(std::any_cast<int>(result3) == 0);
    
    // Тест 10.4: Пустой словарь аргументов (все по умолчанию)
    auto result4 = engine.execute("negative_test", {});
    assert(std::any_cast<int>(result4) == 0);
    
    std::cout << "  PASSED" << std::endl;
}

int main() {
    std::cout << "Running command system unit tests..." << std::endl;
    std::cout << "=====================================" << std::endl << std::endl;
    
    try {
        test_basic_registration_and_execution();
        std::cout << std::endl;
        
        test_different_operations();
        std::cout << std::endl;
        
        test_default_values();
        std::cout << std::endl;
        
        test_three_arguments();
        std::cout << std::endl;
        
        test_no_arguments();
        std::cout << std::endl;
        
        test_different_return_types();
        std::cout << std::endl;
        
        test_error_handling();
        std::cout << std::endl;
        
        test_command_inspection();
        std::cout << std::endl;
        
        test_multiple_commands();
        std::cout << std::endl;
        
        test_edge_cases();
        std::cout << std::endl;
        
        std::cout << "=====================================" << std::endl;
        std::cout << "ALL TESTS PASSED SUCCESSFULLY!" << std::endl;  
        return 0;
        
    } catch (const std::exception& e) {
        std::cerr << std::endl << "TEST FAILED: " << e.what() << std::endl;
        return 1;
    } catch (...) {
        std::cerr << std::endl << "UNKNOWN TEST FAILURE" << std::endl;
        return 1;
    }
}