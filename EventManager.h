/**
*EventManager.h:
*Header file for the EventManager class.
*
*@author Shaheer Qureshi, Dylan Oliva, Zawad Zaman
*/

#ifndef FINALPROJECT_EVENTMANAGER_H
#define FINALPROJECT_EVENTMANAGER_H
#include <string>
#include <fstream>
#include <vector>
#include "Event.h"
#include "Organization.h"
#include "Money.h"

//*1 removed private member variables as we now have them in Event class - shaheer
//*2 made a vector of datatype Event, to store an array of temporary objects in a permanent private variable (the temporary objects in createEvent function
//are not lost as this private variable stores them) - shaheer
//*3 the constructor for this event remains of course - shaheer
//*4 getter functions for the vector/objects - shaheer
using namespace std;
//*1
class EventManager {
private:
    vector<Event> EventBook; //*2
    Money Ledger;
    void PromoteWaitlist(Event& e, int daysBefore, const Organization& Org);
public:
    // Save and load this class - Zawad
    void Save(ofstream& out) const;
    bool Load(ifstream& in);
    EventManager(); //*3
    void CreateEvent(Organization& Org); //Creates the Event
    void DisplayEvent(int searchType); //Display all events
    void DeleteEvent(Organization& Org); //Deletes an event due to event number
    void UpdateEvent(const Organization& Org); //Update certain portions of the vent
    void DisplayAttendeeEvents(const vector<Attendee>& attendeeList); //Display all events attendees are registered for
    //*4
    string GetEventManagerName(int i);
    string GetEventManagerType(int i);
    string GetEventManagerStatus(int i);
    string GetEventManagerDate(int i);
    string GetEventManagerLocation(int i);
    int GetEventManagerPrice(int i);
    int GetEventManagerCapacity(int i);
    int GetEventManagerEIN(int i);
    string GetEventManagerStartTime(int i);

    void RegisterAttendee(const Organization& Org);
    void RemoveAttendee(const Organization& Org);

    void DisplayRevenue();
    void RemoveOrganizationAttendee(Organization& Org);

};

#endif //FINALPROJECT_EVENTMANAGER_H
