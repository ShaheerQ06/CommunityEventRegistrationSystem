/**
*Main.cpp
*Program to manage events & registrations for a Community Event Registration System
*@author Shaheer Qureshi, Dylan Oliva, Zawad Zaman
*/

#include <iostream>
#include <string>
#include "EventManager.h"
#include "DataIO.h" // File reading and writing - Zawad
#include <vector>
#include <fstream>

#include "Organization.h"

using namespace std;

void OrgMenu(Organization& Org);

/**
 * Runs the event registration system.
 * @return 0 on success, 1 on file error.
 */

/**
 * Function main begins with program execution
 *
 * @return the result of program
 */
int main() {
   EventManager* Event = new EventManager();
   Organization Org;               // lives in main, so orgs aren't lost when you leave the menu
   // Restore saved data before opening the menu - Zawad
   if (!LoadData(Org, *Event)) {
       cout << "Could not load final_event_data.txt. Saved data was not changed." << endl;
       delete Event;
       return 1;
   }
   int mainchoice = 0;
   int choice = 0;

   do {
       cout << "\nWelcome to Event Manager" << endl;
       cout << "1. Manage Organizations" << endl;
       cout << "2. Manage Events" << endl;
       cout << "3. Manage Attendees" << endl;
       cout << "4. Quit" << endl;
       cout << "Enter choice: ";
       if (!ReadInput(mainchoice)) {
           if (cin.eof()) break;
           continue;
       }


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
               cout << "3. Cancel an event " << endl;
               cout << "4. Display an event " << endl;
               cout << "5. Revenue report " << endl;
               cout << "6. Back to main menu " << endl;
               cout << "Enter your choice: " << endl;
               if (!ReadInput(choice)) {
                   if (cin.eof()) break;
                   continue;
               }


               if (choice == 1) {
                   Event->CreateEvent(Org);
               }
               else if (choice == 2) {
                   Event->UpdateEvent();
               }
               else if (choice == 3) {
                   Event->DeleteEvent(Org);
               }
               else if (choice == 4) {
                   int searchChoice;
                   cout << "Do you wish to search by:\n"
                           "1. Event Name \n"
                           "2. Category \n"
                           "3. Date (MM/DD/YYYY)\n"
                           "4. Location" << endl;
                   if (!ReadInput(searchChoice)) continue;
                   Event->DisplayEvent(searchChoice);
               }
               else if (choice == 5) {
                   Event->DisplayRevenue();
               }
               else if (choice != 6) cout << "Invalid choice." << endl;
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
               cout << "5. Back to Main Menu" << endl;
               cout << "6. Remove attendee from organization" << endl;
               cout << "Enter choice: ";
               if (!ReadInput(attChoice)) {
                   if (cin.eof()) break;
                   continue;
               }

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
               else if (attChoice == 6) {
                   Event->RemoveOrganizationAttendee(Org);
               }
               else if (attChoice != 5) {
                   cout << "Error wrong choice" << endl;
               }
           } while (attChoice != 5);
       }
       else if (mainchoice != 4) cout << "Invalid choice." << endl;

   } while (mainchoice != 4 && !cin.eof());


   // Save all data before quitting - Zawad
   bool saved = SaveData(Org, *Event);
   if (!saved) cout << "Could not save event data." << endl;
   delete Event;   // delete once, after the program is done
   if (!saved) return 1;
   return 0;
}


/** Displays the organization menu.
 * @param Org Organization records.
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
       if (!ReadInput(choice)) {
           if (cin.eof()) return;
           continue;
       }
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
           return;
       }
       else cout << "Invalid choice." << endl;
   }
}
