/**
*Main.cpp
*Program to manage events & registrations for a Community Event Registration System
*@author Shaheer Qureshi, Dylan Oliva, Zawad Zaman
*/
#include <iostream>
#include <string>
#include "EventManager.h"
#include <vector>
#include <fstream>
#include <filesystem>
#include "Organization.h"
using namespace std;

/**Function main begins with program execution
*@return The result of program execution
*/
void OrgMenu(Organization& Org);   // takes the Organization by reference
void SaveAll(Organization& Org, EventManager& Event);
void LoadAll(Organization& Org, EventManager& Event);

/**
 * Function main provides the EventManager menu where users can
 * manage organizations, events, and attendees
 *
 * @return 0
 */
int main() {
  EventManager* Event = new EventManager();
  Organization Org;               // lives in main, so orgs aren't lost when you leave the menu
  int mainchoice = 0;
  int choice = 0;
   LoadAll(Org, *Event);
  do {
      cout << "\nWelcome to Event Manager" << endl;
      cout << "1. Manage Organizations" << endl;
      cout << "2. Manage Events" << endl;
      cout << "3. Manage Attendees" << endl;
      cout << "4. Quit" << endl;
      cout << "Enter choice: ";
      cin >> mainchoice;
      if (mainchoice == 1) {
          OrgMenu(Org);
      }
      else if (mainchoice == 2) {
          if (!Org.HasOrgs()) {
              cout << "Before you can create an event you need to create an organization" << endl;
              cout << "Back to the Main Menu..." << endl;
              continue;   // skips the event menu and returns to "Welcome to Event Manager"
          }
          do {
              cout << "1. Create an event " << endl;
              cout << "2. Update an event " << endl;
              cout << "3. Remove an event " << endl;
              cout << "4. Display an event " << endl;
              cout << "5. Revenue report " << endl;
              cout << "6. Back to main menu " << endl;
              cout << "Enter your choice: " << endl;
              cin >> choice;
              if (choice == 1) {
                  Event->CreateEvent(Org);
              }
              else if (choice == 2) {
                  Event->UpdateEvent();
              }
              else if (choice == 3) {
                  Event->DeleteEvent();
              }
              else if (choice == 4) {
                  int searchChoice;
                  cout << "Do you wish to search by:\n"
                          "1. Event Name \n"
                          "2. Category \n"
                          "3. Date (MM/DD/YYYY)\n"
                          "4. Location" << endl;
                  cin >> searchChoice;
                  Event->DisplayEvent(searchChoice);
              }
              else if (choice == 5) {
                  Event->DisplayRevenue();
                  Event->DisplayAvailableSpace();
              }
          } while (choice != 6);
      }
      else if (mainchoice == 3) {
          int attChoice = 0;
          do {
              cout << "\nManage Attendees" << endl;
              cout << "1. Create Attendee" << endl;
              cout << "2. Register Attendee to an Event" << endl;
              cout << "3. Remove Attendee from an Event" << endl;
              cout << "4. Display Attendee's Events" << endl;
              cout << "5. Remove Attendee Entirely" << endl;
              cout << "6. Back to Main Menu" << endl;
              cout << "Enter choice: ";
              cin >> attChoice;
              if (attChoice == 1) {
                  Org.RegisterAttendee();
              }
              else if (attChoice == 2) {
                  Event->RegisterAttendee(Org.GetAttendees());
              }
              else if (attChoice == 3) {
                  Event->RemoveAttendee();
              }
              else if (attChoice == 4) {
                  Event->DisplayAttendeeEvents(Org.GetAttendees());
              }
              else if (attChoice == 5) {
                  Event->RemoveAttendeeEntirely(Org);
              }
              else if (attChoice != 6) {
                  cout << "Error wrong choice" << endl;
              }
          } while (attChoice != 6);
      }
      SaveAll(Org, *Event);
  } while (mainchoice != 4);
  delete Event;   // delete once, after the program is done
  return 0;
}
/**
 * Function OrgMenu runs the Organization menu where
 * user creates, remove and display organizations, or register
 * an attendee. Returns to the main menu when "Exit" is chosen.
 *
 * @param Org the Organization object, passed by reference so changes are kept
 */
void OrgMenu(Organization& Org) {
  int choice = 0;
  cout << "Welcome to Organization Menu" << endl;
  while (true) {
      cout << "\n1. Create an Organization" << endl;
      cout << "2. Remove an Organization" << endl;
      cout << "3. Display Organizations" << endl;
      cout << "4. Register Attendees" << endl;
      cout << "5. Exit " << endl;
      cout << "Enter choice: ";
      cin >> choice;
      if (choice == 1) {
          Org.CreateOrg();
      }
      else if (choice == 2) {
          Org.DeleteOrg();
      }
      else if (choice == 3) {
          Org.DisplayOrg();
      }
      else if (choice == 4) {
          Org.RegisterAttendee();
      }
      else if (choice == 5) {
          cout << "Returning to Main Menu..." << endl;
          return;         // this is what actually leaves the menu
      }
  }
}
/**
 * Function SaveAll writes all program data to the save file.
 * Saves the organizations and attendees first, then the events along with
 * their registrations, waitlists and payment records. Called after every
 * trip through the main menu.
 *
 * @param Org   the Organization object holding organizations and attendees
 * @param Event the EventManager object holding events and the money ledger
 * @return nothing (prints an error and exits early if the file can't be opened)
 */
void SaveAll(Organization& Org, EventManager& Event) {
   ofstream out("eventmanager_data.txt");
   if (!out) {
       cout << "ERROR: could not open save file." << endl;
       return;
   }
   cout << "[saving to " << filesystem::absolute("eventmanager_data.txt") << "]" << endl;
   Org.SaveToFile(out);
   Event.SaveToFile(out, Org.GetAttendees());
}
/**
 * Function LoadAll reads saved data back into the program at startup.
 * Loads the organizations and attendees first, because the events need the
 * attendee list to rebuild their registrations and waitlists. If no save
 * file exists, nothing is loaded and the program starts empty.
 *
 * @param Org   the Organization object to fill with saved organizations and attendees
 * @param Event the EventManager object to fill with saved events and payments
 * @return nothing (prints a message and exits early if there is no save file)
 */
void LoadAll(Organization& Org, EventManager& Event) {
   ifstream in("eventmanager_data.txt");
   if (!in) {
       cout << "[no save file found in " << filesystem::current_path() << "]" << endl;
       return;
   }
   cout << "[loading from " << filesystem::absolute("eventmanager_data.txt") << "]" << endl;
   Org.LoadFromFile(in);
   Event.LoadFromFile(in, Org.GetAttendees());
}

