/**
*Event.cpp:
*Implementation file for the Event class.
*
*@author Shaheer Qureshi, Dylan Oliva
*/

#include "Event.h"
using namespace std;
/**
 * Default constructor. Creates an empty Event.
 */
Event::Event() { //Constructor for the class; initializes - shaheer
  string eventName = " ";
  string eventType = " ";
  string eventStatus = " ";
  string eventDate = " ";
  string location = " ";
  int standardPrice = 0;
  int eventCapacity = 0;
  int eventNumber = 0; // Event identification number
}
/**
 * Parameterized constructor. Creates an Event with all of its details.
 *
 * @param a  the event name
 * @param b  the event type
 * @param c  the event status
 * @param d  the event location
 * @param e  the event date (MM/DD/YYYY)
 * @param ST the event start time (e.g. "6:30 PM")
 * @param f  the standard ticket price
 * @param g  the maximum capacity
 * @param h  the event number (EIN)
 */
Event::Event(string a, string b, string c, string d, string e, string ST, int f, int g, int h) { //Parameterized constructor for the class - shaheer
  eventName = a;
  eventType = b;
  eventStatus = c;
  location = d;
  eventDate= e;
  eventStartTime = ST;
  standardPrice= f;
  eventCapacity= g;
  eventNumber= h;
}
/**Function GetEventName begins with program execution
*@return private string attribute eventName
*/
string Event::GetEventName() {return eventName;}
/**Function GetEventType begins with program execution
*@return private string attribute eventType
*/
string Event::GetEventType() {return eventType;}
/**Function GetEventStatus begins with program execution
*@return private string attribute eventStatus
*/
string Event::GetEventStatus() {return eventStatus;}
/**Function GetEventLocation begins with program execution
*@return private string attribute location
*/
string Event::GetEventLocation() {return location;}
/**Function GetEventDate begins with program execution
*@return private string attribute eventData
*/
string Event::GetEventDate() {return eventDate;}
/**Function GetEventPrice begins with program execution
*@return private integer attribute standardPrice
*/
int Event::GetEventPrice() {return standardPrice;}
/**Function GetEventCapacity begins with program execution
*@return private integer attribute eventCapacity
*/
int Event::GetEventCapacity() {return eventCapacity;}
/**Function GetEventNumber begins with program execution
*@return private integer attribute eventNumber
*/
int Event::GetEventNumber() {return eventNumber;}

/**
 * Checks whether the event has reached its capacity.
 * The waitlist is not counted, only registered attendees.
 *
 * @return true if registered attendees >= capacity, otherwise false
 */
bool Event::IsFull() {
  return static_cast<int>(registeredAttendees.size()) >= GetEventCapacity();
}

/**
 * Checks whether a person is registered for this event.
 * Attendees are matched by name.
 *
 * @param attendeeName the name to look for
 * @return true if that name is in the registered list, otherwise false
 */
bool Event::IsAttendeeRegistered(const std::string& attendeeName) const {
  for (const Attendee& a : registeredAttendees) {
     if (a.getName() == attendeeName) {
        return true;
     }
  }
  return false;
}

/**
 * Registers an attendee for this event.
 * Fails if the event is full or the attendee is already registered.
 *
 * @param attendee the attendee to register
 * @return true if the attendee was added, false if the event is full or they are already registered
 */
bool Event::AddAttendee(const Attendee& attendee) {
  if (IsFull() || IsAttendeeRegistered(attendee.getName())) {
     return false;
  }
  registeredAttendees.push_back(attendee);
  return true;
}

/**
 * Gets how many attendees are registered for this event.
 * @return the number of registered attendees
 */
int Event::GetRegisteredCount() const {
  return static_cast<int>(registeredAttendees.size());
}

/**
 * Prints the registered attendees as a numbered list.
 * Prints a message instead if nobody is registered.
 */
void Event::ListRegisteredAttendees() const {
  if (registeredAttendees.empty()) {
     cout << "No attendees registered for this event." << endl;
     return;
  }
  for (size_t i = 0; i < registeredAttendees.size(); i++) {
     cout << (i + 1) << ". " << registeredAttendees[i].getName() << endl;
  }
}

/**
 * Checks whether a person is on the waitlist for this event.
 * Attendees are matched by name.
 *
 * @param attendeeName the name to look for
 * @return true if that name is on the waitlist, otherwise false
 */
bool Event::IsAttendeeWaitlisted(const string& attendeeName) const {
  for (const Attendee& a : waitlist) {
     if (a.getName() == attendeeName) {
        return true;
     }
  }
  return false;
}

