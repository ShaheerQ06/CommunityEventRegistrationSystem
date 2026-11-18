#include <iostream>
#include <string>
#include "EventManager.h"
#include <vector>
#include "Organization.h"
using namespace std;

void OrgMenu();
int main() {
    EventManager* Event = new EventManager(); //Creation of the event
    Organization* Org = new Organization();
    int choice = 0;
    string a, b, c, d, e = ""; //these define eventName, eventType, eventStatus, eventDate, location
    int f, g, h = 0; //these define standardPrice, Maxcapacity, EIN
    cout<<"Welcome to Event Manager, before you begin you must create an organization to add an event"<<endl;
    OrgMenu();
    do {
        cout << "1. Create an event " << endl;
        cout << "2. Update an event " << endl;
        cout << "3. Remove an event " << endl;
        cout << "4. Display an event " << endl;
        cout << "5. Exit " << endl;
        cin >> choice;

        if (choice == 1) {
            Event->CreateEvent( a, b, c, d, e, f, g, h); //Arrows are used due to using vectors to hold the events
            choice = 0; //Resets choice back to 0 to select other options
        }
        if (choice == 2) {
            Event->UpdateEvent();
            choice = 0;
        }
        if (choice == 3) {
            int EIN;
            cout << "Enter the number of the event to remove: " << endl;
            cin >> EIN;
            Event->DeleteEvent(EIN); //Enter the EIN it will search the vector for the variable that contains the EIN number and deletes it
            choice = 0;
        }
        if (choice == 4) {
            Event->DisplayEvent();
        }
    } while (choice != 5);
    delete Event; //Deletes vector to remove memory leak
    return 0;
}
void OrgMenu() {
    int choice1, Max;
    string Name;
    Organization* Org = new Organization();
    while (true) {
        cout << "Organization Menu" << endl;
        cout << "1. Create an Organization" << endl;
        cout << "2. Update an Organization" << endl;
        cout << "3. Remove an Organization" << endl;
        cout << "4. Display all Organizations" << endl;
        cout << "5. Exit" << endl;
        cout << "Enter your choice: ";
        if (choice1 == 1) {
            Org->CreateOrg( Name, Max); //Arrows are used due to using vectors to hold the events
            choice1 = 0; //Resets choice back to 0 to select other options
        }
        if (choice1 == 2) {
            Org->(); //Arrows are used due to using vectors to hold the events
            choice1 = 0; //Resets choice back to 0 to select other options
        }
        if (choice1 == 3) {
            Org->DeleteOrg(); //Arrows are used due to using vectors to hold the events
            choice1 = 0; //Resets choice back to 0 to select other options
        }
        if (choice1 == 4) {
            Org->DisplayOrg(); //Arrows are used due to using vectors to hold the events
            choice1 = 0; //Resets choice back to 0 to select other options
        }
    }
}