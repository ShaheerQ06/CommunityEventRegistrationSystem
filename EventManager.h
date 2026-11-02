//
// Created by dylan on 11/1/2026.
//

#ifndef FINALPROJECT_EVENTMANAGER_H
#define FINALPROJECT_EVENTMANAGER_H
#include <string>
#include <vector>

using namespace std;

class EventManager {
    private:
    string eventName;
    string eventType;
    string eventStatus;
    string eventDate;
    string location;
    int standardPrice;
    int Eventcapacity;
    int Eventnumber; // Event identification number
    vector <EventManager>EventBook; // Vector of data type Class
    int nextEventNumber; // next number to hand out; never reused after a delete


    public:
    EventManager();
    EventManager(string a, string b, string c, string d, string e, int f, int g, int h);
    void CreateEvent();
    void DisplayEvent();
    void DeleteEvent(int Eventnumber);
    void UpdateEvent();
    string GetEventName(int i);
    string GetEventStatus(int i);
    string GetEventDate(int i);
    string GetEventLocation(int i);

};


#endif //FINALPROJECT_EVENTMANAGER_H
