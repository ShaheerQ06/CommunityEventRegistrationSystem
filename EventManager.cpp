/**
*EventManager.cpp:
*Implementation file for the EventManager class.
*
*@author Shaheer Qureshi, Dylan Oliva
*/

#include "EventManager.h"
#include <vector>
#include <iostream>
#include <string>
#include "Event.h"
//comments
//*1 transferred the code block (initializing variables) dylan made in this constructor, into the Event::Event(){} constructor - shaheer
//*2 removed the parameterized constructor that shaheer made - shaheer
//*3 my version of name based searching - shaheer
//*5 made new getter functions for EventManager using Event class getters as they contain all of the private variable we need to 'get' - shaheer
using namespace std;
/** Constructor. Creates an empty EventManager. */
EventManager::EventManager() {} //Constructor for the class; initializes (Dylan)
//*1
//*2
/**
 * Asks the user for an event's details, adds it to EventBook, and links it
 * to an organization. Repeats until the user chooses to stop.
 * @param Org the Organization object, used to pick which organization the event belongs to
 */
void EventManager::CreateEvent(Organization& Org){ //asks user info for an event, sends all data into a temporary object, adds that object to a private vector in EventManager
  int user_input = 0;
  do {
      string name, type, status, loc, date, startTime;
      int price, capacity, E_number;
      cin.ignore();
      cout<<"Enter the Name of the event: "<<endl;
      getline(cin, name, '\n'); //Getline will include whitespace in the answer
      cout<<"Enter the type of the event: "<<endl;
      getline(cin, type, '\n');
      cout<<"Enter the status of the event: "<<endl;
      getline(cin, status, '\n');
      cout<<"Enter the location of the event: "<<endl;
      getline(cin, loc, '\n');
      cout<<"Enter the date of the event (MM/DD/YYYY): "<<endl;
      getline(cin, date, '\n');
      cout<<"Enter the start time of the event (e.g. 6:30 PM): "<<endl;
      getline(cin, startTime, '\n');
      cout<<"Enter the price of the event: "<<endl;
      cin>>price;
      cout<<"Enter the capacity of the event: "<<endl;
      cin>>capacity;
      cout<<"Enter the EIN of the event: "<<endl;
      cin>> E_number;
      Event New_Event(name, type, status, loc, date, startTime, price, capacity, E_number);
      EventBook.push_back(New_Event);
      int orgChoice = 0;
      do {
          cout << "Which organization is this event for?" << endl;
          Org.ListOrgs();
          cout << "Enter number: ";
          cin >> orgChoice;
      } while (orgChoice < 1 || orgChoice > Org.GetOrgCount());
      Org.AddEventToOrg(orgChoice - 1, E_number);
      cout << "Event added to organization." << endl;


      do {
          cout<<"Do you wish to continue?\n"
           "1.Yes\n"
           "2.No "<<endl;
          cin>>user_input;
      } while(user_input != 1 && user_input != 2);
  } while (user_input != 2);
}
/**
 * Searches for an event and prints its details, attendees and waitlist.
 * @param searchType 1 = name, 2 = type, 3 = date, 4 = location
 */
