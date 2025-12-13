#include "Engine.h"
#include <iostream>

void Engine::register_command(std::unique_ptr<ICommand> command, const std::string& name) {
    std::lock_guard<std::mutex> lock(mutex_);
    
    if (commands_.find(name) != commands_.end()) {
        throw std::runtime_error("Command already registered: " + name);
    }
    
    commands_[name] = std::move(command);
}

std::any Engine::execute(const std::string& name, 
                         const std::unordered_map<std::string, std::any>& args) {
    std::lock_guard<std::mutex> lock(mutex_);
    
    auto it = commands_.find(name);
    if (it == commands_.end()) {
        throw std::runtime_error("Command not found: " + name);
    }
    
    return it->second->execute(args);
}

bool Engine::has_command(const std::string& name) const {
    std::lock_guard<std::mutex> lock(mutex_);
    return commands_.find(name) != commands_.end();
}

std::vector<std::string> Engine::get_command_names() const {
    std::lock_guard<std::mutex> lock(mutex_);
    std::vector<std::string> names;
    for (const auto& [name, _] : commands_) {
        names.push_back(name);
    }
    return names;
}

void Engine::print_command_info(const std::string& name) const {
    std::lock_guard<std::mutex> lock(mutex_);
    
    auto it = commands_.find(name);
    if (it == commands_.end()) {
        std::cout << "Command not found: " << name << std::endl;
        return;
    }
    
    const auto& cmd = *it->second;
    std::cout << "Command: " << name << std::endl;
    std::cout << "  Arguments: " << cmd.getArgCount() << std::endl;
    
    auto argNames = cmd.getArgNames();
    auto defaults = cmd.getDefaultValues();
    
    for (const auto& argName : argNames) {
        std::cout << "    " << argName << " (default: ";
        try {
            std::cout << std::any_cast<int>(defaults.at(argName));
        } catch (...) {
            std::cout << "N/A";
        }
        std::cout << ")" << std::endl;
    }
}