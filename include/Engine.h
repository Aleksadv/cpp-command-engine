#ifndef ENGINE_H
#define ENGINE_H

#include "Command.h"
#include <map>
#include <string>
#include <memory>
#include <mutex>

class Engine {
public:
    Engine() = default;
    
    // Регистрация команды по имени
    void register_command(std::unique_ptr<ICommand> command, const std::string& name);
    
    // Выполнение команды по имени
    std::any execute(const std::string& name, 
                     const std::unordered_map<std::string, std::any>& args = {});
    
    // Проверка существования команды
    bool has_command(const std::string& name) const;
    
    // Получение списка всех команд
    std::vector<std::string> get_command_names() const;
    
    // Получение информации о команде
    void print_command_info(const std::string& name) const;

private:
    std::map<std::string, std::unique_ptr<ICommand>> commands_;
    mutable std::mutex mutex_;  // Для многопоточности
};

#endif 