/**
 * Adds an attendee to the end of the waitlist.
 * Fails if they are already registered or already waitlisted.
 *
 * @param attendee the attendee to waitlist
 * @return true if they were added, false if they are already registered or waitlisted
 */
bool Event::AddToWaitlist(const Attendee& attendee) {
  if (IsAttendeeRegistered(attendee.getName()) || IsAttendeeWaitlisted(attendee.getName())) {
     return false;
  }
  waitlist.push_back(attendee);
  return true;
}

/**
 * Prints the waitlist as a numbered list, in the order people will be promoted.
 * Prints a message instead if the waitlist is empty.
 */
void Event::ListWaitlist() const {
  if (waitlist.empty()) {
     cout << "Waitlist is empty." << endl;
     return;
  }
  for (size_t i = 0; i < waitlist.size(); i++) {
     cout << (i + 1) << ". " << waitlist[i].getName() << endl;
  }
}
/**
 * Removes a registered attendee by position.
 * If someone is waiting and a spot is now open, the first person on the
 * waitlist is moved into the registered list automatically.
 *
 * @param index        position in the registered list (0-based)
 * @param removedName  filled with the name of the person removed
 * @param promotedName filled with the name of the person promoted from the
 *                     waitlist, or "" if nobody was promoted
 * @return true if someone was removed, false if the index was out of range
 */
bool Event::RemoveRegisteredAttendee(int index, string& removedName, string& promotedName) {
  if (index < 0 || index >= static_cast<int>(registeredAttendees.size())) {
     return false;
  }


  removedName = registeredAttendees[index].getName();
  registeredAttendees.erase(registeredAttendees.begin() + index);


  promotedName = "";
  if (!waitlist.empty() && !IsFull()) {
     Attendee nextAttendee = waitlist.front();
     waitlist.erase(waitlist.begin());
     registeredAttendees.push_back(nextAttendee);
     promotedName = nextAttendee.getName();
  }


  return true;
}

/**
 * Removes a person from the waitlist by position.
 *
 * @param index       position in the waitlist (0-based)
 * @param removedName filled with the name of the person removed
 * @return true if someone was removed, false if the index was out of range
 */
bool Event::RemoveWaitlistedAttendee(int index, string& removedName) {
  if (index < 0 || index >= static_cast<int>(waitlist.size())) {
     return false;
  }


  removedName = waitlist[index].getName();
  waitlist.erase(waitlist.begin() + index);
  return true;
}
/**
 * Removes a person from this event by name, whether they are registered
 * or waitlisted. Used when an attendee is deleted from the system entirely.
 * Removing a registered attendee may promote the first person on the waitlist.
 *
 * @param attendeeName the name of the person to remove
 * @param wasRegistered set to true if they held a registered spot (so a refund
 *                      applies), false if they were only waitlisted or not found
 * @param promotedName  filled with the name of the person promoted from the
 *                      waitlist, or "" if nobody was promoted
 * @return true if the person was found and removed, otherwise false
 */
bool Event::RemoveAttendeeByName(const string& attendeeName, bool& wasRegistered, string& promotedName) {
    wasRegistered = false;
    promotedName = "";
    string removed;

    for (size_t i = 0; i < registeredAttendees.size(); i++) {
        if (registeredAttendees[i].getName() == attendeeName) {
            wasRegistered = true;
            return RemoveRegisteredAttendee(static_cast<int>(i), removed, promotedName);
        }
    }
    for (size_t i = 0; i < waitlist.size(); i++) {
        if (waitlist[i].getName() == attendeeName) {
            return RemoveWaitlistedAttendee(static_cast<int>(i), removed);
        }
    }
    return false;
}

/**
 * Finds the available space in an event left
 * @return available spaces in event; returns 0 if waitlist is occupied
 */
int Event::GetAvailableSpaces() const {
    int available = eventCapacity - registeredAttendees.size();
    if (available < 0) {
        available = 0;
    }
    return available;
}
/** Prints the available spaces report (Event details, occupied, waitlist and total capacity). */
void Event::DisplayAvailableSpace() const {
    cout << "Event #" << eventNumber << " - " << eventName << "\n";
    cout << "Status: " << eventStatus << "\n";
    cout << "Registered: " << registeredAttendees.size() << " / " << eventCapacity << "\n";
    cout << "Available Spaces: " << GetAvailableSpaces() << "\n";
    cout << "Waitlist: " << waitlist.size() << "\n\n";
}