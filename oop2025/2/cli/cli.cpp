#include "cli.hpp"
#include <iostream>
#include <sstream>
#include <limits>
#include <cstdlib>

#ifdef _WIN32
	#define CLEAR_SCREEN "cls"
#else
	#define CLEAR_SCREEN "clear"
#endif

PackageManagerCLI::PackageManagerCLI() 
	: manager(new PackageManager()), running(true) 
{}

void PackageManagerCLI::run() {
	while (running) {
		clear_screen();
		show_header();
		show_menu();
		
		std::cout << "\nSelect option: ";
		int user_choice;
		std::cin >> user_choice;
		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
		
		clear_screen();
		show_header();
		
		try {
			switch (user_choice) {
				case 1:  handle_install(); break;
				case 2:  handle_uninstall(); break;
				case 3:  handle_clean(); break;
				case 4:  handle_update(); break;
				case 5:  handle_add_package(); break;
				case 6:  handle_remove_package(); break;
				case 7:  handle_package_info(); break;
				case 8:  handle_split_library(); break;
				case 9:  handle_merge_packages(); break;
				case 10: handle_list_all(); break;
				case 11: handle_list_installed(); break;
				case 0: 
					running = false;
					std::cout << "Goodbye!\n";
					break;
				default:
					std::cout << "Invalid option!\n";
					wait_for_enter();
			}
		} catch (const std::exception& error) {
			std::cout << "Error: " << error.what() << "\n";
			wait_for_enter();
		}
	}
}

void PackageManagerCLI::show_menu() const {
	std::cout << "\n=== Package Manager ===\n";
	std::cout << "1. Install Package\n";
	std::cout << "2. Uninstall Package\n";
	std::cout << "3. Clean Unused Libraries\n";
	std::cout << "4. Global Update\n";
	std::cout << "5. Add Package to Repository\n";
	std::cout << "6. Remove Package from Repository\n";
	std::cout << "7. Show Package Info\n";
	std::cout << "8. Split Library\n";
	std::cout << "9. Merge Packages\n";
	std::cout << "10. List All Packages\n";
	std::cout << "11. List Installed Packages\n";
	std::cout << "0. Exit\n";
}

void PackageManagerCLI::show_header() const {
	std::cout << "========================================\n";
	std::cout << "       PACKAGE MANAGER SYSTEM\n";
	std::cout << "========================================\n";
	std::cout << "Total packages: " << manager->get_package_count() << "\n";
}

void PackageManagerCLI::clear_screen() const {
	system(CLEAR_SCREEN);
}