void EventManager::DisplayEvent(int searchType) {
   //Dylan
   if (EventBook.empty()) {
       cout << "No events to display." << endl;
       return;
   }
   //*3
   string searcher;
   if (searchType == 1) {
       cout << "Search: " << endl;
       getline(cin >> ws, searcher);
       bool found = false;
       for (size_t i = 0; i < EventBook.size(); i++) {
           if (searcher == GetEventManagerName(i)) {
               found = true;
               cout << "Name: " << GetEventManagerName(i) << endl;
               cout << "Type: " << GetEventManagerType(i) << endl;
               cout << "Status: " << GetEventManagerStatus(i) << endl;
               cout << "Location: " << GetEventManagerLocation(i) << endl;
               cout << "Date: " << GetEventManagerDate(i) << endl;
               cout << "Start Time: " << GetEventManagerStartTime(i) << endl;
               cout << "Price: " << GetEventManagerPrice(i) << endl;
               cout << "Capacity: " << GetEventManagerCapacity(i) << endl;
               cout << "EIN: " << GetEventManagerEIN(i) << endl;
               cout << "Attendees (" << EventBook[i].GetRegisteredCount()
                    << "/" << GetEventManagerCapacity(i) << "):" << endl;
               EventBook[i].ListRegisteredAttendees();
               cout << "Waitlist (" << EventBook[i].GetWaitlistCount() << "):" << endl;
               EventBook[i].ListWaitlist();
               return;
           }
       }
       if (found == false) {
           cout << "Event not found." << endl;
       }
   }
   if (searchType == 2) {
       cout << "Search: " << endl;
       getline(cin >> ws, searcher);
       bool found = false;
       for (size_t i = 0; i < EventBook.size(); i++) {
           if (searcher == GetEventManagerType(i)) {
               found = true;
               cout << "Name: " << GetEventManagerName(i) << endl;
               cout << "Type: " << GetEventManagerType(i) << endl;
               cout << "Status: " << GetEventManagerStatus(i) << endl;
               cout << "Location: " << GetEventManagerLocation(i) << endl;
               cout << "Date: " << GetEventManagerDate(i) << endl;
               cout << "Start Time: " << GetEventManagerStartTime(i) << endl;
               cout << "Price: " << GetEventManagerPrice(i) << endl;
               cout << "Capacity: " << GetEventManagerCapacity(i) << endl;
               cout << "EIN: " << GetEventManagerEIN(i) << endl;
               cout << "Attendees (" << EventBook[i].GetRegisteredCount()
                    << "/" << GetEventManagerCapacity(i) << "):" << endl;
               EventBook[i].ListRegisteredAttendees();
               cout << "Waitlist (" << EventBook[i].GetWaitlistCount() << "):" << endl;
               EventBook[i].ListWaitlist();
               return;
           }
       }
       if (found == false) {
           cout << "Event not found." << endl;
       }
   }
   if (searchType == 3) {
       cout << "Search: " << endl;
       getline(cin >> ws, searcher);
       bool found = false;
       for (size_t i = 0; i < EventBook.size(); i++) {
           if (searcher == GetEventManagerDate(i)) {
               found = true;
               cout << "Name: " << GetEventManagerName(i) << endl;
               cout << "Type: " << GetEventManagerType(i) << endl;
               cout << "Status: " << GetEventManagerStatus(i) << endl;
               cout << "Location: " << GetEventManagerLocation(i) << endl;
               cout << "Date: " << GetEventManagerDate(i) << endl;
               cout << "Start Time: " << GetEventManagerStartTime(i) << endl;
               cout << "Price: " << GetEventManagerPrice(i) << endl;
               cout << "Capacity: " << GetEventManagerCapacity(i) << endl;
               cout << "EIN: " << GetEventManagerEIN(i) << endl;
               cout << "Attendees (" << EventBook[i].GetRegisteredCount()
                    << "/" << GetEventManagerCapacity(i) << "):" << endl;
               EventBook[i].ListRegisteredAttendees();
               cout << "Waitlist (" << EventBook[i].GetWaitlistCount() << "):" << endl;
               EventBook[i].ListWaitlist();
               return;
           }
       }
       if (found == false) {
           cout << "Event not found." << endl;
       }
   }
   if (searchType == 4) {
       cout << "Search: " << endl;
       getline(cin >> ws, searcher);
       bool found = false;
       for (size_t i = 0; i < EventBook.size(); i++) {
           if (searcher == GetEventManagerLocation(i)) {
               found = true;
               cout << "Name: " << GetEventManagerName(i) << endl;
               cout << "Type: " << GetEventManagerType(i) << endl;
               cout << "Status: " << GetEventManagerStatus(i) << endl;
               cout << "Location: " << GetEventManagerLocation(i) << endl;
               cout << "Date: " << GetEventManagerDate(i) << endl;
               cout << "Start Time: " << GetEventManagerStartTime(i) << endl;
               cout << "Price: " << GetEventManagerPrice(i) << endl;
               cout << "Capacity: " << GetEventManagerCapacity(i) << endl;
               cout << "EIN: " << GetEventManagerEIN(i) << endl;
               cout << "Attendees (" << EventBook[i].GetRegisteredCount()
                    << "/" << GetEventManagerCapacity(i) << "):" << endl;
               EventBook[i].ListRegisteredAttendees();
               cout << "Waitlist (" << EventBook[i].GetWaitlistCount() << "):" << endl;
               EventBook[i].ListWaitlist();
               return;
           }
       }
       if (found == false) {
           cout << "Event not found." << endl;
       }
   }
}
//*5
/** @return the name of the event at position i */
string EventManager::GetEventManagerName(int i) {
  string a = EventBook[i].GetEventName();
  return a;
}
/** @return the type of the event at position i */
string EventManager::GetEventManagerType(int i) {
  string a = EventBook[i].GetEventType();
  return a;
}
/** @return the status of the event at position i */
string EventManager::GetEventManagerStatus(int i) {
  string a = EventBook[i].GetEventStatus();
  return a;
}
/** @return the date of the event at position i */
string EventManager::GetEventManagerDate(int i) {
  string a = EventBook[i].GetEventDate();
  return a;
}
/** @return the location of the event at position i */
string EventManager::GetEventManagerLocation(int i) {
  string a = EventBook[i].GetEventLocation();
  return a;
}
/** @return the price of the event at position i */
int EventManager::GetEventManagerPrice(int i) {
  int a = EventBook[i].GetEventPrice();
  return a;
}
/** @return the capacity of the event at position i */
int EventManager::GetEventManagerCapacity(int i) {
  int a = EventBook[i].GetEventCapacity();
  return a;
}
/** @return the EIN (event number) of the event at position i */
int EventManager::GetEventManagerEIN(int i) {
  int a = EventBook[i].GetEventNumber();
  return a;
}
/** @return the start time of the event at position i */
string EventManager::GetEventManagerStartTime(int i) {
   string a = EventBook[i].GetEventStartTime();
   return a;
}
/**
 * Finds an event by EIN and lets the user change one detail at a time
 * (name, type, status, location, date, start time, price or capacity).
 */
