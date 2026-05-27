#ifndef USER_H
#define USER_H
#include <ctime>
#include <string>

struct User {
    std::string fio;
    std::string number;
    time_t last_call;
};

void init_user(User *user);
std::string user_to_url(User& user, const std::string& record_name);
char* user_to_url(User& user, const char* record_name);
char* user_to_url(User& user, const char* record_name, size_t size);
User *url_to_user(const std::string& url, const std::string& record_name);
User *url_to_user(const char *url, const char* record_name);
User *url_to_user(const char *url, size_t size_url, const char* record_name, size_t size_name);
std::string inputString();
int input();

#endif