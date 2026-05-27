#include "manager.hpp"
#include <algorithm>
#include <iostream>
#include <sstream>
#include <thread>
#include <stdexcept>

PackageManager::PackageManager(size_t init_size) 
	: packages(init_size), 
	  package_index(init_size), 
	  stop_threads(false) 
{}

PackageManager::~PackageManager() {
	stop_threads = true;
	for (auto iter = packages.begin(); iter != packages.end(); ++iter) {
		delete *iter;
	}
}

bool PackageManager::add_package(Package* pkg_ptr) {
	std::lock_guard<std::recursive_mutex> guard(mutex);
	
	if (!pkg_ptr) {
		return false;
	}
	
	std::string pkg_id = pkg_ptr->get_id();
	
	Package* found_pkg = package_index.find(pkg_id);
	
	if (found_pkg != nullptr) {
		return false;
	}
	
	if (!packages.insert(pkg_id, pkg_ptr)) {
		return false;
	}
	
	package_index.insert(pkg_id, pkg_ptr);
	return true;
}

Package* PackageManager::find_package(const std::string& id) const {
	std::lock_guard<std::recursive_mutex> guard(mutex);
	return package_index.find(id);
}

bool PackageManager::remove_package(const std::string& id) {
	std::lock_guard<std::recursive_mutex> guard(mutex);
	
	Package* target_pkg = find_package(id);
	if (!target_pkg) {
		return false;
	}
	
	if (!can_remove_package(target_pkg)) {
		return false;
	}
	
	package_index.remove(id);
	packages.remove(id);
	delete target_pkg;
	return true;
}

bool PackageManager::install_package(const std::string& pkg_name) {
	std::lock_guard<std::recursive_mutex> guard(mutex);
	
	Package* main_pkg = find_package(pkg_name);
	if (!main_pkg) {
		return false;
	}
	
	if (main_pkg->get_type() == PackageType::LIBRARY) {
		return false;
	}
	
	if (main_pkg->is_installed()) {
		return false;
	}
	
	std::vector<Package*> dep_list;
	resolve_dependencies(main_pkg, dep_list);
	
	for (Package* dep_pkg : dep_list) {
		if (!dep_pkg->is_installed()) {
			dep_pkg->install();
		}
	}
	
	return main_pkg->install();
}

bool PackageManager::uninstall_package(const std::string& pkg_name, bool cleanup_libs) {
	std::lock_guard<std::recursive_mutex> guard(mutex);
	
	Package* main_pkg = find_package(pkg_name);
	if (!main_pkg || !main_pkg->is_installed()) {
		return false;
	}
	
	if (main_pkg->get_type() != PackageType::APPLICATION) {
		return false;
	}
	
	if (!main_pkg->uninstall()) {
		return false;
	}
	
	if (cleanup_libs) {
		auto lib_list = get_packages_by_type(PackageType::LIBRARY);
		for (Package* lib_pkg : lib_list) {
			if (lib_pkg->is_installed() && !is_library_used(lib_pkg)) {
				lib_pkg->uninstall();
			}
		}
	}
	
	return true;
}

void PackageManager::clean_unused_libraries() {
	std::lock_guard<std::recursive_mutex> guard(mutex);
	
	std::vector<Package*> unused_libs = find_unused_libraries();
	if (unused_libs.empty()) {
		return;
	}
	
	size_t thread_count = std::thread::hardware_concurrency();
	size_t chunk_size = (unused_libs.size() + thread_count - 1) / thread_count;
	
	std::vector<std::thread> thread_pool;
	std::vector<bool> success_flags(unused_libs.size(), false);
	
	for (size_t t_idx = 0; t_idx < thread_count && t_idx * chunk_size < unused_libs.size(); ++t_idx) {
		size_t batch_start = t_idx * chunk_size;
		size_t batch_end = std::min(batch_start + chunk_size, unused_libs.size());
		
		thread_pool.emplace_back([this, &unused_libs, &success_flags, batch_start, batch_end]() {
			for (size_t lib_idx = batch_start; lib_idx < batch_end && !stop_threads; ++lib_idx) {
				if (unused_libs[lib_idx]->is_installed()) {
					unused_libs[lib_idx]->uninstall();
					success_flags[lib_idx] = true;
				}
			}
		});
	}
	
	for (auto& thread : thread_pool) {
		if (thread.joinable()) {
			thread.join();
		}
	}
	
	size_t removed_count = std::count(success_flags.begin(), success_flags.end(), true);
	std::cout << "Cleaned " << removed_count << " unused libraries.\n";
}

void PackageManager::global_update() {
	std::lock_guard<std::recursive_mutex> guard(mutex);
	
	size_t update_cnt = 0;
	for (auto iter = packages.begin(); iter != packages.end(); ++iter) {
		Package* pkg = *iter;
		if (pkg->is_installed() && pkg->update()) {
			++update_cnt;
		}
	}
}

