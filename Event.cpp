/**
*Event.cpp:
*Implementation file for the Event class.
*@author Shaheer Qureshi, Dylan Oliva, Zawad Zaman
*/

#include "Event.h"
//camelCased name for all 3 integers - shaheer
//changed EIN to eventNumber - shaheer
//migrated code (constructor & parameterized constructor) that was in EventManager class to be here - shaheer
//migrated getters from EventManager class - shaheer

using namespace std;

/** Initializes event information. */
Event::Event() { //Constructor for the class; initializes - shaheer
   // Initialize the actual class variables, not local copies - Zawad
   eventName = " ";
   eventType = " ";
   eventStatus = " ";
   eventDate = " ";
   location = " ";
   eventStartTime = " ";
   standardPrice = 0;
   eventCapacity = 0;
   eventNumber = 0;
}
/** Initializes event information. */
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
/** @return event name. */
string Event::GetEventName() {return eventName;}
/** @return event type. */
string Event::GetEventType() {return eventType;}
/** @return event status. */
string Event::GetEventStatus() {return eventStatus;}
/** @return location. */
string Event::GetEventLocation() {return location;}
/** @return event date. */
string Event::GetEventDate() {return eventDate;}
/** @return standard price. */
int Event::GetEventPrice() {return standardPrice;}
/** @return event capacity. */
int Event::GetEventCapacity() {return eventCapacity;}
/** @return event number. */
int Event::GetEventNumber() {return eventNumber;}

/** Checks if the event has reached capacity. */
bool Event::IsFull() {
   return GetRegisteredCount() >= GetEventCapacity();
}

/** Checks if a person is registered. */
bool Event::IsAttendeeRegistered(const std::string& attendeeName) const {
   for (const Attendee& a : registeredAttendees) {
      if (a.getName() == attendeeName) {
         return true;
      }
   }
   return false;
}

/**
 * Adds an attendee if a spot is available.
 * @param attendee Person registering.
 * @return True if added.
 */
bool Event::AddAttendee(const Attendee& attendee) {
   // Do not register inactive or already waitlisted attendees - Zawad
   if (!attendee.getIsActive() || IsFull() || IsAttendeeRegistered(attendee.getName())
       || IsAttendeeWaitlisted(attendee.getName())) {
      return false;
   }
   registeredAttendees.push_back(attendee);
   return true;
}

/** Returns the number of confirmed attendees. */
int Event::GetRegisteredCount() const {
   return registeredAttendees.size();
}

/** Displays the confirmed roster. */
void Event::ListRegisteredAttendees() const {
   if (registeredAttendees.empty()) {
      cout << "No attendees registered for this event." << endl;
      return;
   }
   for (size_t i = 0; i < registeredAttendees.size(); i++) {
      cout << (i + 1) << ". " << registeredAttendees[i].getName() << endl;
   }
}

/** Checks if a person is on the waitlist. */
bool Event::IsAttendeeWaitlisted(const string& attendeeName) const {
   for (const Attendee& a : waitlist) {
      if (a.getName() == attendeeName) {
         return true;
      }
   }
   return false;
}

/**
 * Adds an attendee to the waiting list.
 * @param attendee Person joining the list.
 * @return True if added.
 */
bool Event::AddToWaitlist(const Attendee& attendee) {
   // Only active attendees can join a full event's waitlist - Zawad
   if (!attendee.getIsActive() || !IsFull() || IsAttendeeRegistered(attendee.getName())
       || IsAttendeeWaitlisted(attendee.getName())) {
      return false;
   }
   waitlist.push_back(attendee);
   return true;
}

/** Displays the waitlist in order. */
void Event::ListWaitlist() const {
   if (waitlist.empty()) {
      cout << "Waitlist is empty." << endl;
      return;
   }
   for (size_t i = 0; i < waitlist.size(); i++) {
      cout << (i + 1) << ". " << waitlist[i].getName() << endl;
   }
}
/** Removes a confirmed attendee by index.
 * @param index Position in the roster.
 * @param removedName Name of the removed attendee.
 * @param promotedName Cleared here; promotion is handled by EventManager.
 * @return True if removed.
 */
bool Event::RemoveRegisteredAttendee(int index, string& removedName, string& promotedName) {
   if (index < 0 || index >= GetRegisteredCount()) {
      return false;
   }
   removedName = registeredAttendees[index].getName();
   registeredAttendees.erase(registeredAttendees.begin() + index);
   promotedName = ""; // Manager promotes only when the event is still open.
   return true;
}

/** Removes a waiting attendee by index. */
bool Event::RemoveWaitlistedAttendee(int index, string& removedName) {
   if (index < 0 || index >= GetWaitlistCount()) {
      return false;
   }
   removedName = waitlist[index].getName();
   waitlist.erase(waitlist.begin() + index);
   return true;
}

/** Moves the first eligible person into an open event. */
bool Event::PromoteAttendee(int daysBefore, string& name, int& discount, const string& eventOrg) {
    if (daysBefore < 0 || eventStatus != "Open" || IsFull()) return false;
    while (!waitlist.empty()) {
        Attendee person = waitlist[0];
        waitlist.erase(waitlist.begin());
        if (AddAttendee(person)) {
            name = person.getName();
            discount = person.getHighestDiscountBasisPoints(daysBefore, eventOrg);
            return true;
        }
    }
    return false;
}

/** Cancels the event and clears both lists. */
void Event::Cancel() {
    eventStatus = "Cancelled";
    registeredAttendees.clear();
    waitlist.clear();
}

// Definitions moved out of the header.
/** Returns the start time. */
string Event::GetEventStartTime() const {
    return eventStartTime;
}

/** Updates the event name. */
void Event::SetEventName(const string& v) {
    eventName = v;
}

/** Updates the category. */
void Event::SetEventType(const string& v) {
    eventType = v;
}

/** Updates the status. */
void Event::SetEventStatus(const string& v) {
    eventStatus = v;
}

/** Updates the location. */
void Event::SetEventLocation(const string& v) {
    location = v;
}

/** Updates the date. */
void Event::SetEventDate(const string& v) {
    eventDate = v;
}

/** Updates the start time. */
void Event::SetEventStartTime(const string& v) {
    eventStartTime = v;
}

/** Updates the price. */
void Event::SetEventPrice(int v) {
    standardPrice = v;
}

/** Updates the capacity. */
void Event::SetEventCapacity(int v) {
    eventCapacity = v;
}

/** Returns the number of waiting attendees. */
int Event::GetWaitlistCount() const {
    return waitlist.size();
}
