#ifndef COMMAND_H
#define COMMAND_H

#include <any>
#include <string>
#include <unordered_map>
#include <memory>

// Базовый интерфейс для всех команд
class ICommand {
public:
    virtual ~ICommand() = default;
    
    // Выполняет команду с заданными аргументами
    virtual std::any execute(const std::unordered_map<std::string, std::any>& args) = 0;
    
    // Возвращает количество аргументов команды
    virtual size_t getArgCount() const = 0;
    // Возвращает имена аргументов
    virtual std::vector<std::string> getArgNames() const = 0;
    
    // Возвращает значения по умолчанию
    virtual std::unordered_map<std::string, std::any> getDefaultValues() const = 0;
};

#endif 