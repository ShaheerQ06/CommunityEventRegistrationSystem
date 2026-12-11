/**
*Organization.cpp:
*Implementation file for the Organization class.
*
*@author Shaheer Qureshi, Dylan Oliva, Zawad Zaman
*/
#include "Organization.h"
#include "DataIO.h"
#include <iostream>
#include <string>
#include <vector>
#include "Attendee.h"
#include "EventManager.h"
using namespace std;

/** Initializes organization information. */
Organization::Organization() { //default constructor
   OrganizationName = "";
   OrganizationMax = 0;
   totalPeople = 0;
}
/** Initializes organization information. */
Organization::Organization(string name, int maxCap) { //Paramterized constructor
   OrganizationName = name;
   OrganizationMax = maxCap;
   totalPeople = 0;
}
/** Creates an organization. */
void Organization::CreateOrg() {
   int user_input;
   do {
       string name;
       int maxCap;
       cout << "Enter the name of the Organization: " << endl;
       getline(cin >> ws, name);
       cout << "Enter the max capacity of the organization: " << endl;
       if (!ReadInput(maxCap)) return;
       if (maxCap <= 0) { cout << "Invalid capacity." << endl; return; }
        for (size_t i = 0; i < OrgBook.size(); i++) {
            if (OrgBook[i].getOrganizationName() == name) {
                cout << "Organization already exists." << endl; return;
            }
        }
        Organization newOrg(name, maxCap); // Create a temporary object and push it into our vector
       OrgBook.push_back(newOrg); //Push the new Organization we need to our vault OrgBook. Our vault is inside Organzation.h file
       do {
           cout << "Do you wish to continue adding organizations?" << endl;
           cout << "1. Yes\n2. No " << endl;
           if (!ReadInput(user_input)) return;
           if (user_input != 1 && user_input != 2) {
               cout << "Please enter a valid input." << endl;
           }
       }while (user_input != 1 && user_input != 2); //Error handling and checking
   } while (user_input != 2);
}
/** Removes an organization with no linked records. */
void Organization::DeleteOrg() {
   if (OrgBook.empty()) { //If our vault OrgBook is empty then you can't delete any organization
       cout << "No organizations to delete." << endl;
       return;
   }
   string targetName;
   cout << "Enter the name of the Organization you want to remove: " << endl;
   getline(cin >> ws, targetName); //Includes white space in input
   for (auto i = OrgBook.begin(); i != OrgBook.end(); ++i) { // Search through the vector using iterators
       if (i->getOrganizationName() == targetName) { //Instead of EIN you type in the name of the Organzation you want deleted
           if (!i->EventEINs.empty()) { cout << "Organization still has events." << endl; return; }
            for (size_t j = 0; j < People.size(); j++) {
                if (People[j].getOrganizationName() == targetName) {
                    cout << "Organization still has attendees." << endl; return;
                }
            }
            OrgBook.erase(i); // Erase from vector
           cout << "Organization '" << targetName << "' deleted successfully." << endl;
           return;
       }
   }
   cout << "Organization with name '" << targetName << "' not found." << endl;
}
/**
 * Registers a person with an organization.
 */
void Organization::RegisterAttendee() {
    if (OrgBook.empty()) {
        cout << "No organizations to register with." << endl;
        return;
    }
    int user_input = 0;
    string name;
    bool senior = false , student =false , member = false;
        cout<<"Enter your name: "<<endl;
        getline(cin >> ws, name);
        // Events identify attendees by name, so avoid duplicate names - Zawad
        for (size_t i = 0; i < People.size(); i++) {
            if (People[i].getName() == name) {
                cout << "An attendee with this name already exists." << endl;
                return;
            }
        }
        while (user_input < 1 || user_input > 4) {
            cout << "Select your qualification from the following list:" << endl;
            cout << "1. Senior Citizen  \n"
                    "2. Student\n"
                    "3. Neither\n"
                    "4. Both senior and student" << endl;
            if (!ReadInput(user_input)) return;
            switch (user_input) {
                case 1:
                    senior = true;
                    break;
                case 2:
                    student = true;
                    break;
                case 4:
                    senior = true;
                    student = true;
                    break;
                default:
                    break;
            }
        }
        int orgChoice = 0;
        do {
            cout << "Which organization are you registering with?" << endl;
            ListOrgs();
            cout << "Enter number: ";
            if (!ReadInput(orgChoice)) return;
        } while (orgChoice < 1 || orgChoice > GetOrgCount());
    string selectedOrgName = OrgBook[orgChoice - 1].getOrganizationName();
    // Ask about membership so the 20% discount can actually be used - Zawad
    int memberChoice = 0;
    do {
        cout << "Are you a member of this organization? (1. Yes, 2. No): ";
        if (!ReadInput(memberChoice)) return;
    } while (memberChoice != 1 && memberChoice != 2);
    member = (memberChoice == 1);
    Attendee person(name, student, senior, member, selectedOrgName);
    People.push_back(person);
    totalPeople = People.size(); // Keep the actual total - Zawad
}

