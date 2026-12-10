/**
 * Organization.h: Header file for the Organization class.
 * @author Shaheer Qureshi, Dylan Oliva, Zawad Zaman
 */
#ifndef FINALPROJECT_ORGANIZATION_H
#define FINALPROJECT_ORGANIZATION_H
#include <iostream>
#include <string>
#include <fstream>
#include <vector>
#include "Attendee.h"

using namespace std;

class Organization {
private:
    string OrganizationName; //Name of the Organization
    int OrganizationMax; //Max capacity for organization
    vector<Organization> OrgBook; //Vector to hold all of Organization
    vector<int> EventEINs;
    vector<Attendee> People; //Used in loading and saving data
    int totalPeople = 0;

public:
    // Save and load this class - Zawad
    void Save(ofstream& out) const;
    bool Load(ifstream& in);
    Organization(); //Default constructor
    Organization(string name, int maxCap); //Parameterized constructor
    void CreateOrg(); //Inputs the name and the max capacity the user inputs
    void DeleteOrg(); //Removes the organization the user decides
    void DisplayOrg(); //Display all Organization
    bool HasOrgs() const { return !OrgBook.empty(); }
    void RegisterAttendee();
    void RemoveAttendee();
    void RemoveAttendee(string name);

    // These functions will allow us to grab what we need for functions above. These are the Getters.
    string getOrganizationName() const { return OrganizationName; }
    int getOrganizationMax() const { return OrganizationMax; }

    //This is for vector<int> EventEINs
    int GetOrgCount() const { return OrgBook.size(); }
    void ListOrgs() const;
    void AddEventToOrg(int orgIndex, int ein);
    void RemoveEventFromOrg(int ein);

    int getTotalPeople();
    const vector<Attendee>& GetAttendees() const;


};

#endif //FINALPROJECT_ORGANIZATION_H

