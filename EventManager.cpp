#include "EventManager.h"
#include <vector>
#include <iostream>
#include <string>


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
EventManager::EventManager(string a, string b, string c, string d, string e, int f, int g, int h) { // Shaheer
    eventName = a;
    eventType = b;
    eventStatus = c;
    location = d;
    eventDate= e;
    standardPrice= f;
    Eventcapacity= g;
    Eventnumber= h;
}
void EventManager::CreateEvent() { //Shaheer - Asks for user info for an event, sends all data into a temporary object, adds that object to a vector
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
    //Shaheer's Version of name based searching

    /*string searcher;
    cout<<"Search: "<<endl;
    getline(cin>>ws, searcher);
    for (size_t i = 0; i < EventBook.size(); i++) {
        if (searcher == GetEventName(i)) {
            cout << EventBook[i].eventName << endl;
            cout << EventBook[i].eventType << endl;
            cout << EventBook[i].eventStatus << endl;
            cout << EventBook[i].eventDate << endl;
            cout << EventBook[i].location << endl;
            cout << EventBook[i].standardPrice << endl;
            cout << EventBook[i].Eventcapacity << endl;
            cout << EventBook[i].Eventnumber << endl;
        }
        else
        {
            cout << "Not found!" << endl;
        }
    }*/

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
//Shaheer - Getter functions
string EventManager::GetEventName(int i) {
    return EventBook[i].eventName;
}
string EventManager::GetEventStatus(int i) {
    return EventBook[i].eventStatus;
}
string EventManager::GetEventDate(int i) {
    return EventBook[i].eventDate;
}
string EventManager::GetEventLocation(int i) {
    return EventBook[i].location;
}