void EventManager::UpdateEvent() { //Dylan
   if (EventBook.empty()) {
       cout << "No events to update." << endl;
       return;
   }
   int ein;
   cout << "Enter the EIN of the event to update: " << endl;
   cin >> ein;
   // find the event
   int index = -1;
   for (size_t i = 0; i < EventBook.size(); i++) {
       if (EventBook[i].GetEventNumber() == ein) {
           index = i;
           break;
       }
   }
   if (index == -1) {
       cout << "No event with number " << ein << " found" << endl;
       return;
   }
   Event& e = EventBook[index];   // reference, so changes are saved in the vector
   int choice = 0;
   do {
       cout << "\nWhat would you like to update?\n"
               "1. Name\n"
               "2. Type\n"
               "3. Status\n"
               "4. Location\n"
               "5. Date (MM/DD/YYYY)\n"
               "6. Start Time\n"
               "7. Price\n"
               "8. Capacity\n"
               "9. Exit" << endl;
       cout << "Enter choice: ";
       cin >> choice;

       string text;
       int number;
       if (choice >= 1 && choice <= 6) {
           cout << "Enter the new value: " << endl;
           getline(cin >> ws, text);
           if (choice == 1) e.SetEventName(text);
           else if (choice == 2) e.SetEventType(text);
           else if (choice == 3) e.SetEventStatus(text);
           else if (choice == 4) e.SetEventLocation(text);
           else if (choice == 5) e.SetEventDate(text);
           else if (choice == 6) e.SetEventStartTime(text);
           cout << "Updated." << endl;
       }
       else if (choice == 7 || choice == 8) {
           cout << "Enter the new value: " << endl;
           cin >> number;
           if (choice == 7) e.SetEventPrice(number);
           else e.SetEventCapacity(number);
           cout << "Updated." << endl;
       }
       else if (choice != 9) {
           cout << "Invalid choice." << endl;
       }
   } while (choice != 9);
}
/**
 * Deletes the event with the EIN the user enters.
 * Prints a message if no event has that number.
 */
