/**
 *ijustrenamedit.cpp
 *Program to manage events & registrations for a Community Event Registration System
 *@author Shaheer Qureshi, Dylan Oliva, Zawad Zaman
 */

#include <iostream>
#include <string>
#include "EventManager.h"
#include <vector>

using namespace std;

/**Function main begins with program execution
 *@return The result of program execution
 */
int main() {
    // Dylan Section
    EventManager* Event = new EventManager();
    int choice = 0;
    cout<<"Welcome to Event Manager"<<endl;
    do {
        cout << "1. Create an event " << endl;
        cout << "2. Update an event " << endl;
        cout << "3. Remove an event " << endl;
        cout << "4. Display an event " << endl;
        cout << "5. Exit " << endl;
        cin >> choice;

        if (choice == 1) {
            Event->CreateEvent();
            choice = 0;
        }
        if (choice == 2) {
            Event->UpdateEvent();
            choice = 0;
        }
        if (choice == 3) {
            int EIN;
            cout << "Enter the number of the event to remove: " << endl;
            cin >> EIN;
            Event->DeleteEvent(EIN);
            choice = 0;
        }
        if (choice == 4) {
           cout<<"Do you wish to search by:\n"
                 "1. Event Name \n"
                 "2. Category \n"
                 "3. Date (MM/DD/YYYY)\n"
                 "4. Location" << endl;
            cin>>choice;
            Event->DisplayEvent(choice);
        }
    } while (choice != 5);
    delete Event;
    return 0;
}