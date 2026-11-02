#include "EventManager.h"
#include <vector>
#include <iostream>

using namespace std;
EventManager::EventManager() {
    eventName = "";
    eventType = "";
    eventStatus = "";
    eventDate = "";
    location = "";
    standardPrice = 0;
    Eventcapacity = 0;
    Eventnumber = 0;
    nextEventNumber = 1;
}
EventManager::EventManager(string a, string b, string c, string d, string e, int f, int g, int h) {
    eventName = a;
    eventType = b;
    eventStatus = c;
    location = d;
    eventDate = e;
    standardPrice = f;
    Eventcapacity = g;
    Eventnumber = h;
    nextEventNumber = 1;
}
EventManager::~EventManager() {

}
void EventManager::CreateEvent() {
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
        getline (cin>>ws, loc);
        cout<<"Enter the date of the event(Format Month-Day-Year): "<<endl;
        cin>>date;
        cout<<"Enter the price of the event: "<<endl;
        cin>>price;
        cout<<"Enter the capacity of the event: "<<endl;
        cin>>capacity;
        E_number = nextEventNumber++;
        EventManager Event(name, type, status, loc, date, price, capacity, E_number);
        EventBook.push_back(Event);
        cout << "Event created with number " << E_number << endl;
        cout<<"Do you wish to continue?\n"
              "1.Yes\n"
              "2.No "<<endl;
        cin>>user_input;
    } while (user_input != 2);
}
void EventManager::UpdateEvent() {

}
void EventManager::DeleteEvent(int number) {
    for (auto it = EventBook.begin(); it != EventBook.end(); ++it) {
        if (it->Eventnumber == number) {
            EventBook.erase(it);
            cout << "Event " << number << " deleted" << endl;
            return;
        }
    }
    cout << "No event with number " << number << " found" << endl;
}
