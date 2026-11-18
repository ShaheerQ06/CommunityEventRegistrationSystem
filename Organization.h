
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

public:
    Organization(); //Default constructor
    Organization(string name, int maxCap);
    void CreateOrg(string Name, int Max); //Inputs the name and the max capacity the user inputs
    void DeleteOrg(); //Removes the organization the user decides
    string getOrganizationName(); //Showcases the Organization
    int getOrganizationMax(); //Showcase the Max
    void DisplayOrg(); //Display all Organization 
};


#endif //FINALPROJECT_ORGANIZATION_H
