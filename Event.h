/**
*Event.h:
*Header file for the Event class.
*
*@author Shaheer Qureshi, Dylan Oliva
*/
#ifndef FINALPROJECT_EVENT_H
#define FINALPROJECT_EVENT_H
#include <string>
#include "Attendee.h"
#include <vector>

//*1 new class; allows using event datatype for vector & isolates code to avoid sandwiching of code - shaheer
//*2 cant make out what this variable is for - shaheer
//*3 constructor & parameterized constructor to allow for dynamically stored objects in a vector - shaheer
//*4 getters initialized; moved from EventManager header file - shaheer

using namespace std;
//*1
/**
 * Represents one community event.
 * Stores event details and manages the registered attendees and waitlist.
 */
class Event {
   string eventName;
   string eventType;
   string eventStatus;
   string eventDate;
   string location;
   int standardPrice;
   int eventCapacity;
   int eventNumber; // Event identification number
   int nextEventNumber; // Reserved field; event numbers are currently entered by users
   string eventStartTime;
   vector<Attendee> registeredAttendees;
   vector<Attendee> waitlist;
   //*2
   //*3
public:
   Event();
   Event(string a, string b, string c, string d, string e, string ST, int f, int g, int h);
   //*4
   string GetEventName();
   string GetEventType();
   string GetEventStatus();
   string GetEventDate();
   string GetEventLocation();
   int GetEventPrice();
   int GetEventCapacity();
   int GetEventNumber();
   string GetEventStartTime() const { return eventStartTime; }


   void SetEventName(const string& v)     { eventName = v; }
   void SetEventType(const string& v)     { eventType = v; }
   void SetEventStatus(const string& v)   { eventStatus = v; }
   void SetEventLocation(const string& v) { location = v; }
   void SetEventDate(const string& v)     { eventDate = v; }
   void SetEventStartTime(const string& v){ eventStartTime = v; }
   void SetEventPrice(int v)              { standardPrice = v; }
   void SetEventCapacity(int v)           { eventCapacity = v; }


   bool IsFull();
   bool IsAttendeeRegistered(const std::string& attendeeName) const;
   bool AddAttendee(const Attendee& attendee);
   int GetRegisteredCount() const;
   void ListRegisteredAttendees() const;


   bool IsAttendeeWaitlisted(const string& attendeeName) const;
   bool AddToWaitlist(const Attendee& attendee);
   int GetWaitlistCount() const { return static_cast<int>(waitlist.size()); }
   void ListWaitlist() const;


   bool RemoveRegisteredAttendee(int index, string& removedName, string& promotedName);
   bool RemoveWaitlistedAttendee(int index, string& removedName);

   bool RemoveAttendeeByName(const string& attendeeName, bool& wasRegistered, string& promotedName);

   // Declared but not used; EventManager handles event persistence.
   void SaveToFile(ostream& out);
   void LoadFromFile(istream& in);

   int GetAvailableSpaces() const;
   void DisplayAvailableSpace() const;
};

#endif //FINALPROJECT_EVENT_H