void EventManager::DeleteEvent() { //Dylan (Shaheer removed int number)
   if (EventBook.empty()) {
       cout << "No events to delete." << endl;
       return;
   }
   int EIN;
   cout << "Enter the number of the event to remove: " << endl;
   cin >> EIN;
  for (auto i = EventBook.begin(); i != EventBook.end(); ++i) {
      if (i->GetEventNumber() == EIN) {
          EventBook.erase(i);
          cout << "Event " << EIN << " deleted" << endl;
          return;
      }
  }
  cout << "No event with number " << EIN << " found" << endl;
}
/**
 * Registers an attendee for an event. If the event is full, the attendee is
 * put on the waitlist. Otherwise it applies their best discount and records the payment.
 * @param attendeeList the list of existing attendees to choose from
 */
void EventManager::RegisterAttendee(const vector<Attendee>& attendeeList) {
   if (EventBook.empty()) {
       cout << "No events available for registration." << endl;
       return;
   }
   if (attendeeList.empty()) {
       cout << "No attendees exist. Create an attendee first." << endl;
       return;
   }
   // 1. Pick an attendee
   int attendeeChoice = 0;
   do {
       cout << "\nSelect an attendee to register:" << endl;
       for (size_t i = 0; i < attendeeList.size(); i++) {
           cout << (i + 1) << ". " << attendeeList[i].getName() << endl;
       }
       cout << "Enter number: ";
       cin >> attendeeChoice;
   } while (attendeeChoice < 1 || attendeeChoice > static_cast<int>(attendeeList.size()));
   const Attendee& selectedAttendee = attendeeList[attendeeChoice - 1];
   // 2. Pick an event by EIN
   int ein;
   cout << "Enter the EIN of the event to register for: ";
   cin >> ein;
   int index = -1;
   for (size_t i = 0; i < EventBook.size(); i++) {
       if (EventBook[i].GetEventNumber() == ein) {
           index = static_cast<int>(i);
           break;
       }
   }
   if (index == -1) {
       cout << "No event with EIN " << ein << " found." << endl;
       return;
   }
   Event& e = EventBook[index];
   // 3. Check if already registered
   if (e.IsAttendeeRegistered(selectedAttendee.getName())) {
       cout << selectedAttendee.getName() << " is already registered for " << e.GetEventName() << "." << endl;
       return;
   }
   // 4. If full, add to waitlist instead
   if (e.IsFull()) {
       if (e.IsAttendeeWaitlisted(selectedAttendee.getName())) {
           cout << selectedAttendee.getName() << " is already on the waitlist for " << e.GetEventName() << "." << endl;
           return;
       }
       e.AddToWaitlist(selectedAttendee);
       cout << e.GetEventName() << " is at full capacity." << endl;
       cout << selectedAttendee.getName() << " has been added to the waitlist (position #"
            << e.GetWaitlistCount() << ")." << endl;
       return;
   }
   // 5. Calculate discount and register
   int daysBeforeEvent = 0;
   cout << "How many days before the event is this registration? ";
   cin >> daysBeforeEvent;
   int discountBps = selectedAttendee.getHighestDiscountBasisPoints(daysBeforeEvent);
   double discountPercent = discountBps / 100.0;
   double finalPrice = Ledger.CalculatePrice(e.GetEventPrice(), discountBps);

   e.AddAttendee(selectedAttendee);
   Ledger.RecordPayment(selectedAttendee.getName(), e.GetEventNumber(), finalPrice);

   cout << "\nRegistration confirmed!" << endl;
   cout << "Attendee: " << selectedAttendee.getName() << endl;
   cout << "Event:    " << e.GetEventName() << endl;
   cout << "Discount: " << discountPercent << "%" << endl;
   cout << "Total:    $" << finalPrice << endl;
   cout << "Spots:    " << e.GetRegisteredCount() << "/" << e.GetEventCapacity() << endl;
}
/**
 * Removes one person from an event's registered list or waitlist.
 * Removing a registered attendee gives them a refund and moves the first
 * waitlisted person into the open spot.
 */
