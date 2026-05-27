#ifndef LIBRARY_HPP
#define LIBRARY_HPP
#include "../package/package.hpp"
#include <vector>
#include <memory>
/**
 * @class LibraryPackage 
 * @brief Represents a library package
 * 
 */
class LibraryPackage : public Package{
public:
    /**
     * @brief Construct a new Library Package object
     * 
     * @param id Unique package identifier
     * @param name Human-readable package name
     * @param publisher Package publisher/developer
     * @param latest_ver Latest available version
     */
    LibraryPackage(const std::string& id, const std::string& name, const std::string& publisher, const Version& latest_ver);
    /**
     * @brief Get the type object
     * 
     * @return PackageType 
     */
    PackageType get_type() const override;
    /**
     * @brief Create a deep copy of the library package
     * 
     * @return std::unique_ptr<Package> 
     */
    Package* clone() const override;
    /**
     * @brief Split library into multiple parts
     * 
     * @param number Number of parts to split into (2-10)
     * @return std::vector<std::unique_ptr<LibraryPackage>> 
     */
    std::vector<LibraryPackage*> split(int number);
};
#endif
