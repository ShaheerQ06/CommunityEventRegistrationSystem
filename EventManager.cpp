#include "EventManager.h"
#include <vector>
#include <iostream>

using namespace std;
EventManager::EventManager() { //Initalizes the function (Dylan)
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
void EventManager::CreateEvent() { //Saheer
    int user_input;
    do {
        string name, type, status, loc, date;
        int price, capacity, E_number;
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
        EventManager Event(name, type, status, loc, date, price, capacity, E_number);
        EventBook.push_back(Event);
        cout<<"Do you wish to continue?\n"
              "1.Yes\n"
              "2.No "<<endl;
        cin>>user_input;
        if (user_input != 1 || user_input != 2) {
            cout << "Error when trying to continue. Please try again." << endl;
        }
    } while (user_input != 2);
}
void EventManager::DisplayEvent() { //Dylan
    if (EventBook.empty()) {
        cout << "No events to display." << endl;
        return;
    }
    for (const EventManager& e : EventBook) {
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
void EventManager::UpdateEvent() { //Dylan

}
void EventManager::DeleteEvent(int number) { //Dylan
    for (auto it = EventBook.begin(); it != EventBook.end(); ++it) {
        if (it->Eventnumber == number) {
            EventBook.erase(it);
            cout << "Event " << number << " deleted" << endl;
            return;
        }
    }
    cout << "No event with number " << number << " found" << endl;
}
