#include <iostream>
#include <string>
#include "EventManager.h"
#include <vector>
using namespace std;

int main() {
    // Dylan Section
    EventManager* Event = new EventManager();
    int choice = 1;
    cout<<"Welcome to Event Manager"<<endl;
    cout << "1. Create an event " << endl;
    cout << "2. Update an event " << endl;
    cout << "3. Remove an event " << endl;

    if (choice == 1) {
        Event->CreateEvent();
    }
    if (choice == 2) {
        Event->UpdateEvent();
    }
    if (choice == 3) {
        int EIN = 0;
        Event->DeleteEvent(int EIN);
    }
    return 0;
}