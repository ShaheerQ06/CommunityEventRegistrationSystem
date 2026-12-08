/**
 * Organization.h:
 * Header file for the Organization class.
 * @author Final Project Team
 */
#ifndef FINALPROJECT_ORGANIZATION_H
#define FINALPROJECT_ORGANIZATION_H
#include <string>
#include <vector>

// Fixed organization storage and added functions for loading saved records.
/** Stores organization details and manages the organization list. */
class Organization {
private:
    std::string OrganizationName;
    int OrganizationMax;
    std::vector<Organization> OrgBook;
public:
    /** Creates an empty organization list. */
    Organization();
    /**
     * Creates an organization.
     * @param name Organization name.
     * @param maxCap Maximum capacity.
     */
    Organization(std::string name, int maxCap);
    /** Reads and adds an organization. */
    void CreateOrg();
    /** Removes an organization by name. */
    void DeleteOrg();
    /** Displays all organizations. */
    void DisplayOrg() const;
    /** @return Organization name. */
    std::string getOrganizationName() const;
    /** @return Organization capacity. */
    int getOrganizationMax() const;
    /**
     * Adds an organization if its name is unique.
     * @param org Organization record.
     * @return True if added.
     */
    bool addOrg(const Organization& org);
    /** @return Organization records for saving. */
    const std::vector<Organization>& getOrganizations() const;
};
#endif
