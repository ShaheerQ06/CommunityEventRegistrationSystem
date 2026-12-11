/**
*EventManager.h:
*Header file for the EventManager class.
*
*@author Shaheer Qureshi, Dylan Oliva
*/
#ifndef FINALPROJECT_EVENTMANAGER_H
#define FINALPROJECT_EVENTMANAGER_H
#include <string>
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
/**
 * Manages the collection of events and the payment ledger.
 * Coordinates event operations, registration, refunds and saved event records.
 */
class EventManager {
private:
    vector<Event> EventBook; //*2
    Money Ledger;
public:
    EventManager(); //*3
    void CreateEvent(Organization& Org); //Creates the Event
    void DisplayEvent(int searchType); //Search and display a matching event
    void DeleteEvent(); //Deletes an event due to event number
    void UpdateEvent(); //Update selected event details
    void DisplayAttendeeEvents(const vector<Attendee>& attendeeList); //Search and display a matching event attendees are registered for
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


    void RegisterAttendee(const std::vector<Attendee>& attendeeList);
    void RemoveAttendee();
    void RemoveAttendeeEntirely(Organization& Org);

    void DisplayRevenue();
    void DisplayAvailableSpace();

    void SaveToFile(ostream& out, const vector<Attendee>& people);
    void LoadFromFile(istream& in, const vector<Attendee>& people);
};


#endif //FINALPROJECT_EVENTMANAGER_H



