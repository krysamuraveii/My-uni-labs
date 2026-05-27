#ifndef PACKAGE_HPP
#define PACKAGE_HPP

#include <string>
#include <vector>
#include <memory>
/**
 * @brief Enumeration of package types
 * @enum PackageType
 */
enum class PackageType{
    APPLICATION,
    LIBRARY,
    META
};
/**
 * @brief Software version structure
 * @struct Version
 */
struct Version{
    int major;
    int minor;
    int patch;
    /**
     * @brief Construct a new Version object
     * 
     * @param maj Major version (default 0)
     * @param min Minor version (default 0)
     * @param pat Patch version (default 0)
     */
    Version(int maj = 0, int min = 0, int pat = 0): major(maj), minor(min), patch(pat){}
    /**
     * @brief Less-than comparison operator
     * 
     * @param other Version to compare with
     * @return true if this version is less than other
     * @return false otherwwise
     */
    bool operator<(const Version& other) const;
    /**
     * @brief Equality comparison operator
     * 
     * @param other Version to compare with
     * @return true if versions are equal
     * @return false otherwise
     */
    bool operator==(const Version& other) const;
    /**
     * @brief Convert version to string representation
     * 
     * @return std::string in format "major.minor.patch"
     */
    std::string tostring() const;

};
class ApplicationPackage;
class LibraryPackage;
class MetaPackage;
/**
 * @brief Abstract base class for all package types
 * @class Package
 * 
 */
class Package{
protected:
    std::string id;
    std::string name;
    std::string publisher;
    bool installed;
    Version installed_version;
    Version latest_version;
    std::vector<Package*> dependencies;
public:
/**
 * @brief Construct a new Package object
 * 
 * @param id Unique package identifier
 * @param name Human-readable package name
 * @param publisher Package publisher/developer
 * @param latest_ver Latest available version
 */
    Package(const std::string& id, const std::string& name, const std::string& publisher, const Version& latest_ver): id(id), name(name), publisher(publisher), installed(false), installed_version(0,0,0), latest_version(latest_ver){}
    /**
     * @brief Destroy the Package object
     * 
     */
    virtual ~Package() = default;
    /**
     * @brief Get the type object
     * 
     * @return PackageType 
     */
    virtual PackageType get_type() const = 0;
    /**
     * @brief Create a deep copy of the package
     * 
     * @return std::unique_ptr<Package> 
     */
    virtual Package* clone() const = 0;
    /**
     * @brief Install the package
     * 
     * @return true if installation successful
     * @return false otherwise
     */
    bool install();
    /**
     * @brief Uninstall the package
     * 
     * @return true if uninstallation successful
     * @return false otherwise
     */
    bool uninstall();
    /**
     * @brief Update package to latest version
     * 
     * @return true if update successful
     * @return false otherwise
     */
    bool update();
    /**
     * @brief Add a dependency to this package
     * 
     * @param dep Pointer to dependency package
     */
    void add_dependency(Package* dep);
    /**
     * @brief Remove a dependency from this package
     * 
     * @param dep Pointer to dependency package
     */
    void remove_dependency(Package* dep);
    /**
     * @brief Check if package has specific dependency
     * 
     * @param dep Dependency to check for
     * @return true if package has the dependency
     * @return false otherwise
     */
    bool has_dependency(Package* dep) const;
    /**
     * @brief Get the id object
     * 
     * @return const std::string& 
     */
    const std::string& get_id() const { return id;}
    /**
     * @brief Get the name object
     * 
     * @return const std::string& 
     */
    const std::string& get_name() const { return name;}
    /**
     * @brief Get the publisher object
     * 
     * @return const std::string& 
     */
    const std::string& get_publisher() const { return publisher;}
    /**
     * @brief check if package installed
     * 
     * @return true 
     * @return false 
     */
    bool is_installed() const { return installed;}
    /**
     * @brief Get the installed version object
     * 
     * @return Version 
     */
    Version get_installed_version() const { return installed_version;}
    /**
     * @brief Get the latest version object
     * 
     * @return Version 
     */
    Version get_latest_version() const { return latest_version;}
    /**
     * @brief Get the dependencies object
     * 
     * @return const std::vector<Package*>& 
     */
    const std::vector<Package*>& get_dependencies() const {return dependencies;}
    /**
     * @brief Get the dependencies count object
     * 
     * @return size_t 
     */
    size_t get_dependencies_count() const { return dependencies.size();}
    /**
     * @brief Set the latest version object
     * 
     * @param version 
     */
    void set_latest_version(const Version& version) { latest_version = version;}
    /**
     * @brief Set the installed object
     * 
     * @param status 
     */
    void set_installed(bool status) { installed = status;}
    static Package* create_package(
            PackageType type,
            const std::string& id,
            const std::string& name,
            const std::string& publisher,
            const Version& version,
            Package* associatedPackage = nullptr);
};
#endif
