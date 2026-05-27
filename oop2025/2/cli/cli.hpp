#ifndef CLI_HPP
#define CLI_HPP

#include "../manager/manager.hpp"
#include <memory>
#include <string>
#include <vector>
/**
 * @brief Command-line interface for package management
 * @class PackageManagerCLI
 * 
 */
class PackageManagerCLI{
private:
    std::unique_ptr<PackageManager> manager;
    bool running;
public:
    /**
     * @brief Construct a new Package Manager C L I object
     * 
     */
    PackageManagerCLI();
    /**
     * @brief Destroy the Package Manager C L I object
     * 
     */
    ~PackageManagerCLI() = default;
    /**
     * @brief Run the CLI application
     * 
     */
    void run();
private:
    void show_menu() const;
    void show_header() const;
    void clear_screen() const;
    void wait_for_enter() const;
    void handle_install();
    void handle_uninstall();
    void handle_clean();
    void handle_update();
    void handle_add_package();
    void handle_remove_package();
    void handle_package_info();
    void handle_split_library();
    void handle_merge_packages();
    void handle_list_all();
    void handle_list_installed();
    std::string get_user_input(const std::string& prompt) const;
    int get_int_input(const std::string& prompt, int min, int max) const;
    bool get_yes_no_input(const std::string& prompt) const;
    Version parse_version(const std::string& version_str) const;
};
#endif