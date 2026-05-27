#ifndef APPLICATION_HPP
#define APPLICATION_HPP
#include "../package/package.hpp"
/**
 * @brief Represents an application package
 * @class ApplicationPackage
 * @inherits Package
 * 
 */
class ApplicationPackage : public Package{
public:
/**
 * @brief Construct a new Application Package object
 * 
 * @param id Unique package identifier
 * @param name Human-readable package name
 * @param publisher Package publisher/developer
 * @param latest_ver Latest available version
 */
    ApplicationPackage(const std::string& id, const std::string& name, const std::string& publisher, const Version& latest_ver) : Package(id, name, publisher, latest_ver){}
    /**
     * @brief Get the type object
     * 
     * @return PackageType 
     */
    PackageType get_type() const override;
    /**
     * @brief Create a deep copy of the application package
     * 
     * @return std::unique_ptr<Package> 
     */
    Package* clone() const override;
    /**
     * @brief Check if package is user accessible
     * 
     * @return true always
     * 
     */
    bool is_user_accessible() const;
};
#endif
