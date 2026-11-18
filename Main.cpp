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
void OrgMenu();
int main() {
    // Dylan Section
    EventManager* Event = new EventManager();
    int mainchoice = 0; //This will let you choose between Creating Events or Creating Organization
    int choice = 0;
    cout<<"Welcome to Event Manager"<<endl;
    cout<<"1. Create an Organization" << endl; //This will call OrgMenu()
    cout<<"2. Create an Event" << endl; //This will call the long code below
    cout << "Enter choice: ";
    cin >> mainchoice;
    if (mainchoice == 1) {
        OrgMenu(); //Look below main to find OrgMenu()
    }
    if (mainchoice == 2) {
        do {
            cout << "1. Create an event " << endl;
            cout << "2. Update an event " << endl;
            cout << "3. Remove an event " << endl;
            cout << "4. Display an event " << endl;
            cout << "5. Exit " << endl;
            cin >> choice;

            if (choice == 1) {
                Event->CreateEvent(); //Lets you create an Event by name, type, status, loc, date, price, max capacity, EIN;
                choice = 0;
            }
            if (choice == 2) {
                Event->UpdateEvent(); //Allows you to change certain things about your event
                choice = 0;
            }
            if (choice == 3) {
                int EIN;
                cout << "Enter the number of the event to remove: " << endl; //Typing in the EIN you gave the event Deletes that event
                cin >> EIN;
                Event->DeleteEvent(EIN);
                choice = 0;
            }
            if (choice == 4) {
                cout<<"Do you wish to search by:\n" //Uses the EventSearch function
                      "1. Event Name \n"
                      "2. Category \n"
                      "3. Date (MM/DD/YYYY)\n"
                      "4. Location" << endl;
                cin>>choice;
                Event->DisplayEvent(choice);
            }
        } while (choice != 5);
        delete Event;
    }
    if (mainchoice != 1 || mainchoice != 2) {
        cout << "Error wrong choice" << endl;
    }
    return 0;
}
void Orgmenu() {
    int choice = 0;
    Organization Org; //Variable to call the functions from Orgaization.cpp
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
        }
    }
}