/** Removes an attendee or cancels a booking. */
void Organization::RemoveAttendee() {
    if (People.empty()) {
        cout << "No Attendees to remove." << endl;
        return;
    }
    string checkName;
    cout << "Enter the name of the attendee to remove: " << endl;
    getline(cin >> ws, checkName); // Skip the newline left by the menu - Zawad
    RemoveAttendee(checkName);
}

/** Removes a person after their bookings have been cleared. */
void Organization::RemoveAttendee(string checkName) {
    for (auto i = People.begin(); i != People.end(); ++i) {
        if (i->getAttendeeName() == checkName) {
            People.erase(i);
            totalPeople = People.size(); // Update the total - Zawad
            cout << "Attendee " << checkName << " removed." << endl;
            return;
        }
    }

    cout << "No attendee named '" << checkName << "' found" << endl;
}

/** Displays the organizations and their event IDs. */
void Organization::DisplayOrg() {
   if (OrgBook.empty()) { //If the OrgBook has no organization then it displays its empy
       cout << "No organizations to display." << endl;
       return;
   }
   cout << "\nCurrent Organizations:" << endl;
   for (size_t i = 0; i < OrgBook.size(); ++i) { //Displays the name and max capacity of the group by using the getter functions
       cout << "Organization #" << (i + 1) << endl;
       cout << "Name: " << OrgBook[i].getOrganizationName() << endl; //Getter function for OrganizationName
       cout << "Capacity: " << OrgBook[i].getOrganizationMax() << endl; //Getter function to get the max capacity
       cout << "Events (EIN): ";
       if (OrgBook[i].EventEINs.empty()) {
           cout << "None";
       }
       for (int ein : OrgBook[i].EventEINs) {
           cout << ein << " ";
       }
       cout << endl;
   }

}
/** Lists organization names. */
void Organization::ListOrgs() const {
   for (size_t i = 0; i < OrgBook.size(); ++i) {
       cout << (i + 1) << ". " << OrgBook[i].getOrganizationName() << endl;
   }
}

/** Adds an event ID to an organization. */
void Organization::AddEventToOrg(int orgIndex, int ein) {
   OrgBook[orgIndex].EventEINs.push_back(ein);
}

/** Returns the attendee count. */
int Organization::getTotalPeople() {
    return totalPeople;
}

/** Returns the list of attendees. */
const vector<Attendee>& Organization::GetAttendees() const {
    return People;
}

/** Removes the cancelled event ID from its organization. */
void Organization::RemoveEventFromOrg(int ein) {
    for (size_t i = 0; i < OrgBook.size(); i++) {
        for (size_t j = 0; j < OrgBook[i].EventEINs.size(); j++) {
            if (OrgBook[i].EventEINs[j] == ein) {
                OrgBook[i].EventEINs.erase(OrgBook[i].EventEINs.begin() + j);
                return;
            }
        }
    }
}

// Definitions moved out of the header.
/** Returns whether organizations exist. */
bool Organization::HasOrgs() const {
    return !OrgBook.empty();
}

/** Returns the organization name. */
string Organization::getOrganizationName() const {
    return OrganizationName;
}

/** Returns the organization capacity. */
int Organization::getOrganizationMax() const {
    return OrganizationMax;
}

/** Returns the number of organizations. */
int Organization::GetOrgCount() const {
    return OrgBook.size();
}

/** Returns the organization hosting the given event. */
string Organization::GetEventOrganization(int ein) const {
    for (size_t i = 0; i < OrgBook.size(); i++) {
        for (size_t j = 0; j < OrgBook[i].EventEINs.size(); j++) {
            if (OrgBook[i].EventEINs[j] == ein) return OrgBook[i].OrganizationName;
        }
    }
    return "";

}
