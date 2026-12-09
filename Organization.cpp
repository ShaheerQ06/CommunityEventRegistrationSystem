/**
*Organization.cpp:
*Implementation file for the EventManager class.
*
*@author Shaheer Qureshi, Dylan Oliva
*/
#include "Organization.h"
using namespace std;


Organization::Organization() { //default constructor
   OrganizationName = "";
   OrganizationMax = 0;
}
Organization::Organization(string name, int maxCap) { //Paramterized constructor
   OrganizationName = name;
   OrganizationMax = maxCap;
}
void Organization::CreateOrg() {
   int user_input;
   do {
       string name;
       int maxCap;
       cout << "Enter the name of the Organization: " << endl;
       getline(cin >> ws, name);
       cout << "Enter the max capacity of the organization: " << endl;
       cin >> maxCap;
       Organization newOrg(name, maxCap); // Create a temporary object and push it into our vector
       OrgBook.push_back(newOrg); //Push the new Organization we need to our vault OrgBook. Our vault is inside Organzation.h file
       cout << "Do you wish to continue adding organizations?" << endl;
       cout << "1. Yes\n 2. No " << endl;
       cin >> user_input;
       if (user_input != 1 && user_input != 2) { //Error handling and checking
           cout << "Invalid choice. Please enter 1 or 2." << endl;
       }
   } while (user_input != 2);
}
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
           OrgBook.erase(i); // Erase from vector
           cout << "Organization '" << targetName << "' deleted successfully." << endl;
           return;
       }
   }
   cout << "Organization with name '" << targetName << "' not found." << endl;
}
void Organization::DisplayOrg() {
   if (OrgBook.empty()) { //If the OrgBook has no organization then it displays its empy
       cout << "No organizations to display." << endl;
       return;
   }
   cout << "\nCurrent Organizations:" << endl;
   for (int i = 0; i < OrgBook.size(); ++i) { //Displays the name and max capacity of the group by using the getter functions
       cout << "Organization #" << (i + 1) << endl;
       cout << "  Name:     " << OrgBook[i].getOrganizationName() << endl; //Getter function for OrganizationName
       cout << "  Capacity: " << OrgBook[i].getOrganizationMax() << endl; //Getter function to get the max capacity
       cout << "  Events (EIN): ";
       if (OrgBook[i].EventEINs.empty()) {
           cout << "none";
       }
       for (int ein : OrgBook[i].EventEINs) {
           cout << ein << " ";
       }
       cout << endl;
   }


}
void Organization::ListOrgs() const {
   for (size_t i = 0; i < OrgBook.size(); ++i) {
       cout << (i + 1) << ". " << OrgBook[i].getOrganizationName() << endl;
   }
}


void Organization::AddEventToOrg(int orgIndex, int ein) {
   OrgBook[orgIndex].EventEINs.push_back(ein);
}



