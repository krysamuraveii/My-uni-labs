#include <iostream>
#include <string>
#include <ctime>
#include "user.h"

int main(){
	User *user = nullptr;
    try{
        std::string record_name;
        std::string url;
        char overloading;
        std::cout << "1.string 2. char * 3. char * + size_t" << std::endl;
        std::cin >> overloading;
        std::cin.ignore();
        std::cout << "1.User to url" << std::endl;
        std::cout << "2.Url to user" << std::endl;
        char choice;
        std::cin >> choice;
        std::cin.ignore();
        switch(choice){
            case '1':
                user = new User();
                init_user(user);
                std::cout << "Input your fio: ";
                user->fio = inputString();
                std::cout << "Input your phone number: ";
                user->number = inputString();
                std::cout << "Input time of your last call: ";
                user->last_call = input();
                std::cin.ignore();
                std::cout << "Input your record`s name: ";
                record_name = inputString();
                switch(overloading){
                    case '1':
                        try{
                            std::string result = user_to_url(*user, record_name);
                            std::cout << "Result URL: " << result << std::endl;
                        }
                        catch(std::invalid_argument& e){
                            std::cerr << "Error: " << e.what() << std::endl;
                            delete user;
                            return 1;
                        }
                        break;
                    case '2':
                        try{
                            const char* record_char = record_name.c_str();
                            char* result = user_to_url(*user, record_char);
                            std::cout << "Result URL: " << result << std::endl;
                            delete[] result;
                        }
                        catch(std::invalid_argument& e){
                            std::cerr << "Error: " << e.what() << std::endl;
                            delete user;
                            return 1;
                        }
                        break;
                    case '3':
                        try{
                            size_t size = record_name.size();
                            const char *record_char = record_name.c_str();
                            char* result = user_to_url(*user, record_char, size);
                            std::cout << "Result URL: " << result << std::endl;
                            delete[] result;
                        }
                        catch(std::invalid_argument& e){
                            std::cerr << "Error: " << e.what() << std::endl;
                            delete user;
                            return 1;
                        }
                        break;
                    default:
                        std::cout << "Invalid input of overloading type!";
                        break;
                }
                break;
            case '2':
                std::cout << "Copy your url here: ";
                url = inputString();
                std::cout << "Input your record`s name: ";
                record_name = inputString();
                switch (overloading)
                {
                    case '1':
                        try {
                            User *res = url_to_user(url, record_name);
                            std::cout << res->fio << " - fio, " << res->number << " - number, " << res->last_call << " - last call" << std::endl;
                            delete res;
                        }
                        catch(const std::exception& e){
                            std::cerr << "Error: " << e.what() << std::endl;
                            return 1;
                        }    
                        break;
                    case '2':
                        try {
                            const char* record_char = record_name.c_str();
                            const char* url_char = url.c_str();
                            User *res = url_to_user(url_char, record_char);
                            std::cout << res->fio << " - fio, " << res->number << " - number, " << res->last_call << " - last call" << std::endl;
                            delete res;
                        }
                        catch(const std::exception& e){
                            std::cerr << "Error: " << e.what() << std::endl;
                            return 1;
                        }
                        break;
                    case '3':
                        try {
                            const char* record_char = record_name.c_str();
                            const char* url_char = url.c_str();
                            size_t size_name = record_name.size();
                            size_t size_url = url.size();
                            User *res = url_to_user(url_char, size_url, record_char, size_name);
                            std::cout << res->fio << " - fio, " << res->number << " - number, " << res->last_call << " - last call" << std::endl;
                            delete res;
                        }
                        catch(const std::exception& e){
                            std::cerr << "Error: " << e.what() << std::endl;
                            return 1;
                        }
                        break;
                    default:
                        std::cout << "Invalid input of oveloading type!" << std::endl;
                        break;
                    
                }
                break;
            default:
                std::cout << "Invalid choice!" << std::endl;
                return 1;
        }
        delete user;
    } catch(const std::runtime_error& e){
    	delete user;
        if (std::string(e.what()) == "Exititng..."){
            return 0;
        } else {
            std::cerr << "Error: " << e.what() << std::endl;
            return 1;
        }
    }
    return 0;
}
