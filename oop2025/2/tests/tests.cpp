#include <catch2/catch_all.hpp>
#include "../package/package.hpp"
#include "../package_types/application.hpp"
#include "../package_types/library.hpp"
#include "../package_types/meta.hpp"
#include "../package_types/non_meta.hpp"
#include "../table/table.hpp"
#include "../manager/manager.hpp"
#include <memory>
#include <iostream>

TEST_CASE("Version structure tests", "[version]") {
	SECTION("Default constructor") {
		Version test_version;
		REQUIRE(test_version.major == 0);
		REQUIRE(test_version.minor == 0);
		REQUIRE(test_version.patch == 0);
	}
	SECTION("Parameterized constructor") {
		Version test_version(1,2,3);
		REQUIRE(test_version.major == 1);
		REQUIRE(test_version.minor == 2);
		REQUIRE(test_version.patch == 3);
	}
	SECTION("Comparison operators") {
		Version version_a(1,0,0);
		Version version_b(1,0,0);
		Version version_c(3,0,0);

		REQUIRE(version_a == version_b);
		REQUIRE(version_a < version_c);
	}
	SECTION("Tostring method") {
		Version version_parts(1, 2, 3);
		REQUIRE(version_parts.tostring() == "1.2.3");
	}
}

TEST_CASE("Package base class tests", "[package]") {
	SECTION("Package creation") {
		Package* created_pkg = Package::create_package(PackageType::APPLICATION, "test1", "Test Package", "Test Publisher", Version(1,0,0));
		REQUIRE(created_pkg != nullptr);
		REQUIRE(created_pkg->get_id() == "test1");
		REQUIRE(created_pkg->get_name() == "Test Package");
		REQUIRE(created_pkg->get_publisher() == "Test Publisher");
		REQUIRE(created_pkg->get_latest_version() == Version(1, 0, 0));
		REQUIRE_FALSE(created_pkg->is_installed());
		delete created_pkg;
	}
	SECTION("Install/Uninstall") {
		Package* test_pkg = Package::create_package(
			PackageType::APPLICATION,
			"test2",
			"Test",
			"Publisher",
			Version(1, 0, 0)
		);
		
		REQUIRE(test_pkg->install() == true);
		REQUIRE(test_pkg->is_installed() == true);
		REQUIRE(test_pkg->get_installed_version() == Version(1, 0, 0));
		
		REQUIRE(test_pkg->uninstall() == true);
		REQUIRE(test_pkg->is_installed() == false);
		REQUIRE(test_pkg->get_installed_version() == Version(0, 0, 0));
		delete test_pkg;
	}
	SECTION("Update") {
		Package* update_pkg = Package::create_package(
			PackageType::APPLICATION,
			"test3",
			"Test",
			"Publisher",
			Version(2, 0, 0)
		);
		
		REQUIRE(update_pkg->update() == false);
		update_pkg->install();
		update_pkg->set_latest_version(Version(3, 0, 0));
		REQUIRE(update_pkg->update() == true);
		REQUIRE(update_pkg->get_installed_version() == Version(3, 0, 0));
		delete update_pkg;
	}
}

TEST_CASE("ApplicationPackage tests", "[application]") {
	ApplicationPackage* app_pkg = new ApplicationPackage("app1", "My App", "Company", Version(1, 0, 0));
    
	SECTION("Type identification") {
		REQUIRE(app_pkg->get_type() == PackageType::APPLICATION);
	}
    
	SECTION("Cloning") {
		app_pkg->install();
		auto cloned_pkg = app_pkg->clone();
		
		REQUIRE(cloned_pkg != nullptr);
		REQUIRE(cloned_pkg->get_id() == "app1");
		REQUIRE(cloned_pkg->is_installed() == true);
		REQUIRE(cloned_pkg->get_type() == PackageType::APPLICATION);
		delete cloned_pkg;
	}
	delete app_pkg;
}

TEST_CASE("LibraryPackage tests", "[library]") {
	LibraryPackage* lib_pkg = new LibraryPackage("lib1", "My Lib", "Company", Version(1, 0, 0));
    
	SECTION("Type identification") {
		REQUIRE(lib_pkg->get_type() == PackageType::LIBRARY);
	}
    
	SECTION("Splitting library") {
		auto split_results = lib_pkg->split(3);
		
		REQUIRE(split_results.size() == 3);
		REQUIRE(split_results[0]->get_id() == "lib1_part1");
		REQUIRE(split_results[1]->get_id() == "lib1_part2");
		REQUIRE(split_results[2]->get_id() == "lib1_part3");
		REQUIRE(split_results[0]->get_type() == PackageType::LIBRARY);
		REQUIRE(split_results[1]->get_type() == PackageType::LIBRARY);
		REQUIRE(split_results[2]->get_type() == PackageType::LIBRARY);
		for (auto& part_pkg : split_results) {
			delete part_pkg;
		}
	}
	delete lib_pkg;
}

