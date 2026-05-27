#include "application.hpp"

PackageType ApplicationPackage::get_type() const {
	return PackageType::APPLICATION;
}

Package* ApplicationPackage::clone() const {
	ApplicationPackage* pkg_copy = new ApplicationPackage(id, name, publisher, latest_version);
	pkg_copy->dependencies = this->dependencies;
	pkg_copy->installed_version = this->installed_version;
	pkg_copy->installed = this->installed;
	return pkg_copy;
}

bool ApplicationPackage::is_user_accessible() const {
	return true;
}
