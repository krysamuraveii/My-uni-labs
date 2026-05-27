#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>
#include <memory>
#include "package.hpp"
#include "../package_types/application.hpp"
#include "../package_types/meta.hpp"
#include "../package_types/library.hpp"

bool Version::operator<(const Version& target_ver) const {
	if (major != target_ver.major) {
		return major < target_ver.major;
	}
	
	if (minor == target_ver.minor) {
		return patch < target_ver.patch;
	}
	
	return minor < target_ver.minor;
}

bool Version::operator==(const Version& target_ver) const {
	bool is_equal = (major == target_ver.major) && 
	                (minor == target_ver.minor) && 
	                (patch == target_ver.patch);
	return is_equal;
}

std::string Version::tostring() const {
	std::string formatted_v = std::to_string(major);
	formatted_v += "." + std::to_string(minor) + "." + std::to_string(patch);
	return formatted_v;
}

bool Package::install() {
	if (this->installed) {
		return false;
	}
	
	this->installed = true;
	this->installed_version = this->latest_version;
	return true;
}

bool Package::uninstall() {
	if (this->installed) {
		this->installed = false;
		this->installed_version = Version(0, 0, 0);
		return true;
	}
	
	return false;
}

bool Package::update() {
	if (!installed || (installed_version == latest_version)) {
		return false;
	}
	
	installed_version = latest_version;
	return true;
}

void Package::add_dependency(Package* new_dep) {
	bool explicit_exists = false;
	
	for (auto* current_ptr : dependencies) {
		if (current_ptr == new_dep) {
			explicit_exists = true;
			break;
		}
	}
	
	if (!explicit_exists) {
		dependencies.push_back(new_dep);
	}
}
void Package::remove_dependency(Package* dep) {
	auto current_it = dependencies.begin();
	while (current_it != dependencies.end()) {
		if (*current_it == dep) {
			dependencies.erase(current_it);
			return;
		}
		++current_it;
	}
}

bool Package::has_dependency(Package* dep) const {
	bool found_match = false;
	for (const auto& item_ptr : dependencies) {
		if (item_ptr == dep) {
			found_match = true;
			break;
		}
	}
	return found_match;
}

Package* Package::create_package(
	PackageType type,
	const std::string& id,
	const std::string& name,
	const std::string& publisher,
	const Version& version,
	Package* associatedPackage) {
	
	if (type == PackageType::APPLICATION) {
		return new ApplicationPackage(id, name, publisher, version);
	} 
	
	if (type == PackageType::LIBRARY) {
		return new LibraryPackage(id, name, publisher, version);
	}

	if (type == PackageType::META) {
		if (!associatedPackage) {
			throw std::invalid_argument("Meta package requires associated package");
		}
		return new MetaPackage(id, associatedPackage);
	}

	throw std::invalid_argument("Unknown package type");
}
