#include <iostream>
#include <ctime>
#include <stdexcept>
#include <string>
#include "user.h"
#include <cstring>

std::string user_to_url(User& user, const std::string& record_name){
    if (record_name.empty()) throw std::invalid_argument("Argument is empty!");
    char time[20];
    std::snprintf(time, sizeof(time), "%ld", user.last_call);
    std::string result = record_name + "[name]=" + user.fio + "&" + record_name + "[number]=" + user.number + "&" + record_name + "[lastcall]=" + time;
    return result;
}

char *user_to_url(User& user, const char *record_name){
    if (!record_name || strlen(record_name) == 0) throw std::invalid_argument("Argument is empty");
    std::string record(record_name);
    std::string result = user_to_url(user, record);
    char *result1 = new char[result.length() + 1];
    std::strcpy(result1, result.c_str());
    return result1;
}

char *user_to_url(User& user, const char *record_name, size_t size_str){
    if (!record_name || size_str == 0) throw std::invalid_argument("Argument is empty");
    std::string record(record_name, size_str);
    std::string result = user_to_url(user, record);
    char *result1 = new char[result.length() + 1];
    std::strcpy(result1, result.c_str());
    return result1;
}

User *url_to_user(const std::string& url, const std::string& record_name){
    if (url.empty() || record_name.empty()) throw std::invalid_argument("Argument is empty!");
    std::string fio_find = record_name + "[name]=";
    std::string number_find = record_name + "[number]=";
    std::string call_find = record_name + "[lastcall]=";
    User *user = new User();
    init_user(user);
    size_t fio_start = url.find(fio_find);
    size_t number_start = url.find(number_find);
    size_t call_start = url.find(call_find);
    if (fio_start == std::string::npos || number_start == std::string::npos || call_start == std::string::npos){
        delete user;
        throw std::runtime_error("Invalid URL error!");
    }
    fio_start+=fio_find.length();
    number_start+=number_find.length();
    call_start += call_find.length();
    size_t fio_end = url.find('&', fio_start);
    size_t number_end = url.find('&', number_start);
    size_t call_end = url.find('&', call_start);
    if (fio_end == std::string::npos) fio_end = url.length();
    if (number_end == std::string::npos) number_end = url.length();
    if (call_end == std::string::npos) call_end = url.length();
    user->fio = url.substr(fio_start, fio_end - fio_start);
    user->number = url.substr(number_start, number_end - number_start);
    std::string call_str = url.substr(call_start, call_end - call_start);
	try{
		user->last_call = std::stol(call_str);	
	}
	catch(std::exception& e){
		std::cerr << "Error: " << e.what() << std::endl;
		delete user;
		return nullptr;	
	}
    return user;
}

User *url_to_user(const char * url, const char * record_name){
    if (!url || !record_name || strlen(url) == 0 || strlen(record_name) == 0) throw std::invalid_argument("Argument is empty");
    std::string url_str(url);
    std::string record_str(record_name);
    return url_to_user(url_str, record_str);
}

User *url_to_user(const char *url, size_t size_url, const char* record_name, size_t size_name){
    if (!url || !record_name || size_url == 0 || size_name == 0) throw std::invalid_argument("Argument is empty");
    std::string url_str(url, size_url);
    std::string record_str(record_name, size_name);
    return url_to_user(url_str, record_str);
}

void init_user(User *user){
    if (user){
        user->fio = "";
        user->number = "";
        user->last_call = 0;
    }
}

bool tryInput(int& dst) {
    std::cin >> dst;
    if (std::cin.eof()){
        std::cin.clear();
        throw std::runtime_error("Exiting...");
    }
    if (std::cin.bad()){
        std::cin.clear();
        throw std::runtime_error("Fatal error in input stream");
    }
    return true;
}
int input(){
    int res;
    while(!tryInput(res)) std::cout << "Invalid input. Try again: ";
    return res;
}

std::string inputString(){
    std::string result;
    if (!std::getline(std::cin, result)){
        if (std::cin.eof()){
            std::cin.clear();
            throw std::runtime_error("Exiting...");
        }
        if (std::cin.bad()){
            std::cin.clear();
            throw std::runtime_error("Fatal error in input stream");
        }
    }
    return result;
}