bool PackageManager::add_package_to_repository(Package* new_pkg) {
	std::lock_guard<std::recursive_mutex> guard(mutex);
	
	if (!new_pkg) {
		return false;
	}
	
	std::string pkg_id = new_pkg->get_id();
	Package* duplicate = package_index.find(pkg_id);
	
	if (duplicate != nullptr) {
		return false;
	}
	
	if (!packages.insert(pkg_id, new_pkg)) {
		delete new_pkg;
		return false;
	}
	
	package_index.insert(pkg_id, new_pkg);
	
	if (packages.size() > 1) {
		if (check_for_cycles_without_lock()) {
			packages.remove(pkg_id);
			package_index.remove(pkg_id);
			delete new_pkg;
			return false;
		}
	}
	
	return true;
}


bool PackageManager::remove_package_from_repository(const std::string& pkg_name) {
	Package* found_pkg = find_package(pkg_name);
	if (!found_pkg) {
		return false;
	}
	
	if (found_pkg->is_installed()) {
		return false;
	}
	
	for (auto iter = packages.begin(); iter != packages.end(); ++iter) {
		Package* dep_pkg = *iter;
		if (dep_pkg->has_dependency(found_pkg)) {
			return false;
		}
	}
	
	return remove_package(pkg_name);
}

std::string PackageManager::get_package_info(const std::string& pkg_id) const {
	Package* target_pkg = find_package(pkg_id);
	if (!target_pkg) {
		return "Package not found: " + pkg_id;
	}
	
	std::stringstream info_stream;
	info_stream << "ID: " << target_pkg->get_id() << "\n"
				<< "Name: " << target_pkg->get_name() << "\n"
				<< "Publisher: " << target_pkg->get_publisher() << "\nType: ";
				
	switch (target_pkg->get_type()) {
		case PackageType::APPLICATION: 
			info_stream << "Application"; 
			break;
		case PackageType::LIBRARY: 
			info_stream << "Library"; 
			break;
		case PackageType::META: 
			info_stream << "Meta"; 
			break;
	}
	
	info_stream << "\nInstalled: " << (target_pkg->is_installed() ? "Yes" : "No") << "\n"
				<< "Installed Version: " << target_pkg->get_installed_version().tostring() << "\n"
				<< "Latest version: " << target_pkg->get_latest_version().tostring() << "\n"
				<< "Dependencies: " << target_pkg->get_dependencies_count() << "\n";
	
	auto dependencies = target_pkg->get_dependencies();
	if (!dependencies.empty()) {
		info_stream << "Dependency list:\n";
		for (Package* dep_pkg : dependencies) {
			info_stream << " - " << dep_pkg->get_name() << " (" << dep_pkg->get_id() << ")\n";
		}
	}
	
	return info_stream.str();
}

bool PackageManager::split_library(const std::string& lib_id, int split_count) {
	Package* lib_pkg = find_package(lib_id);
	if (!lib_pkg || lib_pkg->get_type() != PackageType::LIBRARY || split_count < 2) {
		return false;
	}
	
	LibraryPackage* lib_cast = dynamic_cast<LibraryPackage*>(lib_pkg);
	if (!lib_cast) {
		return false;
	}
	
	auto split_parts = lib_cast->split(split_count);
	for (auto& part_pkg : split_parts) {
		if (!add_package(std::move(part_pkg))) {
			return false;
		}
	}
	
	return true;
}

Package* PackageManager::merge_packages(const std::vector<std::string>& ids, const std::string& new_pkg_name, const std::string& new_pub) {
	std::vector<Package*> pkgs_to_combine;
	
	for (const std::string& pkg_id : ids) {
		Package* found_pkg = find_package(pkg_id);
		if (!found_pkg || found_pkg->get_type() == PackageType::META) {
			return nullptr;
		}
		pkgs_to_combine.push_back(found_pkg);
	}
	
	if (pkgs_to_combine.empty()) {
		return nullptr;
	}
	
	return NonMetaPackage::merge(pkgs_to_combine, new_pkg_name, new_pub);
}

bool PackageManager::check_for_cycles() const {
	std::lock_guard<std::recursive_mutex> sync_lock(mutex);
	return check_for_cycles_without_lock();
}

bool PackageManager::check_for_cycles_without_lock() const {
	std::vector<Package*> seen_packages;
	std::vector<Package*> active_path;
	
	for (auto iter = packages.begin(); iter != packages.end(); ++iter) {
		Package* current_pkg = *iter;
		if (has_cycle_DFS(current_pkg, seen_packages, active_path)) {
			return true;
		}
	}
	
	return false;
}

