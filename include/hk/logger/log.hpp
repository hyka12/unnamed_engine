#pragma once

#include <fstream>
#include <unordered_map>
#include <vector>
#include <string>
#include <iostream>
#include <filesystem>
#include <chrono>

#include <hk/logger/format.hpp>

namespace fs = std::filesystem;

struct Hk_Log_Opts {
    bool enable_cout = false;

    std::string filename_format = "%D-%M-%Y_%Hh%mm_%v.log";
    std::string entry_format = "%D/%M/%Y %H:%m:%s %V -> %v %n"; 

    std::string log_folder_path = "./logs/";
    unsigned int max_log_count = 10; 
};

class Hk_Log {

private:
    std::ofstream m_file;

    friend struct Hk_Formatter;

    std::vector<Hk_Formatter::Format_Token> m_filename_format_tokens, m_entry_format_tokens;
    bool m_enable_cout = false;
    unsigned int m_max_log_count = 10;

    std::unordered_map<std::string, decltype(std::chrono::high_resolution_clock::now())> m_stopwatch_times;

    void write(std::string input){
        if(m_enable_cout)
            std::cout << input;

        m_file << input;
    }

    int delete_oldest_file_in_dir(const std::string& path){

        fs::path oldest_file_path;
        fs::file_time_type oldest_file_time; // For storing the last write time

        oldest_file_time = fs::file_time_type::max(); 

        try {
            for (const auto& entry : fs::directory_iterator(path)) {
                if (entry.is_regular_file()) {
                    auto lastWriteTime = fs::last_write_time(entry.path());
                    if (lastWriteTime < oldest_file_time) {
                        oldest_file_time = lastWriteTime;
                        oldest_file_path = entry.path();
                    }
                }
            }
        } catch (const fs::filesystem_error& e) {
            std::string msg = Hk_Formatter::Hk_Format("filesystem error -> "+std::string(e.what()), 
                                                        INFO, m_entry_format_tokens, nullptr, nullptr, 0);
            write(msg);
            return -1;
        }

        if (!oldest_file_path.empty()) {
            try {
                fs::remove(oldest_file_path);
                std::string msg = Hk_Formatter::Hk_Format("deleted file "+oldest_file_path.string(), 
                                                                  INFO, m_entry_format_tokens, nullptr, nullptr, 0);
                write(msg);

            } catch (const fs::filesystem_error& e) {
                std::string msg = Hk_Formatter::Hk_Format("failed to deleting file -> "+std::string(e.what()), 
                                                                  ERROR, m_entry_format_tokens, nullptr, nullptr, 0);
                write(msg);
            }
        } 

        return 0;
    }

public:

    Hk_Log(std::string msg, Hk_Log_Opts opts) {

        m_enable_cout = opts.enable_cout;
        m_max_log_count = opts.max_log_count;

        m_filename_format_tokens = Hk_Formatter::tokenize_format(opts.filename_format);
        m_entry_format_tokens = Hk_Formatter::tokenize_format(opts.entry_format);

        std::string file_path = Hk_Formatter::Hk_Format(msg, INFO, m_filename_format_tokens, nullptr, nullptr, 0);
        
        if(!fs::exists(opts.log_folder_path))
            fs::create_directory(opts.log_folder_path);

        unsigned int count = 0;
        for (const auto& entry : std::filesystem::directory_iterator(opts.log_folder_path)) { (void)entry; count++; }

        if(count>m_max_log_count){
            int delete_count = count-m_max_log_count;

            for(int d = 0; d<delete_count; d++){
                delete_oldest_file_in_dir(opts.log_folder_path);
            }
        }

        if (count == m_max_log_count){
            delete_oldest_file_in_dir(opts.log_folder_path);
            m_file = std::ofstream(std::filesystem::path(opts.log_folder_path+file_path));
        } else {
            m_file = std::ofstream(std::filesystem::path(opts.log_folder_path+file_path));
        }
    };

    ~Hk_Log(){m_file.close();}

    void log(std::string msg, int severity, const char* func, const char* file_path, int line){
        std::string log_entry = Hk_Formatter::Hk_Format(msg, severity, m_entry_format_tokens, func, file_path, line);
        write(log_entry);
    }

    #define Log_Info(log, msg)  (log).log(msg, INFO,  __FUNCTION__, __FILE__, __LINE__)
    #define Log_Debug(log, msg) (log).log(msg, DEBUG, __FUNCTION__, __FILE__, __LINE__)
    #define Log_Warn(log, msg)  (log).log(msg, WARN,  __FUNCTION__, __FILE__, __LINE__)
    #define Log_Error(log, msg) (log).log(msg, ERROR, __FUNCTION__, __FILE__, __LINE__)
    #define Log_Fatal(log, msg) (log).log(msg, FATAL, __FUNCTION__, __FILE__, __LINE__)

    void log_stopwatch(std::string key_name, const char* func, const char* file_path, int line){

        if (m_stopwatch_times.find(key_name) == m_stopwatch_times.end()) {
            m_stopwatch_times.insert(std::make_pair(key_name, std::chrono::high_resolution_clock::now()));

        } else {
            auto start = m_stopwatch_times[key_name];
            auto end = std::chrono::high_resolution_clock::now();
            std::chrono::duration<double> elapsed = end - start; 

            using d_seconds = std::chrono::duration<double>;
            using d_milliseconds = std::chrono::duration<double, std::milli>;
            using d_microseconds = std::chrono::duration<double, std::micro>;
            using d_nanoseconds = std::chrono::duration<double, std::nano>;

            std::string elapsed_str;
            if (elapsed >= d_seconds(1.0)) {
                elapsed_str = std::to_string(d_seconds(elapsed).count())+" seconds";

            } else if (elapsed >= d_milliseconds(1.0)) {
                elapsed_str = std::to_string(d_milliseconds(elapsed).count())+" milliseconds";

            } else if (elapsed >= d_microseconds(1.0)) {
                elapsed_str = std::to_string(d_microseconds(elapsed).count())+" microseconds";

            } else {
                elapsed_str = std::to_string(d_nanoseconds(elapsed).count())+" nanoseconds";
            }

            std::string full_message = "timer("+key_name+") took "+elapsed_str;
            std::string formatted_str = Hk_Formatter::Hk_Format(full_message, INFO, m_entry_format_tokens, func, file_path, line);

            write(formatted_str);
            m_stopwatch_times.erase(key_name);
        }
    }

    #define Log_Stopwatch(log, key_name) (log).log_stopwatch(key_name, __FUNCTION__, __FILE__, __LINE__)
};