void EventManager::RemoveAttendee() {
   if (EventBook.empty()) {
       cout << "No events available." << endl;
       return;
   }
   // 1. Find the event by EIN
   int ein;
   cout << "Enter the EIN of the event: ";
   cin >> ein;
   int index = -1;
   for (size_t i = 0; i < EventBook.size(); i++) {
       if (EventBook[i].GetEventNumber() == ein) {
           index = static_cast<int>(i);
           break;
       }
   }
   if (index == -1) {
       cout << "No event with EIN " << ein << " found." << endl;
       return;
   }
   Event& e = EventBook[index];
   if (e.GetRegisteredCount() == 0 && e.GetWaitlistCount() == 0) {
       cout << "No attendees or waitlisted users for " << e.GetEventName() << "." << endl;
       return;
   }
   // 2. Choose which list to remove from
   int listChoice = 0;
   do {
       cout << "\nRemove from which list for " << e.GetEventName() << "?\n"
               "1. Registered attendees (" << e.GetRegisteredCount() << ")\n"
               "2. Waitlist (" << e.GetWaitlistCount() << ")\n"
               "3. Cancel\n"
               "Enter choice: ";
       cin >> listChoice;
   } while (listChoice < 1 || listChoice > 3);
   if (listChoice == 3) {
       return;
   }
   // 3. Pick and remove the attendee
   if (listChoice == 1) {
       if (e.GetRegisteredCount() == 0) {
           cout << "No registered attendees to remove." << endl;
           return;
       }
       int choice = 0;
       do {
           cout << "\nSelect a registered attendee to remove:" << endl;
           e.ListRegisteredAttendees();
           cout << "Enter number: ";
           cin >> choice;
       } while (choice < 1 || choice > e.GetRegisteredCount());


       int daysBefore;
       cout << "How many days before the event is this cancellation? ";
       cin >> daysBefore;


       string removedName, promotedName;
       if (e.RemoveRegisteredAttendee(choice - 1, removedName, promotedName)) {
           cout << removedName << " has been removed from " << e.GetEventName() << "." << endl;
           double refund = Ledger.ProcessRefund(removedName, e.GetEventNumber(), daysBefore);
           cout << "Refund: $" << refund << endl;
           if (!promotedName.empty()) {
               cout << promotedName << " was automatically moved from the waitlist to registered." << endl;
               Ledger.RecordPayment(promotedName, e.GetEventNumber(), e.GetEventPrice());
           }
           cout << "Spots: " << e.GetRegisteredCount() << "/" << e.GetEventCapacity() << endl;
       }
   } else if (listChoice == 2) {
       if (e.GetWaitlistCount() == 0) {
           cout << "Waitlist is empty." << endl;
           return;
       }

       int choice = 0;
       do {
           cout << "\nSelect a waitlisted attendee to remove:" << endl;
           e.ListWaitlist();
           cout << "Enter number: ";
           cin >> choice;
       } while (choice < 1 || choice > e.GetWaitlistCount());

       string removedName;
       if (e.RemoveWaitlistedAttendee(choice - 1, removedName)) {
           cout << removedName << " has been removed from the waitlist for "
                << e.GetEventName() << "." << endl;
       }
   }
}
/**
 * Prints every event a chosen attendee is registered for or waitlisted on.
 * @param attendeeList the list of existing attendees to choose from
 */
