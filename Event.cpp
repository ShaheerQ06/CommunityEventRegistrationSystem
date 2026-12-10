/**
*Event.cpp:
*Implementation file for the Event class.
*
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

/** Checks if the event has reached capacity. */
bool Event::IsFull() {
   return static_cast<int>(registeredAttendees.size()) >= GetEventCapacity();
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
   return static_cast<int>(registeredAttendees.size());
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
   if (index < 0 || index >= static_cast<int>(registeredAttendees.size())) {
      return false;
   }

   removedName = registeredAttendees[index].getName();
   registeredAttendees.erase(registeredAttendees.begin() + index);

   promotedName = ""; // Manager promotes only when the event is still open.
   return true;
}

/** Removes a waiting attendee by index. */
bool Event::RemoveWaitlistedAttendee(int index, string& removedName) {
   if (index < 0 || index >= static_cast<int>(waitlist.size())) {
      return false;
   }

   removedName = waitlist[index].getName();
   waitlist.erase(waitlist.begin() + index);
   return true;
}

/** Moves the first eligible person into an open event. */
bool Event::PromoteAttendee(int daysBefore, string& name, int& discount) {
    if (daysBefore < 0 || eventStatus != "Open" || IsFull()) return false;
    while (!waitlist.empty()) {
        Attendee person = waitlist[0];
        waitlist.erase(waitlist.begin());
        if (AddAttendee(person)) {
            name = person.getName();
            discount = person.getHighestDiscountBasisPoints(daysBefore);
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
