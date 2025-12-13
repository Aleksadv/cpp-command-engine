#ifndef WRAPPER_H
#define WRAPPER_H

#include "Command.h"
#include <vector>
#include <stdexcept>
#include <utility>

// Первичный шаблон (объявление)
template<typename T, typename Method>
class Wrapper;

// Специализация для методов без аргументов
template<typename T, typename Ret>
class Wrapper<T, Ret(T::*)()> : public ICommand {
private:
    T* object_;
    Ret (T::*method_)();
    
public:
    Wrapper(T* obj, Ret (T::*method)(), 
            const std::vector<std::pair<std::string, int>>& defaults = {})
        : object_(obj), method_(method) {
        if (!defaults.empty()) {
            throw std::invalid_argument("Method takes no arguments but defaults provided");
        }
    }
    
    std::any execute(const std::unordered_map<std::string, std::any>& args) override {
        if (!args.empty()) {
            throw std::invalid_argument("Method takes no arguments");
        }
        return (object_->*method_)();
    }
    
    size_t getArgCount() const override { return 0; }
    std::vector<std::string> getArgNames() const override { return {}; }
    std::unordered_map<std::string, std::any> getDefaultValues() const override { return {}; }
};

// Специализация для методов с одним int аргументом
template<typename T, typename Ret>
class Wrapper<T, Ret(T::*)(int)> : public ICommand {
private:
    T* object_;
    Ret (T::*method_)(int);
    std::string argName_;
    int defaultValue_;
    
public:
    Wrapper(T* obj, Ret (T::*method)(int), 
            const std::vector<std::pair<std::string, int>>& defaults = {})
        : object_(obj), method_(method) {
        if (defaults.size() != 1) {
            throw std::invalid_argument("Method requires exactly 1 argument");
        }
        argName_ = defaults[0].first;
        defaultValue_ = defaults[0].second;
    }
    
    std::any execute(const std::unordered_map<std::string, std::any>& args) override {
        int arg = defaultValue_;
        
        if (args.size() > 1) {
            throw std::invalid_argument("Too many arguments");
        }
        
        if (!args.empty()) {
            auto it = args.find(argName_);
            if (it != args.end()) {
                try {
                    arg = std::any_cast<int>(it->second);
                } catch (const std::bad_any_cast&) {
                    throw std::invalid_argument("Argument must be int");
                }
            }
        }
        
        return (object_->*method_)(arg);
    }
    
    size_t getArgCount() const override { return 1; }
    std::vector<std::string> getArgNames() const override { return {argName_}; }
    
    std::unordered_map<std::string, std::any> getDefaultValues() const override {
        return {{argName_, defaultValue_}};
    }
};

// Специализация для методов с двумя int аргументами
template<typename T, typename Ret>
class Wrapper<T, Ret(T::*)(int, int)> : public ICommand {
private:
    T* object_;
    Ret (T::*method_)(int, int);
    std::string arg1Name_, arg2Name_;
    int default1_, default2_;
    
public:
    Wrapper(T* obj, Ret (T::*method)(int, int), 
            const std::vector<std::pair<std::string, int>>& defaults = {})
        : object_(obj), method_(method) {
        if (defaults.size() != 2) {
            throw std::invalid_argument("Method requires exactly 2 arguments");
        }
        arg1Name_ = defaults[0].first;
        arg2Name_ = defaults[1].first;
        default1_ = defaults[0].second;
        default2_ = defaults[1].second;
    }
    
    std::any execute(const std::unordered_map<std::string, std::any>& args) override {
        int arg1 = default1_;
        int arg2 = default2_;
        
        for (const auto& [name, value] : args) {
            if (name == arg1Name_) {
                try {
                    arg1 = std::any_cast<int>(value);
                } catch (const std::bad_any_cast&) {
                    throw std::invalid_argument("Argument must be int: " + name);
                }
            } else if (name == arg2Name_) {
                try {
                    arg2 = std::any_cast<int>(value);
                } catch (const std::bad_any_cast&) {
                    throw std::invalid_argument("Argument must be int: " + name);
                }
            } else {
                throw std::invalid_argument("Unknown argument: " + name);
            }
        }
        
        return (object_->*method_)(arg1, arg2);
    }
    
    size_t getArgCount() const override { return 2; }
    std::vector<std::string> getArgNames() const override { return {arg1Name_, arg2Name_}; }
    
    std::unordered_map<std::string, std::any> getDefaultValues() const override {
        return {{arg1Name_, default1_}, {arg2Name_, default2_}};
    }
};

// Специализация для методов с тремя int аргументами
template<typename T, typename Ret>
class Wrapper<T, Ret(T::*)(int, int, int)> : public ICommand {
private:
    T* object_;
    Ret (T::*method_)(int, int, int);
    std::string arg1Name_, arg2Name_, arg3Name_;
    int default1_, default2_, default3_;
    
public:
    Wrapper(T* obj, Ret (T::*method)(int, int, int), 
            const std::vector<std::pair<std::string, int>>& defaults = {})
        : object_(obj), method_(method) {
        if (defaults.size() != 3) {
            throw std::invalid_argument("Method requires exactly 3 arguments");
        }
        arg1Name_ = defaults[0].first;
        arg2Name_ = defaults[1].first;
        arg3Name_ = defaults[2].first;
        default1_ = defaults[0].second;
        default2_ = defaults[1].second;
        default3_ = defaults[2].second;
    }
    
    std::any execute(const std::unordered_map<std::string, std::any>& args) override {
        int arg1 = default1_;
        int arg2 = default2_;
        int arg3 = default3_;
        
        for (const auto& [name, value] : args) {
            if (name == arg1Name_) {
                try {
                    arg1 = std::any_cast<int>(value);
                } catch (const std::bad_any_cast&) {
                    throw std::invalid_argument("Argument must be int: " + name);
                }
            } else if (name == arg2Name_) {
                try {
                    arg2 = std::any_cast<int>(value);
                } catch (const std::bad_any_cast&) {
                    throw std::invalid_argument("Argument must be int: " + name);
                }
            } else if (name == arg3Name_) {
                try {
                    arg3 = std::any_cast<int>(value);
                } catch (const std::bad_any_cast&) {
                    throw std::invalid_argument("Argument must be int: " + name);
                }
            } else {
                throw std::invalid_argument("Unknown argument: " + name);
            }
        }
        
        return (object_->*method_)(arg1, arg2, arg3);
    }
    
    size_t getArgCount() const override { return 3; }
    std::vector<std::string> getArgNames() const override { 
        return {arg1Name_, arg2Name_, arg3Name_}; 
    }
    
    std::unordered_map<std::string, std::any> getDefaultValues() const override {
        return {{arg1Name_, default1_}, {arg2Name_, default2_}, {arg3Name_, default3_}};
    }
};

// Фабричная функция для создания Wrapper
template<typename T, typename Method>
auto make_wrapper(T* obj, Method method, const std::vector<std::pair<std::string, int>>& defaults = {}) {
    return std::make_unique<Wrapper<T, Method>>(obj, method, defaults);
}

#endif // WRAPPER_H