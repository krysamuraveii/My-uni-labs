#ifndef NON_META_HPP
#define NON_META_HPP

#include "../package/package.hpp"
#include <vector>
#include <memory>
/**
 * @class NonMetaPackage
 * @brief Abstract base class for non-meta packages
 * @inherits Package
 * 
 */
class NonMetaPackage : public Package{
protected:
    /**
     * @brief Construct a new Non Meta Package object
     * 
     * 
     * @param id Unique package identifier
     * @param name Human-readable package name
     * @param publisher Package publisher/developer
     * @param latest_ver Latest available version
     */
    NonMetaPackage(const std::string& id, const std::string& name, const std::string& publisher, const Version& latest_ver);
public:
    /**
     * @brief Destroy the Non Meta Package object
     * 
     */
    virtual ~NonMetaPackage() = default;
    /**
     * @brief Merge multiple packages into one
     * 
     * @param packages Vector of pointers to packages to merge
     * @param new_name Name for the merged package
     * @param new_publisher Publisher for the merged package
     * @return std::unique_ptr<Package> 
     * @throws std::invalid_argument if package list is empty
     */
    static Package* merge(
        const std::vector<Package*>& packages,
        const std::string& new_name,
        const std::string& new_publisher);
};

#endif
