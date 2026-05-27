#include "meta.hpp"

MetaPackage::MetaPackage(const std::string& pkg_id, Package* linked_item) 
	: Package(pkg_id, "", "", Version(0, 0, 0)) {
	this->associated_package = linked_item;
	if (this->associated_package != nullptr) {
		this->name = this->associated_package->get_name() + " (Meta)";
		this->publisher = this->associated_package->get_publisher();
		this->latest_version = this->associated_package->get_latest_version();
	}
}

PackageType MetaPackage::get_type() const {
	return PackageType::META;
}

Package* MetaPackage::clone() const {
	MetaPackage* copy_obj = new MetaPackage(id, associated_package);
	copy_obj->dependencies = this->dependencies;
	copy_obj->installed = this->installed;
	copy_obj->installed_version = this->installed_version;
	return copy_obj;
}

Package* MetaPackage::get_associated_package() const {
	return associated_package;
}

void MetaPackage::set_associated_package(Package* new_link) {
	this->associated_package = new_link;
	if (new_link) {
		this->name = new_link->get_name() + " (Meta)";
		this->publisher = new_link->get_publisher();
		this->latest_version = new_link->get_latest_version();
	}
}

const std::string& MetaPackage::get_name() const {
	static const std::string fallback_str = "";
	if (!associated_package) {
		return fallback_str;
	}
	return name;
}

const std::string& MetaPackage::get_publisher() const {
	static const std::string fallback_str = "";
	return associated_package ? publisher : fallback_str;
}

Version MetaPackage::get_latest_version() const {
	if (associated_package) {
		return associated_package->get_latest_version();
	}
	return Version(0, 0, 0);
}
