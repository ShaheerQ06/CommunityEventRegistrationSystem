/**
*Organization.cpp:
*Implementation file for the Organization class.
*
*@author Shaheer Qureshi, Dylan Oliva
*/
#include "Organization.h"
#include <iostream>
#include <string>
#include <vector>
#include "Attendee.h"
#include "EventManager.h"
using namespace std;
/**
 * Default constructor. Creates an Organization with no name and a capacity of 0.
 */
Organization::Organization() { //default constructor
  OrganizationName = "";
  OrganizationMax = 0;
}
/**
 * Parameterized constructor. Creates an Organization with a name and capacity.
 *
 * @param name   the name of the organization
 * @param maxCap the maximum capacity of the organization
 */
Organization::Organization(string name, int maxCap) { //Paramterized constructor
  OrganizationName = name;
  OrganizationMax = maxCap;
}
/**
 * Asks the user for an organization's name and max capacity, then adds it to
 * OrgBook. Repeats until the user chooses not to add another one.
 */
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
      do {
          cout << "Do you wish to continue adding organizations?" << endl;
          cout << "1. Yes\n2. No " << endl;
          cin >> user_input;
          if (user_input != 1 && user_input != 2) {
              cout << "Please enter a valid input." << endl;
          }
      }while (user_input != 1 && user_input != 2); //Error handling and checking
  } while (user_input != 2);
}
/**
 * Removes an organization chosen by name.
 * Prints a message if there are no organizations or no organization has
 * that name.
 */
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
/**
 * Creates a new attendee and adds it to the attendee list (People).
 * Asks for the attendee's name, whether they are a senior citizen, a student
 * or neither (which decides their discount), and which organization they
 * belong to. Does nothing if no organizations exist yet.
 */
void Organization::RegisterAttendee() {
   if (OrgBook.empty()) {
       cout << "No organizations to register with." << endl;
       return;
   }
   int user_input = 0, t_People = 0;
   string name;
   bool senior = false , student =false , member = false;
       cin.ignore();
       cout<<"Enter your name: "<<endl;
       getline(cin, name, '\n');
       while (user_input < 1 || user_input > 3) {
           cout << "Select your qualification from the following list:" << endl;
           cout << "1. Senior Citizen  \n"
                   "2. Student\n"
                   "3. Neither" << endl;
           cin >> user_input;
           switch (user_input) {
               case 1:
                   senior = true;
                   break;
               case 2:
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
           cin >> orgChoice;
       } while (orgChoice < 1 || orgChoice > GetOrgCount());
   string selectedOrgName = OrgBook[orgChoice - 1].getOrganizationName();
   Attendee person(name, student, senior, member, selectedOrgName);
   t_People++;
   totalPeople = t_People;
   People.push_back(person);
}
/**
 * Removes an attendee from the attendee list, chosen by typing their name.
 * Prints a message if there are no attendees or no attendee has that name.
 * This only deletes them from the list; it does not touch their event
 * registrations 
 */
void Organization::RemoveAttendee() {
   if (People.empty()) {
       cout << "No Attendees to remove." << endl;
       return;
   }
   string checkName;
   cout << "Enter the name of the attendee to remove: " << endl;
   getline(cin, checkName, '\n');
   for (auto i = People.begin(); i != People.end(); ++i) {
       if (i->getAttendeeName() == checkName) {
           People.erase(i);
           cout << "Attendee " << checkName << " removed." << endl;
           return;
       }
   }


   cout << "No attendee named '" << checkName << "' found" << endl;
}
/**
 * Prints every organization with its number, name, capacity and the EINs of
 * the events that belong to it. Prints a message if there are none.
 */
void Organization::DisplayOrg() {
  if (OrgBook.empty()) { //If the OrgBook has no organization then it displays its empy
      cout << "No organizations to display." << endl;
      return;
  }
  cout << "\nCurrent Organizations:" << endl;
  for (int i = 0; i < OrgBook.size(); ++i) { //Displays the name and max capacity of the group by using the getter functions
      cout << "Organization #" << (i + 1) << endl;
      cout << "Name:     " << OrgBook[i].getOrganizationName() << endl; //Getter function for OrganizationName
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
/**
 * Prints a short numbered list of the organization names. Used wherever the
 * user has to pick an organization by number.
 */
void Organization::ListOrgs() const
{
  for (size_t i = 0; i < OrgBook.size(); ++i) {
      cout << (i + 1) << ". " << OrgBook[i].getOrganizationName() << endl;
  }
}
/**
 * Links an event to an organization by saving the event's EIN in that
 * organization's list of events.
 *
 * @param orgIndex position of the organization in OrgBook (0-based)
 * @param ein      the event number (EIN) to add
 */
void Organization::AddEventToOrg(int orgIndex, int ein)
{
  OrgBook[orgIndex].EventEINs.push_back(ein);
}
/**
 * Gets the total people count stored by this object.
 * @return the value of totalPeople
 */
int Organization::getTotalPeople() {
   return totalPeople;
}
/**
 * Gets the list of all attendees. Returned as a const reference so callers
 * can read the list without copying it or changing it.
 * @return the vector of attendees (People)
 */
const vector<Attendee>& Organization::GetAttendees() const {
   return People;
}
/**
 * Deletes an attendee from the attendee list by name, without any prompts.
 * Used by EventManager::RemoveAttendeeEntirely after the attendee has been
 * removed from every event.
 *
 * @param name the name of the attendee to delete
 * @return true if an attendee was found and deleted, otherwise false
 */
bool Organization::RemoveAttendeeByName(const string& name) {
    for (auto i = People.begin(); i != People.end(); ++i) {
        if (i->getName() == name) {
            People.erase(i);
            totalPeople = People.size();
            return true;
        }
    }
    return false;
}
/**
 * Writes all organizations and attendees to the save file.
 * Format: the organization count, then for each one its name, max capacity
 * and event EINs, followed by the attendee count and each attendee's own record.
 *
 * @param out the output stream (the open save file)
 */
void Organization::SaveToFile(ostream& out) {
   // organizations
   out << OrgBook.size() << "\n";
   for (const Organization& o : OrgBook) {
       out << o.OrganizationName << "\n";
       out << o.OrganizationMax << " " << o.EventEINs.size();
       for (int ein : o.EventEINs) {
           out << " " << ein;
       }
       out << "\n";
   }
   // attendees (each Attendee writes its own record)
   const vector<Attendee>& list = GetAttendees();
   out << list.size() << "\n";
   for (const Attendee& a : list) {
       a.SaveToFile(out);
   }
}
/**
 * Reads organizations and attendees back from the save file, replacing
 * whatever is currently stored. Must read in the same order that
 * SaveToFile wrote. This is called before EventManager::LoadFromFile
 * because events need the attendee list to rebuild their registrations.
 *
 * @param in the input stream (the open save file)
 */
void Organization::LoadFromFile(istream& in) {
   // organizations
   OrgBook.clear();
   int count;
   in >> count;
   in.ignore();                         // skip the newline after the number
   for (int i = 0; i < count; i++) {
       string name;
       int maxCap, einCount;
       getline(in, name);
       in >> maxCap >> einCount;
       Organization o(name, maxCap);
       for (int j = 0; j < einCount; j++) {
           int ein;
           in >> ein;
           o.EventEINs.push_back(ein);
       }
       in.ignore();
       OrgBook.push_back(o);
   }
   // attendees
   People.clear();//This was grabbed from line 16 in Organization.h
   int attCount;
   in >> attCount;
   in.ignore();
   for (int i = 0; i < attCount; i++) {
       People.push_back(Attendee::LoadFromFile(in));
   }
}