void PackageManagerCLI::wait_for_enter() const {
	std::cout << "\nPress Enter to continue...";
	std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

void PackageManagerCLI::handle_install() {
	std::cout << "\n=== Install Package ===\n";
	
	std::string target_id = get_user_input("Enter package ID: ");
	
	if (manager->install_package(target_id)) {
		std::cout << "Package installed successfully!\n";
	} else {
		std::cout << "Failed to install package.\n";
	}
	
	wait_for_enter();
}

void PackageManagerCLI::handle_uninstall() {
	std::cout << "\n=== Uninstall Package ===\n";
	
	std::string target_id = get_user_input("Enter package ID: ");
	bool cleanup_flag = get_yes_no_input("Remove unused libraries? (y/n): ");
	
	if (manager->uninstall_package(target_id, cleanup_flag)) {
		std::cout << "Package uninstalled successfully!\n";
	} else {
		std::cout << "Failed to uninstall package.\n";
	}
	
	wait_for_enter();
}

void PackageManagerCLI::handle_clean() {
	std::cout << "\n=== Clean Unused Libraries ===\n";
	std::cout << "Cleaning unused libraries (multithreaded)...\n";
	
	manager->clean_unused_libraries();
	
	wait_for_enter();
}

void PackageManagerCLI::handle_update() {
	std::cout << "\n=== Global Update ===\n";
	
	manager->global_update();
	
	wait_for_enter();
}

void PackageManagerCLI::handle_add_package() {
	std::cout << "\n=== Add Package to Repository ===\n";
	
	std::cout << "Package types:\n";
	std::cout << "1. Application\n";
	std::cout << "2. Library\n";
	std::cout << "3. Meta Package\n";
	
	int pkg_type = get_int_input("Select type (1-3): ", 1, 3);
	
	std::string pkg_id = get_user_input("Enter package ID: ");
	std::string pkg_name = get_user_input("Enter package name: ");
	std::string pkg_publisher = get_user_input("Enter publisher: ");
	std::string version_input = get_user_input("Enter latest version (e.g., 1.0.0): ");
	
	Version parsed_version = parse_version(version_input);
	if (parsed_version.major == -1) {
		std::cout << "Invalid version format!\n";
		wait_for_enter();
		return;
	}
	
	Package* created_pkg = nullptr;
	
	switch (pkg_type) {
		case 1:
			created_pkg = new ApplicationPackage(pkg_id, pkg_name, pkg_publisher, parsed_version);
			break;
		case 2:
			created_pkg = new LibraryPackage(pkg_id, pkg_name, pkg_publisher, parsed_version);
			break;
		case 3: {
			std::string assoc_id = get_user_input("Enter associated package ID: ");
			Package* assoc_pkg = manager->find_package(assoc_id);
			if (!assoc_pkg) {
				std::cout << "Target package not found!\n";
				wait_for_enter();
				return;
			}
			created_pkg = new MetaPackage(pkg_id, assoc_pkg);
			break;
		}
	}

	if (!created_pkg) {
		std::cout << "Failed to create package!\n";
		wait_for_enter();
		return;
	}
	
	while (get_yes_no_input("Add dependency? (y/n): ")) {
		std::string dep_id = get_user_input("Enter dependency package ID: ");
		Package* dep_pkg = manager->find_package(dep_id);
		if (dep_pkg) {
			created_pkg->add_dependency(dep_pkg);
			std::cout << "Dependency added.\n";
		} else {
			std::cout << "Package not found!\n";
		}
	}
	
	if (manager->add_package_to_repository(created_pkg)) {
		std::cout << "Package added to repository successfully!\n";
	} else {
		std::cout << "Failed to add package (possible cycle detected)!\n";
		delete created_pkg;
	}
	
	wait_for_enter();
}

void PackageManagerCLI::handle_remove_package() {
	std::cout << "\n=== Remove Package from Repository ===\n";
	
	std::string target_id = get_user_input("Enter package ID: ");
	
	if (manager->remove_package_from_repository(target_id)) {
		std::cout << "Package removed from repository successfully!\n";
	} else {
		std::cout << "Failed to remove package (may be installed or have dependents)!\n";
	}
	
	wait_for_enter();
}

void PackageManagerCLI::handle_package_info() {
	std::cout << "\n=== Package Information ===\n";
	
	std::string target_id = get_user_input("Enter package ID: ");
	
	std::string details = manager->get_package_info(target_id);
	std::cout << "\n" << details << "\n";
	
	wait_for_enter();
}

void PackageManagerCLI::handle_split_library() {
	std::cout << "\n=== Split Library ===\n";
	
	std::string lib_id = get_user_input("Enter library ID: ");
	int split_count = get_int_input("Enter number of parts (2-10): ", 2, 10);
	
	if (manager->split_library(lib_id, split_count)) {
		std::cout << "Library split successfully!\n";
	} else {
		std::cout << "Failed to split library.\n";
	}
	
	wait_for_enter();
}

void PackageManagerCLI::handle_merge_packages() {
	std::cout << "\n=== Merge Packages ===\n";
	
	std::vector<std::string> selected_ids;
	
	while (true) {
		std::string current_id = get_user_input("Enter package ID (or 'done' to finish): ");
		if (current_id == "done") {
			break;
		}
		
		if (manager->find_package(current_id)) {
			selected_ids.push_back(current_id);
			std::cout << "Package added. Total: " << selected_ids.size() << "\n";
		} else {
			std::cout << "Package not found!\n";
		}
	}
	
	if (selected_ids.size() < 2) {
		std::cout << "Need at least 2 packages to merge!\n";
		wait_for_enter();
		return;
	}
	
	std::string merged_name = get_user_input("Enter name for merged package: ");
	std::string merged_publisher = get_user_input("Enter publisher for merged package: ");
	
	Package* result_pkg = manager->merge_packages(selected_ids, merged_name, merged_publisher);
	if (result_pkg) {
		if (manager->add_package(std::move(result_pkg))) {
			std::cout << "Packages merged successfully!\n";
		} else {
			std::cout << "Failed to add merged package.\n";
		}
	} else {
		std::cout << "Failed to merge packages.\n";
	}
	
	wait_for_enter();
}

void PackageManagerCLI::handle_list_all() {
	manager->list_all_packages();
	wait_for_enter();
}

void PackageManagerCLI::handle_list_installed() {
	manager->list_installed_packages();
	wait_for_enter();
}

std::string PackageManagerCLI::get_user_input(const std::string& prompt) const {
	std::string user_response;
	std::cout << prompt;
	std::getline(std::cin, user_response);
	return user_response;
}

int PackageManagerCLI::get_int_input(const std::string& prompt, int min_val, int max_val) const {
	int numeric_value;
	while (true) {
		std::cout << prompt;
		std::cin >> numeric_value;
		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
		
		if (numeric_value >= min_val && numeric_value <= max_val) {
			return numeric_value;
		}
		std::cout << "Please enter a value between " << min_val << " and " << max_val << ".\n";
	}
}

bool PackageManagerCLI::get_yes_no_input(const std::string& prompt) const {
	char user_choice;
	while (true) {
		std::cout << prompt;
		std::cin >> user_choice;
		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
		
		user_choice = std::tolower(user_choice);
		if (user_choice == 'y' || user_choice == 'n') {
			return user_choice == 'y';
		}
		std::cout << "Please enter 'y' or 'n'.\n";
	}
}

Version PackageManagerCLI::parse_version(const std::string& version_str) const {
	std::istringstream stream(version_str);
	std::string token;
	std::vector<int> version_parts;
	
	while (std::getline(stream, token, '.')) {
		try {
			version_parts.push_back(std::stoi(token));
		} catch (...) {
			return Version(-1, -1, -1);
		}
	}
	
	if (version_parts.size() == 3) {
		return Version(version_parts[0], version_parts[1], version_parts[2]);
	}
	
	return Version(-1, -1, -1);
}
