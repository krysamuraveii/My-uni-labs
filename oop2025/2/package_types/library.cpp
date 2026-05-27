#include "library.hpp"

LibraryPackage::LibraryPackage(const std::string& pkg_id, const std::string& pkg_name, const std::string& pkg_pub, const Version& pkg_ver) 
	: Package(pkg_id, pkg_name, pkg_pub, pkg_ver) {}

PackageType LibraryPackage::get_type() const {
	return PackageType::LIBRARY;
}

Package* LibraryPackage::clone() const {
	LibraryPackage* duplicated_pkg = new LibraryPackage(id, name, publisher, latest_version);
	duplicated_pkg->dependencies = this->dependencies;
	duplicated_pkg->installed_version = this->installed_version;
	duplicated_pkg->installed = this->installed;
	return duplicated_pkg;
}

std::vector<LibraryPackage*> LibraryPackage::split(int count) {
	std::vector<LibraryPackage*> partitioned_libs;
	if (count < 2) {
		return partitioned_libs;
	}

	for (int index = 1; index <= count; ++index) {
		std::string index_str = std::to_string(index);
		std::string sub_id = this->id + "_part" + index_str;
		std::string sub_name = this->name + " Part " + index_str;
		
		LibraryPackage* sub_pkg = new LibraryPackage(sub_id, sub_name, this->publisher, this->latest_version);
		sub_pkg->dependencies = this->dependencies;
		partitioned_libs.push_back(sub_pkg);
	}
	
	return partitioned_libs;
}
