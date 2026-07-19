#ifndef LOGGER_HPP
#define LOGGER_HPP

#include <iostream>
#include <fstream>
#include <string>
#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>
#include <mutex>
#include <filesystem>
#include <source_location>

enum class LogLevel {
    INFO,
    WARN,
    ERROR
};

class Logger{
public:

    static Logger& instance(){
        static Logger logger;
        return logger;
    }


    void init(const std::string& filename = "server.log", size_t max_size_mb = 10){
        std::lock_guard<std::mutex> lock(mutex_);
        filename_ = filename;
        max_size_ = max_size_mb * 1024 * 1024;
        open_file();
    }

    void log(LogLevel level, const std::string& message, const std::source_location& location = std::source_location::current()){
        std::lock_guard<std::mutex> lock(mutex_);
        std::string formatted = format(level, message, location);
        std::cout << formatted << std::endl;
        if(file_.is_open()){
            file_ << strip_color(formatted) << std::endl;
            file_.flush();
            if (std::filesystem::file_size(filename_) > max_size_){
                rotate_log();
            }
        }
    }
private:

    std::mutex mutex_;
    std::ofstream file_;
    std::string filename_ = "server.log";
    size_t max_size_ = 10 * 1024 * 1024;

    Logger() = default;
    ~Logger(){
        if(file_.is_open()) file_.close();
    }

    void open_file(){
        if(file_.is_open()) file_.close();
        file_.open(filename_,std::ios::app);
        if(!file_.is_open()){
            std::cerr << "Failed to open log file: " << filename_ <<  std::endl;
        }
    }
    
    void rotate_log(){
        file_.close();
        std::string backup = filename_ + ".old";
        std::filesystem::rename(filename_, backup);
        open_file();
    }

    std::string format(LogLevel level, const std::string& message, const std::source_location& location){
        std::string prefix;
        std::string color;

        switch (level) {
            case LogLevel::INFO:
                prefix = "[INFO] ";
                color = "";
                break;
            case LogLevel::WARN:  
                prefix = "[WARN] ";  
                color = "\033[33m"; //желтый
                break;
            case LogLevel::ERROR: 
                prefix = "[ERROR] "; 
                color = "\033[31m"; //красный
                break;
        }
        std::string location_info = std::string(location.file_name())+":"+std::to_string(location.line()) + " in " + location.function_name();

        if(color.empty()){
            return color + current_time() + " " + prefix +location_info + " " + message; 
        }else{
            return color + current_time() + " " + prefix +location_info + " " + message + "\033[0m"; // сброс цвета
        }
    }

    std::string strip_color(const std::string& str){
        std::string result = str;
        size_t pos = 0;
        while ((pos = result.find("\033[", pos)) != std::string::npos) {
            size_t end = result.find('m', pos);
            if (end != std::string::npos) {
                result.erase(pos, end - pos + 1);
            }
        }
        return result;
    }

    std::string current_time(){
        auto now = std::chrono::system_clock::now();
        auto time_t = std::chrono::system_clock::to_time_t(now);
        auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(now.time_since_epoch())%1000;
        std::tm tm;
        localtime_r(&time_t, &tm);
        std::ostringstream oss;
        oss << std::put_time(&tm, "%Y-%m-%d %H:%M:%S") << '.' << std::setfill('0') << std::setw(3) << ms.count();
        return oss.str();
    }
};

inline void LOG_INFO(const std::string& message){
    Logger::instance().log(LogLevel::INFO, message);
}

inline void LOG_WARN(const std::string& message) {
    Logger::instance().log(LogLevel::WARN, message);
}

inline void LOG_ERROR(const std::string& message) {
    Logger::instance().log(LogLevel::ERROR, message);
}

#endif
