#ifndef MANAGER_HPP
#define MANAGER_HPP

#include "../package/package.hpp"
#include "../package_types/application.hpp"
#include "../package_types/non_meta.hpp"
#include "../package_types/meta.hpp"
#include "../package_types/library.hpp"
#include "../table/table.hpp"
#include <vector>
#include <memory>
#include <mutex>
#include <functional>
#include <thread>
#include <queue>
/**
 * @brief Main package management class
 * @class PackageManager
 */
class PackageManager{
private:
    Table<std::string, Package*> packages;
    Table<std::string, Package*> package_index;
    mutable std::recursive_mutex mutex;
    bool stop_threads;
public:
    /**
     * @brief Construct a new Package Manager object
     * 
     * @param initial_capacity Initial hash table capacity
     */
    PackageManager(size_t initial_capacity = 50);
    /**
     * @brief Destroy the Package Manager object
     * 
     */
    ~PackageManager();
    /**
     * @brief Add package to manager
     * 
     * @param package Unique pointer to package
     * @return true if addition successful
     * @return false otherwise
     */
    bool add_package(Package* package);
    /**
     * @brief Find package by ID
     * 
     * @param id Package identifier
     * @return Package* Pointer to package or nullptr
     */
    Package* find_package(const std::string& id) const;
    /**
     * @brief Remove package from manager
     * 
     * @param id Package identifier
     * @return true if removal successful
     * @return false otherwise
     */
    bool remove_package(const std::string& id);
    /**
     * @brief Install package with dependencies
     * 
     * @param package_id Package identifier to install
     * @return true if installation successful
     * @return false otherwise
     */
    bool install_package(const std::string& package_id);
    /**
     * @brief Uninstall package
     * 
     * @param package_id Package identifier to uninstall
     * @param remove_unused_libraries Whether to clean unused libraries
     * @return true if uninstallation successful
     * @return false otherwise
     */
    bool uninstall_package(const std::string& package_id, bool remove_unused_libraries = false);
    /**
     * @brief Clean unused libraries (MULTITHREADED)
     * 
     */
    void clean_unused_libraries();
    /**
     * @brief Update all installed packages
     * 
     */
    void global_update();
    /**
     * @brief Add package to repository with cycle check
     * 
     * @param pkg Package to add
     * @return true if addition successful
     * @return false otherwise
     */
    bool add_package_to_repository(Package* pkg);
    /**
     * @brief Remove package from repository
     * 
     * @param package_id Package identifier
     * @return true if removal successful
     * @return false otherwise
     */
    bool remove_package_from_repository(const std::string& package_id);
    /**
     * @brief Get the package info object
     * 
     * @param package_id 
     * @return std::string 
     */
    std::string get_package_info(const std::string& package_id) const;
    /**
     * @brief List all packages
     * 
     */
    void list_all_packages() const;
    /**
     * @brief List installed packages
     * 
     */
    void list_installed_packages() const;
    /**
     * @brief Get the package count object
     * 
     * @return size_t 
     */
    size_t get_package_count() const { return packages.size();}
    /**
     * @brief Check if manager is empty
     * 
     * @return true if no packages
     * @return false otherwise
     */
    bool is_empty() const { return packages.empty();}
    /**
     * @brief Apply function to all packages
     * 
     * @tparam Func Callable type
     * @param callback Function to apply to each package
     */
    template<typename Func>
    void for_each_package(Func callback){
        for(auto it = packages.begin(); it != packages.end(); ++it){
            callback(*it);
        }
    }
    /**
     * @brief Split library into parts
     * 
     * @param library_id Library identifier
     * @param number_of_parts Number of parts (2-10)
     * @return true if split successful
     * @return false otherwise
     */
    bool split_library(const std::string& library_id, int number_of_parts);
    /**
     * @brief Merge multiple packages into one
     * 
     * @param package_ids Vector of package identifiers to merge
     * @param new_name  Name for merged package
     * @param new_publisher Publisher for merged package
     * @return std::unique_ptr<Package> to merged package
     */
    bool has_cycle_DFS(Package* current, std::vector<Package*>& visited, std::vector<Package*>& recursion_stack) const;
    Package* merge_packages(const std::vector<std::string>& package_ids, const std::string& new_name, const std::string& new_publisher);
private:
	Package* find_package_no_lock(const std::string& id) const{ return package_index.find(id);}
    bool check_for_cycles() const;
    bool check_for_cycles_without_lock() const;
    void resolve_dependencies(Package* package, std::vector<Package*>& install_queue);
    bool is_library_used(Package* library) const;
    bool can_remove_package(Package* pkg) const;
    std::vector<Package*> find_unused_libraries() const;
    void clean_libraries_batch(const std::vector<Package*>& library_batch, std::vector<bool>& results, size_t start_idx, size_t end_idx);
    std::vector<Package*> get_packages_by_type(PackageType type) const;
};
#endif
