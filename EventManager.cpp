#include "EventManager.h"
#include <vector>
#include <iostream>

using namespace std;
EventManager::EventManager() {
    string name = eventName;
    string type = eventType;
    string status = eventStatus;
    string loc = location;
    string date = eventDate;
    int price = standardPrice;
    int capacity = Eventcapacity;
    int EIN = Eventnumber;
}
EventManager::~EventManager() {

}
EventManager::EventManager(string a, string b, string c, string d, string e, int f, int g, int h) {
    eventName = a;
    eventType = b;
    eventStatus = c;
    location =d;
    eventDate=e;
    standardPrice=f;
    Eventcapacity=g;
    Eventnumber=h;
}
void EventManager::CreateEvent() {
    int user_input;
    do {
        string name, type, status, loc, date;
        int price, capacity, E_number;
        vector <EventManager>EventBook;
        cout<<"Enter the Name of the event: "<<endl;
        getline(cin>>ws, name);
        cout<<"Enter the type of the event: "<<endl;
        cin>>type;
        cout<<"Enter the status of the event: "<<endl;
        cin>>status;
        cout<<"Enter the location of the event: "<<endl;
        cin>>loc;
        cout<<"Enter the date of the event: "<<endl;
        cin>>date;
        cout<<"Enter the price of the event: "<<endl;
        cin>>price;
        cout<<"Enter the capacity of the event: "<<endl;
        cin>>capacity;
        EventManager Event(name, type, status, loc, date, price, capacity, E_number);
        EventBook.push_back(Event);
        while (user_input != 1 && user_input != 2)
        {
        cout<<"Do you wish to continue?\n"
              "1.Yes\n"
              "2.No "<<endl;
        cin>>user_input;
        }
    } while (user_input != 2);
}
void EventManager::UpdateEvent() {

}
void EventManager::DeleteEvent() {

}
