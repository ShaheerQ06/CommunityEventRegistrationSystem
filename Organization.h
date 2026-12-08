
#ifndef FINALPROJECT_ORGANIZATION_H
#define FINALPROJECT_ORGANIZATION_H
#include <iostream>
#include <string>
#include <vector>
using namespace std;

class Organization {
private:
    string OrganizationName; //Name of the Organization
    int OrganizationMax; //Max capacity for organization
    vector<Organization> OrgBook; //Vector to hold all of Organization

public:
    Organization(); //Default constructor
    Organization(string name, int maxCap); //Parameterized constructor
    void CreateOrg(); //Inputs the name and the max capacity the user inputs
    void DeleteOrg(); //Removes the organization the user decides
    void DisplayOrg(); //Display all Organization

    // These functions will allow us to grab what we need for functions above. These are the Getters. 
    string getOrganizationName() const { return OrganizationName; }
    int getOrganizationMax() const { return OrganizationMax; }
};


#endif //FINALPROJECT_ORGANIZATION_H