void EventManager::DisplayAttendeeEvents(const vector<Attendee>& attendeeList) {
   if (attendeeList.empty()) {
       cout << "No attendees exist. Create an attendee first." << endl;
       return;
   }
   // 1. Pick an attendee
   int choice = 0;
   do {
       cout << "\nSelect an attendee:" << endl;
       for (size_t i = 0; i < attendeeList.size(); i++) {
           cout << (i + 1) << ". " << attendeeList[i].getName() << endl;
       }
       cout << "Enter number: ";
       cin >> choice;
   } while (choice < 1 || choice > static_cast<int>(attendeeList.size()));

   string name = attendeeList[choice - 1].getName();
   // prints one event's summary line
   auto show = [&](Event& e) {
       cout << "  - " << e.GetEventName()
            << " (EIN " << e.GetEventNumber() << ") | "
            << e.GetEventDate() << " at " << e.GetEventStartTime()
            << " | " << e.GetEventLocation() << endl;
   };

   // 2. Registered events
   bool anyRegistered = false;
   cout << "\nEvents " << name << " is registered for:" << endl;
   for (size_t i = 0; i < EventBook.size(); i++) {
       if (EventBook[i].IsAttendeeRegistered(name)) {
           show(EventBook[i]);
           anyRegistered = true;
       }
   }
   if (!anyRegistered) {
       cout << "  None" << endl;
   }

   // 3. Waitlisted events
   bool anyWaitlisted = false;
   cout << "\nEvents " << name << " is on the waitlist for:" << endl;
   for (size_t i = 0; i < EventBook.size(); i++) {
       if (EventBook[i].IsAttendeeWaitlisted(name)) {
           show(EventBook[i]);
           anyWaitlisted = true;
       }
   }
   if (!anyWaitlisted) {
       cout << "  None" << endl;
   }
}
/** Prints the revenue report (collected, refunded and total). */
void EventManager::DisplayRevenue() {
   Ledger.DisplayRevenue();
}
/**
 * Prints how many spots are left for every event (capacity minus registered).
 * Also shows how many people are on each event's waitlist.
 */
void EventManager::DisplayAvailableSpace() {
    if (EventBook.empty()) {
        cout << "No events to display." << endl;
        return;
    }
    cout << "\nAvailable Space:" << endl;
    for (size_t i = 0; i < EventBook.size(); i++) {
        int capacity = EventBook[i].GetEventCapacity();
        int registered = EventBook[i].GetRegisteredCount();
        cout << EventBook[i].GetEventName() << " (EIN " << EventBook[i].GetEventNumber() << "): "
             << (capacity - registered) << " of " << capacity << " spots open";
        if (EventBook[i].GetWaitlistCount() > 0) {
            cout << ", " << EventBook[i].GetWaitlistCount() << " on waitlist";
        }
        cout << endl;
    }
}
/**
 * Removes an attendee from every event, refunds them, promotes anyone
 * waiting, and then deletes the attendee from the system.
 * @param Org the Organization object that holds the attendee list
 */
void EventManager::RemoveAttendeeEntirely(Organization& Org) {
    const vector<Attendee>& people = Org.GetAttendees();
    if (people.empty()) {
        cout << "No attendees to remove." << endl;
        return;
    }

    // 1. Pick an attendee
    int choice = 0;
    do {
        cout << "\nSelect an attendee to remove completely:" << endl;
        for (size_t i = 0; i < people.size(); i++) {
            cout << (i + 1) << ". " << people[i].getName() << endl;
        }
        cout << "Enter number: ";
        cin >> choice;
    } while (choice < 1 || choice > static_cast<int>(people.size()));

    string name = people[choice - 1].getName();    // copy it, the list changes below

    // 2. Confirm
    int confirm = 0;
    do {
        cout << "Remove " << name << " from every event and delete them?\n"
                "1. Yes\n"
                "2. No\n"
                "Enter choice: ";
        cin >> confirm;
    } while (confirm != 1 && confirm != 2);
    if (confirm == 2) {
        return;
    }
    // 3. Refunds depend on timing, so ask once if they hold any spots
    int registeredCount = 0;
    for (Event& e : EventBook) {
        if (e.IsAttendeeRegistered(name)) registeredCount++;
    }
    int daysBefore = 0;
    if (registeredCount > 0) {
        cout << name << " is registered for " << registeredCount << " event(s)." << endl;
        cout << "How many days before the event(s) is this removal? ";
        cin >> daysBefore;
    }
    // 4. Remove from every event
    double totalRefund = 0;
    for (Event& e : EventBook) {
        bool wasRegistered;
        string promotedName;
        if (e.RemoveAttendeeByName(name, wasRegistered, promotedName)) {
            cout << "Removed from " << e.GetEventName() << "." << endl;
            if (wasRegistered) {
                totalRefund += Ledger.ProcessRefund(name, e.GetEventNumber(), daysBefore);
            }
            if (!promotedName.empty()) {
                cout << promotedName << " was moved from the waitlist to registered for "
                     << e.GetEventName() << "." << endl;
                Ledger.RecordPayment(promotedName, e.GetEventNumber(), e.GetEventPrice());
            }
        }
    }

    // 5. Delete the attendee
    Org.RemoveAttendeeByName(name);
    cout << name << " has been removed completely." << endl;
    if (registeredCount > 0) {
        cout << "Total refund: $" << totalRefund << endl;
    }
}
/**
 * Writes all events, their registrations and waitlists, and the payment
 * records to the save file.
 * @param out    the open save file
 * @param people the list of attendees, used to find who is in each event
 */