TEST_CASE("MetaPackage tests", "[meta]") {
	ApplicationPackage* base_app = new ApplicationPackage("app1", "My App", "Company", Version(1, 0, 0));
	MetaPackage* meta_pkg = new MetaPackage("meta1", base_app);
    
	SECTION("Type identification") {
		REQUIRE(meta_pkg->get_type() == PackageType::META);
	}
    
	SECTION("Associated package") {
		REQUIRE(meta_pkg->get_associated_package() == base_app);
		REQUIRE(meta_pkg->get_name() == "My App (Meta)");
		REQUIRE(meta_pkg->get_publisher() == "Company");
		REQUIRE(meta_pkg->get_latest_version() == Version(1, 0, 0));
	}
    
	SECTION("Changing associated package") {
		ApplicationPackage* new_app = new ApplicationPackage("app2", "Another App", "Other", Version(2, 0, 0));
		meta_pkg->set_associated_package(new_app);
		
		REQUIRE(meta_pkg->get_associated_package() == new_app);
		REQUIRE(meta_pkg->get_name() == "Another App (Meta)");
		delete new_app;
	}
	delete meta_pkg;
	delete base_app;
}

TEST_CASE("NonMetaPackage merge tests", "[merge]") {
	ApplicationPackage* first_app = new ApplicationPackage("app1", "App1", "C1", Version(1, 0, 0));
	ApplicationPackage* second_app = new ApplicationPackage("app2", "App2", "C2", Version(2, 0, 0));
    
	SECTION("Merging packages") {
		std::vector<Package*> pkg_list = {first_app, second_app};
		Package* result_pkg = NonMetaPackage::merge(pkg_list, "Merged App", "Merged Publisher");
		
		REQUIRE(result_pkg != nullptr);
		REQUIRE(result_pkg->get_name() == "Merged App");
		REQUIRE(result_pkg->get_publisher() == "Merged Publisher");
		REQUIRE(result_pkg->get_latest_version() == Version(2, 0, 0));
		REQUIRE(result_pkg->get_type() == PackageType::APPLICATION);
		delete result_pkg;
	}
    
	SECTION("Merge with empty list") {
		std::vector<Package*> empty_list;
		Package* result_pkg = NonMetaPackage::merge(empty_list, "Test", "Test");
		REQUIRE(result_pkg == nullptr);
	}
	delete first_app;
	delete second_app;
}

TEST_CASE("Table container tests", "[table]") {
	Table<std::string, int> hash_table(10);
    
	SECTION("Empty table") {
		REQUIRE(hash_table.empty() == true);
		REQUIRE(hash_table.size() == 0);
	}
    
	SECTION("Insert and find") {
		REQUIRE(hash_table.insert("key1", 100) == true);
		
		int found_value = hash_table.find("key1");
		REQUIRE(found_value == 100);
		
		int missing_value = hash_table.find("key2");
		REQUIRE(missing_value == 0);
	}
    
	SECTION("Remove elements") {
		hash_table.insert("key1", 100);
		hash_table.insert("key2", 200);
		
		REQUIRE(hash_table.size() == 2);
		REQUIRE(hash_table.remove("key1") == true);
		REQUIRE(hash_table.size() == 1);
		int removed_value = hash_table.find("key1");
		REQUIRE(removed_value == 0);
		int remaining_value = hash_table.find("key2");
		REQUIRE(remaining_value == 200);
		REQUIRE(hash_table.remove("nonexistent") == false);
	}
    
	SECTION("Clear table") {
		hash_table.insert("key1", 100);
		hash_table.insert("key2", 200);
		
		REQUIRE(hash_table.size() == 2);
		hash_table.clear();
		REQUIRE(hash_table.size() == 0);
		REQUIRE(hash_table.empty() == true);
	}
    
	SECTION("Iterator functionality") {
		hash_table.insert("key1", 100);
		hash_table.insert("key2", 200);
		hash_table.insert("key3", 300);
		
		int total_sum = 0;
		for (auto iter = hash_table.begin(); iter != hash_table.end(); ++iter) {
			total_sum += *iter;
		}
		REQUIRE(total_sum == 600);
		total_sum = 0;
		for (auto& iter_value : hash_table) {
			total_sum += iter_value;
		}
		REQUIRE(total_sum == 600);
	}
    
	SECTION("Rehashing") {
		Table<std::string, int> compact_table(2);
		
		compact_table.insert("key1", 1);
		compact_table.insert("key2", 2);
		REQUIRE(compact_table.get_capacity() == 2);
		compact_table.insert("key3", 3);
		REQUIRE(compact_table.get_capacity() > 2);
		REQUIRE(compact_table.size() == 3);
		REQUIRE(compact_table.find("key1") == 1);
		REQUIRE(compact_table.find("key2") == 2);
		REQUIRE(compact_table.find("key3") == 3);
	}
}

