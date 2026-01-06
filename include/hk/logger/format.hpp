#pragma once

#include <ctime>
#include <string>
#include <vector>
#include <thread>
#include <sstream>

enum Hk_severity {
    INFO, 
    DEBUG,
    WARN, 
    ERROR,
    FATAL
};

std::string get_severity_str(int severity){
    std::string formatted_str;

    switch(severity){
        case INFO:
            return "INFO";
            break;

        case DEBUG:
            return "DEBUG";
            break;

        case WARN:
            return "WARN";
            break;

        case ERROR:
            return "ERROR";
            break;

        case FATAL:
            return "FATAL";
            break;

        default:
            return "";
            break;
    }
}

struct Hk_Formatter{
private:

    friend class Hk_Log;

    enum Format_Token_Types {

        YEAR_XXXX,//y
        YEAR_XX,  //Y 
        MONTH,    //M
        DAY,      //D
         
        HOURS_24H, //H
        HOURS_12H, //h 
        MINUTES,   //m
        SECONDS,   //s

        FILE_PATH,   //f
        FUNCTION,    //F
        THREAD_ID,   //T
        LINE_NUMBER, //l

        NEWLINE, //n
        PADDING, //p

        MESSAGE,  //v
        SEVERITY, //V
        
        STATIC,
        UNKNOWN
    };

    struct Format_Token{ int type; std::string value; };

    static int get_tok_type(char tok_type_specifier){
        switch(tok_type_specifier){
            case 'Y':
                return YEAR_XXXX;

            case 'y':
                return YEAR_XX;

            case 'M':
                return MONTH;

            case 'D':
                return DAY;

            case 'H':
                return HOURS_24H;

            case 'h':
                return HOURS_12H;
            
            case 'm':
                return MINUTES;

            case 's':
                return SECONDS;
            
            case 'f':
                return FILE_PATH;

            case 'F':
                return FUNCTION;

            case 'T':
                return THREAD_ID;

            case 'l':
                return LINE_NUMBER;
            
            case 'n':
                return NEWLINE;
            
            case 'p':
                return PADDING;

            case 'v':
                return MESSAGE;

            case 'V':
                return SEVERITY;

            default:
                return UNKNOWN;
        }
    }

public:
    static std::vector<Format_Token> tokenize_format(std::string format_rules){
        std::vector<Format_Token> tokens;

        for(int s_itr = 0; (unsigned int)s_itr < format_rules.size(); s_itr++){

            Format_Token tok;     

            if (format_rules[s_itr]=='%'){

                tok.value = format_rules[s_itr];
                tok.type = get_tok_type(format_rules[++s_itr]);
                tok.value += format_rules[s_itr];

            } else {
                tok.type = STATIC;
                tok.value = format_rules[s_itr];
            }

            tokens.push_back(tok);
        }

        return tokens;
    }
    
    static std::string Hk_Format(std::string msg, int severity, std::vector<Format_Token> format_tokens, 
                                    const char* func, const char* file_path, int line){
#include <time.h>

        time_t t = time(nullptr);
        struct tm now;

        #if defined(_WIN32)
            localtime_s(&now, &t);
        #else
            localtime_r(&t, &now);
        #endif

        std::string formatted_str;

        for(auto &tok : format_tokens){
            switch (tok.type) {
                case STATIC:
                    formatted_str += tok.value;
                    break;

                case MESSAGE:
                    formatted_str += msg;
                    break;

                case SEVERITY:
                    formatted_str += get_severity_str(severity);
                    break;

                case YEAR_XXXX:
                    formatted_str += std::to_string(now.tm_year+1900); 
                    break;

                case YEAR_XX:
                    formatted_str += std::to_string(now.tm_year-100); 
                    break;

                case MONTH:
                    formatted_str += std::to_string(now.tm_mon);
                    break;

                case DAY:
                    formatted_str += std::to_string(now.tm_mday);
                    break;

                case HOURS_24H:
                    formatted_str += std::to_string(now.tm_hour);
                    break;

                case HOURS_12H:
                    formatted_str += std::to_string((now.tm_hour>13) ? now.tm_hour-12 : now.tm_hour);
                    break;
                
                case MINUTES:
                    formatted_str += std::to_string(now.tm_min);
                    break;

                case SECONDS:
                    formatted_str += std::to_string(now.tm_sec);
                    break;

                case FILE_PATH:
                    formatted_str += file_path;
                    break;

                case FUNCTION: 
                    formatted_str += func;
                    break;

                case THREAD_ID: {
                    std::thread::id threadId = std::this_thread::get_id();
                    std::ostringstream oss; oss << threadId;
                    formatted_str += oss.str();
                    break;
                }

                case LINE_NUMBER:
                    formatted_str += std::to_string(line);
                    break;

                case NEWLINE:
                    formatted_str += "\n";
                    break;

                case PADDING:
                    formatted_str += "#####";
                    break;
            }
        }
        return formatted_str;
    }
};



