/**
 *Main.cpp
 *Program to manage events & registrations for a Community Event Registration System
 *@author Shaheer Qureshi, Dylan Oliva, Zawad Zaman
 */

#include <iostream>
#include <string>
#include "EventManager.h"
#include <vector>

#include "Organization.h"

using namespace std;

/**Function main begins with program execution
 *@return The result of program execution
 */
void OrgMenu(Organization& Org);
int main() {
    // Dylan Section
    EventManager* Event = new EventManager();
    Organization Org; //Variable to call the functions from Orgaization.cpp
    int mainchoice = 0; //This will let you choose between Creating Events or Creating Organization
    int choice = 0;
    do {
        cout << "\nWelcome to Event Manager" << endl;
        cout << "1. Create an Organization" << endl;
        cout << "2. Create an Event" << endl;
        cout << "3. Quit" << endl;
        cout << "Enter choice: ";
        cin >> mainchoice;

        if (mainchoice == 1) {
            OrgMenu(Org);
        }
        else if (mainchoice == 2) {
            do {
                cout << "1. Create an event " << endl;
                cout << "2. Update an event " << endl;
                cout << "3. Remove an event " << endl;
                cout << "4. Display an event " << endl;
                cout << "5. Back to main menu " << endl;
                cin >> choice;

                if (choice == 1) {
                    Event->CreateEvent();
                }
                else if (choice == 2) {
                    Event->UpdateEvent();
                }
                else if (choice == 3) {
                    int EIN;
                    cout << "Enter the number of the event to remove: " << endl;
                    cin >> EIN;
                    Event->DeleteEvent(EIN);
                }
                else if (choice == 4) {
                    int searchChoice;   // separate variable so it doesn't overwrite choice
                    cout << "Do you wish to search by:\n"
                            "1. Event Name \n"
                            "2. Category \n"
                            "3. Date (MM/DD/YYYY)\n"
                            "4. Location" << endl;
                    cin >> searchChoice;
                    Event->DisplayEvent(searchChoice);
                }
            } while (choice != 5);
        }
        else if (mainchoice != 3) {
            cout << "Error wrong choice" << endl;
        }
    } while (mainchoice != 3);

    delete Event;   // delete once, after the program is done
    return 0;
}
void OrgMenu(Organization& Org) {
    int choice = 0;
    cout << "Welcome to Organization Menu" << endl;
    while (true) {
        cout << "\n1. Create an Organization" << endl;
        cout << "2. Remove an Organization" << endl;
        cout << "3. Display Organizations" << endl;
        cout << "4. Exit " << endl;
        cout << "Enter choice: ";
        cin >> choice;
        if (choice == 1) {
            Org.CreateOrg(); //Place the name and max capacity
        }
        if (choice == 2) {
            Org.DeleteOrg(); //Remove an organization from the OrgBook vector
        }
        if (choice == 3) {
            Org.DisplayOrg(); //Display all organizations in OrgBook
        }
        if (choice == 4) {
            cout << "Returning to Main Menu..." << endl; //Brings you back to the top of the code "Welcome to Event Manager"
            return;
        }
    }
}