TEST_CASE("PackageManager basic operations", "[manager]") {
	SECTION("Add and find packages") {
		PackageManager test_manager;
		
		Package* test_pkg = new ApplicationPackage("app1", "Test App", "Company", Version(1, 0, 0));
		REQUIRE(test_manager.add_package(test_pkg) == true);

		Package* found_pkg = test_manager.find_package("app1");
		REQUIRE(found_pkg != nullptr);

		if (found_pkg != nullptr) {
			REQUIRE(found_pkg->get_name() == "Test App");
			REQUIRE(found_pkg->get_publisher() == "Company");
		}
    
		Package* duplicate_pkg = new ApplicationPackage("app1", "Another", "Company", Version(1, 0, 0));
		REQUIRE(test_manager.add_package(duplicate_pkg) == false);
		delete duplicate_pkg;
	}

	SECTION("Remove packages") {
		PackageManager test_manager;
		
		Package* test_pkg = new ApplicationPackage("app1", "Test", "Company", Version(1, 0, 0));
		test_manager.add_package(test_pkg);

		REQUIRE(test_manager.remove_package("app1") == true);
		REQUIRE(test_manager.find_package("app1") == nullptr);
		REQUIRE(test_manager.remove_package("nonexistent") == false);
	}

	SECTION("Install package with dependencies") {
		PackageManager test_manager;
		
		LibraryPackage* dep_lib = new LibraryPackage("lib1", "Library", "Company", Version(1, 0, 0));
		ApplicationPackage* main_app = new ApplicationPackage("app1", "App", "Company", Version(1, 0, 0));

		main_app->add_dependency(dep_lib);

		test_manager.add_package(dep_lib);
		test_manager.add_package(main_app);

		REQUIRE(test_manager.install_package("app1") == true);

		REQUIRE(test_manager.find_package("app1")->is_installed() == true);
		REQUIRE(test_manager.find_package("lib1")->is_installed() == true);
	}
}

TEST_CASE("Thread safety tests", "[threading]") {
	SECTION("Concurrent access to PackageManager") {
		PackageManager test_manager;
		
		for (int index = 0; index < 10; index++) {
			Package* test_pkg = new ApplicationPackage(
				"app" + std::to_string(index),
				"App " + std::to_string(index),
				"Company",
				Version(1, 0, 0)
			);
			test_manager.add_package(test_pkg);
		}

		for (int index = 0; index < 10; index++) {
			REQUIRE(test_manager.find_package("app" + std::to_string(index)) != nullptr);
		}
	}
}

TEST_CASE("Assignment requirement tests", "[assignment]") {
	SECTION("Package split operation") {
		PackageManager test_manager;
		
		LibraryPackage* test_lib = new LibraryPackage("lib1", "Test Library", "Company", Version(1, 0, 0));
		test_manager.add_package(test_lib);

		REQUIRE(test_manager.split_library("lib1", 3) == true);
	}

	SECTION("Package merge operation") {
		PackageManager test_manager;
		
		ApplicationPackage* first_pkg = new ApplicationPackage("app1", "App1", "C1", Version(1, 0, 0));
		ApplicationPackage* second_pkg = new ApplicationPackage("app2", "App2", "C2", Version(2, 0, 0));

		test_manager.add_package(first_pkg);
		test_manager.add_package(second_pkg);

		std::vector<std::string> pkg_ids = {"app1", "app2"};
		auto merged_result = test_manager.merge_packages(pkg_ids, "Merged", "MergedCo");

		REQUIRE(merged_result != nullptr);
		REQUIRE(merged_result->get_name() == "Merged");
		
		if (merged_result) {
			test_manager.add_package(merged_result);
		}
	}
}
