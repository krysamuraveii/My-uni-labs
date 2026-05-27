#include "non_meta.hpp"
#include "application.hpp"
#include "library.hpp"
#include <stdexcept>

NonMetaPackage::NonMetaPackage(const std::string& id, const std::string& name, const std::string& publisher, const Version& latest_ver) 
	: Package(id, name, publisher, latest_ver) {}

Package* NonMetaPackage::merge(
	const std::vector<Package*>& source_group,
	const std::string& combined_name,
	const std::string& combined_publisher) {

	if (source_group.empty()) {
		return nullptr;
	}

	std::string generated_id = "union_";
	Version terminal_version(0, 0, 0);

	for (const auto* current_pkg : source_group) {
		generated_id += current_pkg->get_id() + "_ref_";
		if (terminal_version < current_pkg->get_latest_version()) {
			terminal_version = current_pkg->get_latest_version();
		}
	}

	auto* merged_result = new ApplicationPackage(generated_id, combined_name, combined_publisher, terminal_version);

	for (const auto* node : source_group) {
		const auto& external_deps = node->get_dependencies();
		for (auto* single_dep : external_deps) {
			bool is_duplicate = false;
			for (auto* internal_dep : merged_result->get_dependencies()) {
				if (internal_dep == single_dep) {
					is_duplicate = true;
					break;
				}
			}
			if (!is_duplicate) {
				merged_result->add_dependency(single_dep);
			}
		}
	}

	return merged_result;
}
