//
// Created by dylan on 11/1/2026.
//

#ifndef FINALPROJECT_EVENTMANAGER_H
#define FINALPROJECT_EVENTMANAGER_H
#include <string>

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


    public:
    EventManager();
    EventManager(string a, string b, string c, string d, string e, int f, int g, int h);
    ~EventManager();
    void CreateEvent();
    void DeleteEvent();
    void UpdateEvent();



};


#endif //FINALPROJECT_EVENTMANAGER_H