void EventManager::SaveToFile(ostream& out, const vector<Attendee>& people) {
   out << EventBook.size() << "\n";
   for (Event& e : EventBook) {
       out << e.GetEventName() << "\n"
           << e.GetEventType() << "\n"
           << e.GetEventStatus() << "\n"
           << e.GetEventLocation() << "\n"
           << e.GetEventDate() << "\n"
           << e.GetEventStartTime() << "\n"
           << e.GetEventPrice() << " "
           << e.GetEventCapacity() << " "
           << e.GetEventNumber() << "\n";
       // Find registered and waitlisted names using the master attendee list.
       // This stores names in master-list order, not necessarily waitlist order.
       vector<string> registered, waitlisted;
       for (const Attendee& a : people) {
           if (e.IsAttendeeRegistered(a.getName())) {
               registered.push_back(a.getName());
           }
           else if (e.IsAttendeeWaitlisted(a.getName())) {
               waitlisted.push_back(a.getName());
           }
       }
       out << registered.size() << "\n";
       for (const string& n : registered) {
           out << n << "\n";
       }
       out << waitlisted.size() << "\n";
       for (const string& n : waitlisted) {
           out << n << "\n";
       }
   }
   Ledger.SaveToFile(out);              // payments and refunds
}
/**
 * Reads events, registrations, waitlists and payments back from the save file.
 * Attendees are matched by name from the list loaded earlier.
 * Waitlist order follows the order stored in the file.
 * @param in     the open save file
 * @param people the list of attendees already loaded
 */
void EventManager::LoadFromFile(istream& in, const vector<Attendee>& people) {
   EventBook.clear();

   // finds a loaded attendee by name, or nullptr
   auto findAttendee = [&](const string& n) -> const Attendee* {
       for (const Attendee& a : people) {
           if (a.getName() == n) return &a;
       }
       return nullptr;
   };
   int count;
   in >> count;
   in.ignore();
   for (int i = 0; i < count; i++) {
       string name, type, status, loc, date, startTime;
       int price, capacity, ein;
       getline(in, name);
       getline(in, type);
       getline(in, status);
       getline(in, loc);
       getline(in, date);
       getline(in, startTime);
       in >> price >> capacity >> ein;
       in.ignore();

       Event e(name, type, status, loc, date, startTime, price, capacity, ein);

       int regCount;
       in >> regCount;
       in.ignore();
       for (int j = 0; j < regCount; j++) {
           string n;
           getline(in, n);
           const Attendee* a = findAttendee(n);
           if (a) e.AddAttendee(*a);
       }

       int waitCount;
       in >> waitCount;
       in.ignore();
       for (int j = 0; j < waitCount; j++) {
           string n;
           getline(in, n);
           const Attendee* a = findAttendee(n);
           if (a) e.AddToWaitlist(*a);
       }
       EventBook.push_back(e);
   }
   Ledger.LoadFromFile(in);             // payments and refunds
}

