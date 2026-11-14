//
// Created by squre on 11/14/2026.
//

#include "Event.h"

//camelCased name for all 3 integers - shaheer
//changed EIN to eventNumber - shaheer
//migrated code (constructor & parameterized constructor) that was in EventManager class to be here - shaheer
//migrated getters from EventManager class - shaheer

using namespace std;

Event::Event() {
    string eventName = " ";
    string eventType = " ";
    string eventStatus = " ";
    string eventDate = " ";
    string location = " ";
    int standardPrice = 0;
    int eventCapacity = 0;
    int eventNumber = 0; // Event identification number
}
Event::Event(string a, string b, string c, string d, string e, int f, int g, int h) {
    eventName = a;
    eventType = b;
    eventStatus = c;
    location = d;
    eventDate= e;
    standardPrice= f;
    eventCapacity= g;
    eventNumber= h;
}
string Event::GetEventName() {return eventName;}
string Event::GetEventType() {return eventType;}
string Event::GetEventStatus() {return eventStatus;}
string Event::GetEventLocation() {return location;}
string Event::GetEventDate() {return eventDate;}
int Event::GetEventPrice() {return standardPrice;}
int Event::GetEventCapacity() {return eventCapacity;}
int Event::GetEventNumber() {return eventNumber;}
