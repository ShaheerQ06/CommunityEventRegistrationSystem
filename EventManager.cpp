#include "EventManager.h"
#include <vector>
#include <iostream>

using namespace std;
EventManager::EventManager() { //Initalizes the function
    string eventName = " ";
    string eventType = " ";
    string eventStatus = " ";
    string eventDate = " ";
    string location = " ";
    int standardPrice = 0;
    int Maxcapacity = 0;
    int EIN = 0; // Event identification number
}
EventManager::EventManager(string a, string b, string c, string d, string e, int f, int g, int h) { // Saheer
    eventName = a;
    eventType = b;
    eventStatus = c;
    location = d;
    eventDate= e;
    standardPrice= f;
    Eventcapacity= g;
    Eventnumber= h;
}
void EventManager::CreateEvent(string name, string type, string status, string loc, string date, int price, int capacity, int E_number) { //Saheer
    int user_input;
    do {
        /*This has the user input the information for the event:
         *name, type, status whether it is available or not, date, standard price,
         *max capacity, and the EIN so you can remove it later.
         **/
        cout<<"Enter the Name of the event: "<<endl;
        getline(cin>>ws, name);
        cout<<"Enter the type of the event: "<<endl;
        cin>>type;
        cout<<"Enter the status of the event: "<<endl;
        cin>>status;
        cout<<"Enter the location of the event: "<<endl;
        getline(cin>>ws, loc);
        cout<<"Enter the date of the event: "<<endl;
        cin>>date;
        cout<<"Enter the price of the event: "<<endl;
        cin>>price;
        cout<<"Enter the capacity of the event: "<<endl;
        cin>>capacity;
        cout<<"Enter the EIN of the event: "<<endl;
        cin>> E_number;

        EventManager Event(name, type, status, loc, date, price, capacity, E_number); //event object holds data
        EventBook.push_back(Event); //Pushes the event to the vector
        cout<<"Do you wish to continue?\n"
              "1.Yes\n" //
              "2.No "<<endl; //selecting 2 will pull up the rest of the menu
        cin>>user_input;
        if (user_input != 1 || user_input != 2) { //If user types anything but 1/2 then they get this
            cout << "Error when trying to continue. Please try again." << endl;
        }
    } while (user_input != 2);
}
void EventManager::DisplayEvent() { //Dylan
    if (EventBook.empty()) { //Checks to see if the event is empty
        cout << "No events to display." << endl;
        return;
    }
    for (const EventManager& e : EventBook) { //Goes through everything in EventBook and displays the information
        /* Grabs the variables from EventManager and displays
         the information that they are holding*/
        cout << "Event #" << e.Eventnumber << endl;
        cout << "  Name:     " << e.eventName << endl;
        cout << "  Type:     " << e.eventType << endl;
        cout << "  Status:   " << e.eventStatus << endl;
        cout << "  Location: " << e.location << endl;
        cout << "  Date:     " << e.eventDate << endl;
        cout << "  Price:    " << e.standardPrice << endl;
        cout << "  Capacity: " << e.Eventcapacity << endl;
    }
}
void EventManager::UpdateEvent() { //Dylan, will not be used here

}
void EventManager::DeleteEvent(int number) { //Dylan
    for (auto i = EventBook.begin(); i != EventBook.end(); ++i) { //Goes through everything in EventBook which holds the events. ++i is more efficient then i++ wastes CPU cycles and memory creating an unnecessary temporary object just to throw it away.
        if (i->Eventnumber == number) { //looks for the number you inputted and deletes it
            EventBook.erase(i); //Deletes the Event
            cout << "Event " << number << " deleted" << endl;
            return;
        }
    }
    cout << "No event with number " << number << " found" << endl; //If the function can't find the number then it deletes it
}
