/**
 * Organization.cpp:
 * Implementation file for the Organization class.
 * @author Final Project Team
 */
#include "Organization.h"
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <algorithm>
using namespace std;

/** Creates an empty organization list. */
Organization::Organization() : OrganizationMax(0) {}
/**
 * Creates an organization with valid details.
 * @param name Organization name.
 * @param maxCap Maximum capacity.
 */
Organization::Organization(string name, int maxCap)
    : OrganizationName(name), OrganizationMax(maxCap) {
    if (name.find_first_not_of(" \t\r\n") == string::npos || maxCap <= 0)
        throw invalid_argument("Invalid organization name or capacity.");
}
/**
 * Adds a record without copying its organization list.
 * @param org Organization to add.
 * @return True if added.
 */
bool Organization::addOrg(const Organization& org) {
    if (org.getOrganizationName().empty() || org.getOrganizationMax() <= 0) return false;
    for (const Organization& item : OrgBook)
        if (item.getOrganizationName() == org.getOrganizationName()) return false;
    OrgBook.emplace_back(org.getOrganizationName(), org.getOrganizationMax());
    return true;
}
/** Reads one organization and checks the input. */
void Organization::CreateOrg() {
    string name, line;
    int maxCap;
    char extra;
    cout << "Enter organization name: ";
    if (!getline(cin >> ws, name)) return;
    cout << "Enter maximum capacity: ";
    if (!getline(cin, line)) return;
    istringstream input(line);
    if (!(input >> maxCap) || (input >> extra)) {
        cout << "Invalid capacity.\n";
        return;
    }
    try {
        if (addOrg(Organization(name, maxCap))) cout << "Organization added.\n";
        else cout << "Organization already exists.\n";
    } catch (const invalid_argument& error) {
        cout << error.what() << '\n';
    }
}
/** Removes the selected organization. */
void Organization::DeleteOrg() {
    string name;
    cout << "Enter organization name: ";
    if (!getline(cin >> ws, name)) return;
    for (auto it = OrgBook.begin(); it != OrgBook.end(); ++it) {
        if (it->getOrganizationName() == name) {
            OrgBook.erase(it);
            cout << "Organization removed.\n";
            return;
        }
    }
    cout << "Organization not found.\n";
}
/** Displays the organization list. */
void Organization::DisplayOrg() const {
    if (OrgBook.empty()) cout << "No organizations to display.\n";
    for (const Organization& org : OrgBook)
        cout << org.getOrganizationName() << " | Capacity: " << org.getOrganizationMax() << '\n';
}
/** @return Organization name. */
string Organization::getOrganizationName() const { return OrganizationName; }
/** @return Maximum capacity. */
int Organization::getOrganizationMax() const { return OrganizationMax; }
/** @return All organization records. */
const vector<Organization>& Organization::getOrganizations() const { return OrgBook; }
