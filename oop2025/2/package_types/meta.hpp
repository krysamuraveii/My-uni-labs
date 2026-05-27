#ifndef META_HPP
#define META_HPP

#include "../package/package.hpp"
/**
 * @class MetaPackage
 * @brief Represents a meta package
 * 
 */
class MetaPackage : public Package{
private:
    Package* associated_package;
public:
    /**
     * @brief Construct a new Meta Package object
     * 
     * @param id Unique package identifier
     * @param associated_pkg Package this meta package is linked to
     */
    MetaPackage(const std::string& id, Package* associated_pkg);
    /**
     * @brief Get the type object
     * 
     * @return PackageType 
     */
    PackageType get_type() const override;
    /**
     * @brief Create a deep copy of the meta package
     * 
     * @return std::unique_ptr<Package> 
     */
    Package* clone() const override;
    /**
     * @brief Get the associated package object
     * 
     * @return Package* 
     */
    Package* get_associated_package() const;
    /**
     * @brief Set the associated package object
     * 
     * @param pkg New package to associate with
     */
    void set_associated_package(Package* pkg);
    /**
     * @brief Get the name object
     * 
     * @return const std::string& 
     */
    const std::string& get_name() const;
    /**
     * @brief Get the publisher object
     * 
     * @return const std::string& 
     */
    const std::string& get_publisher() const;
    /**
     * @brief Get the latest version object
     * 
     * @return Version 
     */
    Version get_latest_version() const;
};
#endif