bool PackageManager::has_cycle_DFS(Package* node, std::vector<Package*>& seen_set, std::vector<Package*>& path_set) const {
	bool node_exists = false;
	for (auto iter = packages.begin(); iter != packages.end(); ++iter) {
		if (*iter == node) {
			node_exists = true;
			break;
		}
	}
	
	if (!node_exists) {
		return false;
	}
	
	if (std::find(path_set.begin(), path_set.end(), node) != path_set.end()) {
		return true;
	}
	
	if (std::find(seen_set.begin(), seen_set.end(), node) != seen_set.end()) {
		return false;
	}
	
	seen_set.push_back(node);
	path_set.push_back(node);
	
	for (Package* dep_node : node->get_dependencies()) {
		bool dep_exists = false;
		for (auto iter = packages.begin(); iter != packages.end(); ++iter) {
			if (*iter == dep_node) {
				dep_exists = true;
				break;
			}
		}
		
		if (dep_exists) {
			if (has_cycle_DFS(dep_node, seen_set, path_set)) {
				return true;
			}
		}
	}
	
	path_set.pop_back();
	return false;
}

void PackageManager::resolve_dependencies(Package* root_pkg, std::vector<Package*>& dep_order) {
	for (Package* dep_pkg : root_pkg->get_dependencies()) {
		resolve_dependencies(dep_pkg, dep_order);
		if (std::find(dep_order.begin(), dep_order.end(), dep_pkg) == dep_order.end()) {
			dep_order.push_back(dep_pkg);
		}
	}
}

bool PackageManager::is_library_used(Package* lib_pkg) const {
	if (lib_pkg->get_type() != PackageType::LIBRARY) {
		return true;
	}
	
	for (auto iter = packages.begin(); iter != packages.end(); ++iter) {
		Package* client_pkg = *iter;
		if (client_pkg->is_installed() && client_pkg->has_dependency(lib_pkg)) {
			return true;
		}
	}
	
	return false;
}

bool PackageManager::can_remove_package(Package* target_pkg) const {
	if (target_pkg->is_installed()) {
		return false;
	}
	
	if (target_pkg->get_type() == PackageType::LIBRARY) {
		return !is_library_used(target_pkg);
	}
	
	for (auto iter = packages.begin(); iter != packages.end(); ++iter) {
		Package* dependent_pkg = *iter;
		if (dependent_pkg != target_pkg && dependent_pkg->has_dependency(target_pkg)) {
			return false;
		}
	}
	
	return true;
}

std::vector<Package*> PackageManager::find_unused_libraries() const {
	std::vector<Package*> unused_libs;
	for (auto iter = packages.begin(); iter != packages.end(); ++iter) {
		Package* current_pkg = *iter;
		if (current_pkg->get_type() == PackageType::LIBRARY && 
			current_pkg->is_installed() && 
			!is_library_used(current_pkg)) {
			unused_libs.push_back(current_pkg);
		}
	}
	return unused_libs;
}

void PackageManager::clean_libraries_batch(const std::vector<Package*>& lib_list, std::vector<bool>& status_array, size_t first_idx, size_t last_idx) {
	for (size_t idx = first_idx; idx < last_idx && idx < lib_list.size(); ++idx) {
		if (lib_list[idx]->is_installed()) {
			lib_list[idx]->uninstall();
			status_array[idx] = true;
		}
	}
}

std::vector<Package*> PackageManager::get_packages_by_type(PackageType pkg_type) const {
	std::vector<Package*> matching_packages;
	for (auto iter = packages.begin(); iter != packages.end(); ++iter) {
		Package* current_pkg = *iter;
		if (current_pkg->get_type() == pkg_type) {
			matching_packages.push_back(current_pkg);
		}
	}
	return matching_packages;
}

void PackageManager::list_all_packages() const {
	std::lock_guard<std::recursive_mutex> sync_lock(mutex);
	
	std::cout << "\n=== All Packages (" << get_package_count() << ") ===\n";
	for (auto iter = packages.begin(); iter != packages.end(); ++iter) {
		Package* current_pkg = *iter;
		std::cout << current_pkg->get_id() << " - " << current_pkg->get_name()
				  << " [" << (current_pkg->is_installed() ? "Installed" : "Not Installed") << "]\n";
	}
	std::cout << "Total: " << get_package_count() << " packages\n";
}

void PackageManager::list_installed_packages() const {
	std::lock_guard<std::recursive_mutex> sync_lock(mutex);
	
	std::cout << "\n=== Installed Packages ===\n";
	size_t installed_cnt = 0;
	
	for (auto iter = packages.begin(); iter != packages.end(); ++iter) {
		Package* current_pkg = *iter;
		if (current_pkg->is_installed()) {
			std::cout << current_pkg->get_id() << " - " << current_pkg->get_name() << "\n";
			++installed_cnt;
		}
	}
	
	std::cout << "Total: " << installed_cnt << " packages\n";
}
