/**
*Organization.h:
*Header file for the Organization class.
*
*@author Shaheer Qureshi, Dylan Oliva
*/
#ifndef FINALPROJECT_ORGANIZATION_H
#define FINALPROJECT_ORGANIZATION_H
#include <iostream>
#include <string>
#include <vector>
#include "Attendee.h"


using namespace std;


/**
 * Manages organizations and the master attendee list.
 * Links events to organizations by their event identification numbers.
 */
class Organization {
private:
    string OrganizationName; //Name of the Organization
    int OrganizationMax; //Max capacity for organization
    vector<Organization> OrgBook; //Vector to hold all of Organization
    vector<int> EventEINs;
    vector<Attendee> People; //Used in loading and saving data
    int totalPeople = 0;


public:
    Organization(); //Default constructor
    Organization(string name, int maxCap); //Parameterized constructor
    void CreateOrg(); //Inputs the name and the max capacity the user inputs
    void DeleteOrg(); //Removes the organization the user decides
    void DisplayOrg(); //Display all Organization
    bool HasOrgs() const { return !OrgBook.empty(); }
    void RegisterAttendee();
    void RemoveAttendee();


    // These functions will allow us to grab what we need for functions above. These are the Getters.
    string getOrganizationName() const { return OrganizationName; }
    int getOrganizationMax() const { return OrganizationMax; }


    //This is for vector<int> EventEINs
    int GetOrgCount() const { return OrgBook.size(); }
    void ListOrgs() const;
    void AddEventToOrg(int orgIndex, int ein);


    int getTotalPeople();
    const vector<Attendee>& GetAttendees() const;
    bool RemoveAttendeeByName(const string& name);


    void SaveToFile(ostream& out);
    void LoadFromFile(istream& in);
};


#endif //FINALPROJECT_ORGANIZATION_H



